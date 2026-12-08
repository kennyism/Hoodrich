#include "AccumulateTime.h"
#include "../../Lua/Lua/CallbackSystem.h"

using AccumulateTimeFn = void(__fastcall*)(float);
AccumulateTimeFn oAccumulateTime = nullptr;


extern void ClassicFileDialogAndExecute();
extern void ProcessPendingLuaExecution();
float flTimeScale = 1.0f; // IMP: use host_timescale cvar
void __fastcall Host_AccumulateTime(float flRealTime) {
    float flModifiedTime = flRealTime * flTimeScale;

    if (g_rClient) {
        ProcessPendingLuaExecution();

        Callbacks.Call("Host_AccumulateTime", EMPTY_CALLBACK_ARGUMENTS, [&flModifiedTime](CLuaInterface* L) {
            if (L->IsType(-1, LUATYPE_Number)) {
                flTimeScale = L->GetNumber(-1);
                flModifiedTime *= flTimeScale;
            }
            });

        if (GetAsyncKeyState(VK_HOME) & 0x1) {
            ClassicFileDialogAndExecute();
        }
    }

    oAccumulateTime(flModifiedTime);
}

void AccumulateTime::Create() {
    MH_CreateHook((void*)Memory::FindSignature("engine.dll", "48 89 5C 24 ? 57 48 83 EC ? F2 0F 10 15"), &Host_AccumulateTime, reinterpret_cast<void**>(&oAccumulateTime));
    Log(LT_SCS, "Hooked Host_AccumulateTime");
}

void AccumulateTime::Destroy() {}