#include "SendNetMsg.h"
#include "../../SE/SE.h"
#include "../../SE/Interfaces/INetChannel.h"
#include "../../Lua/Lua/CallbackSystem.h"

using SendNetMsgFn = bool(__fastcall*)(INetChannel* ecx, INetMessage* msg, bool reliable, bool voice);
SendNetMsgFn oSendNetMsg = nullptr;


bool __fastcall hkSendNetMsg(INetChannel* ecx, INetMessage* msg, bool reliable, bool voice) {
    if (!strcmp(msg->GetName(), "clc_Move")) {
        CLC_Move* clc = (CLC_Move*)msg;
        char data[4000];

        int iChoked = g_pClientState->chokedcommands; 
        int iLastOutgoingCmd = g_pClientState->lastoutgoingcommand;

        int next_command_number = iChoked + iLastOutgoingCmd + 1;

        bf_write buf;

        buf.StartWriting(data, sizeof data);

        clc->m_nNewCommands = iChoked + 1;
        clc->m_nNewCommands = std::clamp(clc->m_nNewCommands, 0, 15); // max_new_commands 15

        int extra_commands = iChoked + 1 - clc->m_nNewCommands;

        clc->m_nBackupCommands = 1;

        int num_commands = clc->m_nNewCommands + clc->m_nBackupCommands;

        int from = -1;

        bool ok = true;

        for (int to = next_command_number - num_commands + 1; to <= next_command_number; to++) {
            bool is_new = to >= next_command_number - clc->m_nNewCommands + 1;

            ok = ok && g_pClient->WriteUsercmdDeltaToBuffer(&buf, from, to, is_new);

            from = to;
        }


        if (ok) {
           
           // g_pClientState->lastoutgoingcommand += 3;
            //ecx->m_nChokedPackets = 200;
            //ecx->m_nOutSequenceNr += 3;

            clc->m_DataOut = buf;

            if (extra_commands > 0) {
                ecx->m_nChokedPackets -= extra_commands; // that BIG fakelag
            }

            ok = oSendNetMsg(ecx, (INetMessage*)clc, false, false);
        }

        return ok;
    }

    return oSendNetMsg(ecx, msg, reliable, voice);
}

void SendNetMsg::Create() {

    MH_CreateHook((void*)Memory::FindSignature("engine.dll", "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 7C 24 ?? 41 56 48 83 EC 20 48 8B D9 45 0F B6 F1"), &hkSendNetMsg, reinterpret_cast<void**>(&oSendNetMsg));
    Log(LT_SCS, "Hooked INetChannel::SendNetMsg");
}

void SendNetMsg::Destroy() {

};