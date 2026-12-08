#include "CreateMove.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"

typedef bool (*fnCreateMove)(ClientModeShared* pThis, float flInputSampleTime, CUserCmd* cmd);
fnCreateMove oCreateMove;

static uint8_t jzBytes[] = { 0x0f, 0x84, 0x04, 0x01, 0x00, 0x00 };
static uint8_t jnzBytes[] = { 0x0f, 0x85, 0x04, 0x01, 0x00, 0x00 };

static void* jePtr;

static bool __fastcall hkCreateMove(ClientModeShared* pThis, float flInputSampleTime, CUserCmd* cmd) {
    if (g_rClient) {
        Callbacks.Call("PreCreateMove", [cmd](CLuaInterface* L) {
            L->PushUserType(cmd, LUATYPE_UserCmd);
            return 1;
        });
    }

    bool bRet = oCreateMove(pThis, flInputSampleTime, cmd);

    if (g_rClient) {
        Callbacks.Call("CreateMove", [cmd](CLuaInterface* L) {
            L->PushUserType(cmd, LUATYPE_UserCmd);
            return 1;
        }, [&bRet](CLuaInterface* L) {
             if (L->IsType(-1, LUATYPE_Bool)) 
                 bRet = L->GetBool(-1);
        });
    }

    return bRet; 
}

using fnCCreateMove = void(__fastcall*)(CHLClient* self, int sequence_number, float input_sample_frametime, bool active);
fnCCreateMove oCCreateMove = nullptr;

void __fastcall hkCCreateMove(CHLClient* self, int sequence_number, float input_sample_frametime, bool active) {

    oCCreateMove(self, sequence_number, input_sample_frametime, active);
    memcpy(jePtr, g_bSendPacket ? jzBytes : jnzBytes, 6);
}

using GetUserCmdFn = CUserCmd * (__fastcall*)(CInput*, int);
GetUserCmdFn oGetUserCmd = nullptr;

CUserCmd* __fastcall GetUserCmd(CInput* pInput, int iSequenceNumber) {
    CUserCmd* pCmd = (CUserCmd*)((uintptr_t)g_pInput->m_pVerifiedCommands + 328 * (iSequenceNumber % 90));

    if (pCmd->m_iCommandNumber < iSequenceNumber)
        return 0;

    return pCmd;
}

void CreateMove::Create() {
    std::uintptr_t clMovePtr = Memory::FindSignature("engine.dll", "40 55 53 48 8D AC 24 38 F0 FF FF B8 C8 10 00 00 E8 ?? ?? ?? ?? 48 2B E0 0F 29 B4 24 B0 10 00 00");
    jePtr = reinterpret_cast<void*>(clMovePtr + 0x168);
    DWORD dummy;
    VirtualProtect(jePtr, 8, PAGE_EXECUTE_READWRITE, &dummy);
    MH_CreateHook(VMT::GetVTable(g_pInput)[8], &GetUserCmd, reinterpret_cast<void**>(&oGetUserCmd));
    MH_CreateHook(VMT::GetVTable(g_pClient)[21], &hkCCreateMove, reinterpret_cast<void**>(&oCCreateMove));
    MH_CreateHook(VMT::GetVTable(g_pClientMode)[21], &hkCreateMove, reinterpret_cast<void**>(&oCreateMove));
    Log(LT_SCS, "Hooked ClientModeShared::CreateMove");
}

void CreateMove::Destroy() {}