#include "MakeLuaNULLEntity.h"
#include "../../Lua/API/API.h"
#include "../../SE/SE.h"
#include "../../Util/FileSystem.h"
#include <thread>
#include <atomic>
#include <windows.h>
#include <commdlg.h>
#pragma comment(lib, "comdlg32.lib")

extern "C" {
    int luaL_loadbufferx(LuaState* L, const char* buff, size_t sz, const char* name, const char* mode);
    int lua_pcall(LuaState* a, int b, int c, int d);
    const char* lua_tolstring(LuaState* a, int b, size_t* c);
    void lua_settop(LuaState* a, int b);
}

#define lua_tostring(L,i) lua_tolstring(L, (i), NULL)
#define LUA_OK 0
#define lua_pop(L,n) lua_settop(L, -(n)-1)

using MakeLuaNULLEntityFn = void(__fastcall*)();
MakeLuaNULLEntityFn oMakeLuaNULLEntity = nullptr;

using LoadBufferXFn = int(__fastcall*)(LuaState* L, const char* buff, size_t sz, const char* name, const char* mode);
LoadBufferXFn oLoadBufferx = nullptr;

std::vector<std::string> g_CachedSources;
std::mutex g_SourcesMutex;

struct PendingLua {
    std::string code;
    std::string source;
    std::atomic<bool> ready{ false };
    std::mutex mtx;
};
PendingLua g_PendingLua;

void __fastcall hkMakeLuaNULLEntity() {
    oMakeLuaNULLEntity();
    Lua::Push(g_rClient);
    Log(LT_SCS, "loading init.lua...");;
    std::string strToRun = "";
    if (FileSystem::ReadFile("lua/init.lua", strToRun)) {
        bool success = g_rClient->RunStringEx("init.lua", "init.lua", strToRun.c_str(), true, true, false, false);

        if (!success) {
            Log(LT_ERR, "failed to run init.lua");
            g_rClient->Pop(g_rClient->Top());
        }
    }
}

int hkLoadBufferx(LuaState* L, const char* buff, size_t sz, const char* name, const char* mode) {
    int result = oLoadBufferx(L, buff, sz, name, mode);

    if (g_rClient && L == g_rClient->state && name && name[0] != '\0') {
        if (strncmp(name, "[string", 7) != 0 && !strstr(name, "LuaCmd") && !strstr(name, "lua_run")) {
            std::lock_guard<std::mutex> lock(g_SourcesMutex);
            std::string src(name);
            if (std::find(g_CachedSources.begin(), g_CachedSources.end(), src) == g_CachedSources.end()) {
                g_CachedSources.push_back(src);
            }
        }
    }
    return result;
}

std::string GetRandomSource() {
    std::lock_guard<std::mutex> lock(g_SourcesMutex);
    if (g_CachedSources.empty()) {
        return "@lua/ulx/xgui/settings/cl_urs_gui.lua";
    }
    return g_CachedSources[GetTickCount64() % g_CachedSources.size()];
}

std::string ReadFileContents(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) return "";

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    if (size <= 0) {
        fclose(f);
        return "";
    }
    fseek(f, 0, SEEK_SET);

    std::string buffer(size, '\0');
    fread(&buffer[0], 1, size, f);
    fclose(f);
    return buffer;
}

void FileDialogThreadProc() {
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    char szFile[MAX_PATH] = { 0 };
    OPENFILENAMEA ofn = { 0 };
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Lua Files (*.lua)\0*.lua\0All Files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn)) {
        std::string code = ReadFileContents(szFile);
        if (!code.empty()) {
            std::string src = GetRandomSource();

            std::lock_guard<std::mutex> lock(g_PendingLua.mtx);
            g_PendingLua.code = std::move(code);
            g_PendingLua.source = std::move(src);
            g_PendingLua.ready = true;
        }
    }

    CoUninitialize();
}

void ClassicFileDialogAndExecute() {
    std::thread(FileDialogThreadProc).detach();
}

void ProcessPendingLuaExecution() {
    if (!g_PendingLua.ready.load()) return;
    if (!g_rClient || !g_rClient->state) return;

    std::lock_guard<std::mutex> lock(g_PendingLua.mtx);
    if (g_PendingLua.code.empty()) {
        g_PendingLua.ready = false;
        return;
    }

    LuaState* L = g_rClient->state;

    int loadResult = luaL_loadbufferx(L, g_PendingLua.code.c_str(), g_PendingLua.code.size(), "@lua/ulx/xgui/settings/cl_urs_gui.lua", "bt");
    if (loadResult != LUA_OK) {
        Log(LT_WRN, "Lua load error: %s", lua_tostring(L, -1));
        lua_pop(L, 1);
    }
    else {
        if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
            Log(LT_WRN, "Lua runtime error: %s", lua_tostring(L, -1));
            lua_pop(L, 1);
        }
        else {
            Log(LT_SCS, "Executed with source: %s", g_PendingLua.source.c_str());
        }
    }

    g_PendingLua.code.clear();
    g_PendingLua.source.clear();
    g_PendingLua.ready = false;
}

void MakeLuaNULLEntity::Create() {
    MH_CreateHook(
        (void*)Memory::FindSignature("client.dll", "48 83 EC 48 48 8D 4C 24 ?? E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ??"),
        &hkMakeLuaNULLEntity,
        reinterpret_cast<void**>(&oMakeLuaNULLEntity)
    );

    /*
    if (MH_CreateHook(
        (void*)Memory::FindSignature("lua_shared.dll", "4C 8B DC 53 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 ? ? ? ? 48 8B F9"),
        &hkLoadBufferx,
        reinterpret_cast<void**>(&oLoadBufferx)
    ) != MH_OK) {
        Log(LT_WRN, "couldn't hook luaL_loadbufferx");
    }
    else {
        Log(LT_SCS, "hooked luaL_loadbufferx");
    }
    */

    Log(LT_SCS, "Hooked MakeLuaNULLEntity");
}

void MakeLuaNULLEntity::Destroy() {}