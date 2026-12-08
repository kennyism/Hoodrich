#include "AspectRatio.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"

using GetScreenAspectRatioFn = float(__fastcall*)(IVEngineClient*);
GetScreenAspectRatioFn oGetScreenAspectRatio = nullptr;

float __fastcall hkGetScreenAspectRatio(IVEngineClient* self) {
    float flRet = oGetScreenAspectRatio(self);
    if (g_rClient) {
        Callbacks.Call("GetScreenAspectRatio", [&flRet](CLuaInterface* L) {
            L->PushNumber(flRet);
            return 1; }, [&flRet](CLuaInterface* L) {
     
            if (L->IsType(-1, LUATYPE_Number)) {
                flRet = L->GetNumber(-1);
            }
        });
    }

    return flRet; 
}

void AspectRatio::Create() {
    MH_CreateHook(VMT::GetVTable(g_pEngine)[95], &hkGetScreenAspectRatio, reinterpret_cast<void**>(&oGetScreenAspectRatio));
    Log(LT_SCS, "Hooked IVEngineClient::GetScreenAspectRatio");
}

void AspectRatio::Destroy() {}