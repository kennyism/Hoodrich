#include "LuaError.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"

using LuaErrorFn = __int64(__fastcall*)(ILuaGameCallback*, ILuaGameCallback::CLuaError*);
LuaErrorFn oLuaError = nullptr;

extern "C" {
    void luaL_traceback(LuaState* a, LuaState* b, const char* c, int d);
    const char* lua_tolstring(LuaState* a, int b, size_t* c);
    void lua_settop(LuaState* a, int b);
}

#define lua_pop(L,n)		lua_settop(L, -(n)-1)

__int64 __fastcall hkLuaError(ILuaGameCallback* pThis, ILuaGameCallback::CLuaError* pErr) {
    ILuaGameCallback::CLuaError err = *pErr;

    std::string szCombinedError = "";
    szCombinedError += err.side + " lua error \"" + err.message + "\"\n";
    if (!err.stack.empty()) {
        szCombinedError += "stack traceback:\n";
        for (size_t i = 0; i < err.stack.size(); i++) {
            const auto& entry = err.stack[i];

            szCombinedError += "  " + std::to_string(i) + ": ";
            if (!entry.source.empty()) {
                szCombinedError += entry.source;
                if (entry.line > 0) {
                    szCombinedError += ":" + std::to_string(entry.line);
                }
            }

            if (!entry.function.empty()) {
                szCombinedError += " in '" + entry.function + "'";
            }

            szCombinedError += "\n";
        }
    }

    if (!szCombinedError.empty() && szCombinedError.back() == '\n') {
        szCombinedError.pop_back();
    }

    Log(LT_ERR, "%s", szCombinedError.c_str());

    return true;
}

void LuaError::Create() {
	MH_CreateHook(g_pLuaGameCallback, &hkLuaError, reinterpret_cast<void**>(&oLuaError));
	Log(LT_SCS, "Hooked ILuaGameCallback::LuaError");
}

void LuaError::Destroy() {}