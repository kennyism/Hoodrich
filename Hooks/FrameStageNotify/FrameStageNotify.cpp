#include "FrameStageNotify.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"

using FrameStageNotifyFn = void(__fastcall*)(CHLClient*, ClientFrameStage_t);
FrameStageNotifyFn oFSN = nullptr;

void __fastcall FSN(CHLClient* pThis, ClientFrameStage_t iStage) {
    if (g_rClient) {
        Callbacks.Call("PreFrameStageNotify", [&iStage](CLuaInterface* L) {
            L->PushNumber(iStage);
            return 1;
        }, EMPTY_CALLBACK_RETURN);
    }

	oFSN(pThis, iStage);

    if (g_rClient) {
        Callbacks.Call("PostFrameStageNotify", [&iStage](CLuaInterface* L) {
            L->PushNumber(iStage);
            return 1;
        }, EMPTY_CALLBACK_RETURN);
    }
}

void FrameStageNotify::Create() {
    MH_CreateHook(VMT::GetVTable(g_pClient)[35], &FSN, reinterpret_cast<void**>(&oFSN));
}

void FrameStageNotify::Destroy() {}