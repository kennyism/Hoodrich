    #include "GetClientInterp.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"


using GetInterpFn = float(__fastcall*)();
GetInterpFn oGetInterp = nullptr;

float __fastcall hkGetInterp() {
    float flRet = oGetInterp(); 
    if (g_rClient) {
        Callbacks.Call("GetClientInterp", [&flRet](CLuaInterface* L) {
            L->PushNumber(flRet);
            return 1; }, [&flRet](CLuaInterface* L) {
     
            if (L->IsType(-1, LUATYPE_Number)) {
                flRet = L->GetNumber(-1);
            }
        });
    }

    return flRet;
}

void GetClientInterp::Create() {
    MH_CreateHook((void*)Memory::FindSignature("client.dll", "48 83 EC ? 65 48 8B 04 25 ? ? ? ? 8B 0D ? ? ? ? BA ? ? ? ? 48 8B 0C C8 8B 04 0A 39 05 ? ? ? ? 0F 8F ? ? ? ? 48 8B 0D"), &hkGetInterp, reinterpret_cast<void**>(&oGetInterp));
    Log(LT_SCS, "Hooked GetClientInterp");
}

void GetClientInterp::Destroy() {}