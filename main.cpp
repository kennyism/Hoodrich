#include <Windows.h>
#include <thread>

#include "Util/Util.h"
#include "Hooks/Hooks.h"
#include "SE/SE.h"

#include "Lua/API/API.h"
#include "Util/FileSystem.h"
#include "SE/Entity/NVar/NVar.h"


DWORD WINAPI Destroy() {
    g_bVerbosing = false; 
    fclose(stdout);
    FreeConsole();

    g_Hooks.Destroy();
    return 1;
}

extern void CrazyNiggaLogo();  
DWORD WINAPI Attach(LPVOID lParam) {
    AllocConsole();
    freopen("CONOUT$", "w", stdout);
    SetConsoleTitleA("[Hoodrich]");

    FileSystem::Initialize(); 
    CrazyNiggaLogo();
    g_fnGrabAllInterfaces();

    NetVars::Create(); 
    
    g_Hooks.Create();

    FileSystem::_CreateDirectory("sounds");
    FileSystem::_CreateDirectory("lua");

    if (g_rClient) {
        Lua::Push(g_rClient);

    }
    while (!GetAsyncKeyState(VK_END))
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

    Destroy();
    FreeLibraryAndExitThread(static_cast<HMODULE>(lParam), 0);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved) {
    if (dwReason == 1) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, Attach, hModule, 0, nullptr);
    } else if (dwReason == 0) {
        Destroy();
    }

    return 1;
}