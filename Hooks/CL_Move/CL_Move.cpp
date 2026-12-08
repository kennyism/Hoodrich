#include "CL_Move.h"
#include "../../SE/SE.h"
#include "../../SE/Interfaces/INetChannel.h"
#include "../../Lua/Lua/CallbackSystem.h"

#define MAX_CMD_BUFFER 4000
#define MAX_BACKUP_COMMANDS 2
#define MAX_NEW_COMMANDS 15

using CLMoveFn = void(__fastcall*)(float, bool);
CLMoveFn oMove = nullptr;

static bool(__fastcall* Host_ShouldRun)(void) = nullptr;
static bool(__fastcall* fnIsPaused)(void*) = nullptr;

static void** ppDemoPlayer = nullptr;
static void** ppDemoRecorder = nullptr;
static void* pBaseClientState = nullptr;
static INetChannel** ppNetChannel = nullptr;
static int* pSignonState = nullptr;
static int* pChokedCmds = nullptr;
static int* pLastOutgoingCmd = nullptr;
static int* pDeltaTick = nullptr;
static bool* pIsHLTV = nullptr;
static double* pNetTime = nullptr;
static double* pNextCmdTime = nullptr;
static float* pIntervalPerTick = nullptr;
static float* pHostFrametimeUnbounded = nullptr;
static float* pHostFrametimeStdDeviation = nullptr;
static uintptr_t pCLCMoveVFTable = 0;
static uintptr_t pNETTickVFTable = 0;
static ConVar* pHostLimitLocal = nullptr;
static ConVar* pClCmdRate = nullptr;

static void CL_SendMove() {
	byte rgData[MAX_CMD_BUFFER];
	int iNextCommandNr = *pLastOutgoingCmd + *pChokedCmds + 1;

	bf_write DataOut;
	DataOut.StartWriting(rgData, sizeof(rgData));

	int iNewCommands = 1 + *pChokedCmds;
	if (iNewCommands > MAX_NEW_COMMANDS)
		iNewCommands = MAX_NEW_COMMANDS;

	int iNumCmds = iNewCommands + MAX_BACKUP_COMMANDS;
	int iFrom = -1;
	bool bOK = true;

	for (int iTo = iNextCommandNr - iNumCmds + 1; iTo <= iNextCommandNr; iTo++) {
		bool bIsNewCmd = iTo >= (iNextCommandNr - iNewCommands + 1);
		bOK = bOK && VMT::Call<bool>(g_pClient, 23, &DataOut, iFrom, iTo, bIsNewCmd);
		iFrom = iTo;
	}

	if (bOK) {
		uint8_t rgMoveMsg[128];
		memset(rgMoveMsg, 0, sizeof(rgMoveMsg));
		*reinterpret_cast<uintptr_t*>(rgMoveMsg) = pCLCMoveVFTable;
		*reinterpret_cast<int*>(rgMoveMsg + 0x20) = MAX_BACKUP_COMMANDS;
		*reinterpret_cast<int*>(rgMoveMsg + 0x24) = iNewCommands;
		*reinterpret_cast<int*>(rgMoveMsg + 0x3C) = DataOut.m_iCurBit;
		memcpy(rgMoveMsg + 0x40, &DataOut, sizeof(bf_write));

		INetChannel* pNetChan = *ppNetChannel;
		VMT::Call<bool>(pNetChan, 40, reinterpret_cast<INetMessage*>(rgMoveMsg), false, false);
	}
}

void __fastcall CLMove(float flAccumulatedExtraSamples, bool bFinalTick) {
	if (*pSignonState < SIGNONSTATE_CONNECTED)
		return;

	if (!Host_ShouldRun())
		return;

	if (VMT::Call<bool>(*ppDemoPlayer, 6)) {
		if (!*pIsHLTV)
			return;
	}

	INetChannel* pNetChan = *ppNetChannel;

	if ((!VMT::Call<bool>(pNetChan, 6) || pHostLimitLocal->intValue) &&
		((*pNetTime < *pNextCmdTime) || !VMT::Call<bool>(pNetChan, 56) || !bFinalTick)) {
		g_bSendPacket = false;
	}

	if (*pSignonState == SIGNONSTATE_FULL) {
		int iNextCommandNr = *pLastOutgoingCmd + *pChokedCmds + 1;

		bool bPaused = fnIsPaused(pBaseClientState);
		g_pClient->CreateMove(iNextCommandNr, *pIntervalPerTick - flAccumulatedExtraSamples, !bPaused);

		if (g_rClient) {
			CInput::CVerifiedUserCmd* pVerified = g_pInput->GetVerifiedCommand(iNextCommandNr);
			CUserCmd* pCmd = &pVerified->m_cmd;

			Callbacks.Call("CLCreateMove", [pCmd](CLuaInterface* L) {
				L->PushUserType(pCmd, LUATYPE_UserCmd);
				return 1;
			}, EMPTY_CALLBACK_RETURN);

			pVerified->m_crc = pCmd->GetChecksum();
		}

		if (VMT::Call<bool>(*ppDemoRecorder, 4)) {
			VMT::Call<void>(*ppDemoRecorder, 9, iNextCommandNr);
		}

		if (g_bSendPacket) {
			CL_SendMove();
		} else {
			VMT::Call<void>(pNetChan, 45);
			(*pChokedCmds)++;
		}
	}

	if (!g_bSendPacket)
		return;

	if (VMT::Call<bool>(pNetChan, 7) &&
		!VMT::Call<bool>(*ppDemoPlayer, 6) &&
		*pSignonState == SIGNONSTATE_FULL) {
		*pDeltaTick = -1;
	}

	if (*pSignonState == SIGNONSTATE_FULL) {
		uint8_t rgTickMsg[64];
		memset(rgTickMsg, 0, sizeof(rgTickMsg));
		*reinterpret_cast<uintptr_t*>(rgTickMsg) = pNETTickVFTable;
		*reinterpret_cast<int*>(rgTickMsg + 0x20) = *pDeltaTick;
		*reinterpret_cast<float*>(rgTickMsg + 0x24) = *pHostFrametimeUnbounded;
		*reinterpret_cast<float*>(rgTickMsg + 0x28) = *pHostFrametimeStdDeviation;

		VMT::Call<bool>(pNetChan, 40, reinterpret_cast<INetMessage*>(rgTickMsg), false, false);
	}

	*pLastOutgoingCmd = VMT::Call<int>(pNetChan, 46, nullptr);
	*pChokedCmds = 0;

	if (*pSignonState == SIGNONSTATE_FULL) {
		float flCmdRate = VMT::Call<float>(pClCmdRate, 12);
		float flCommandInterval = 1.0f / flCmdRate;
		float flMaxDelta = *pIntervalPerTick;
		if (flCommandInterval < flMaxDelta)
			flMaxDelta = flCommandInterval;

		float flDelta = static_cast<float>(*pNetTime - *pNextCmdTime);
		if (flDelta < 0.0f) flDelta = 0.0f;
		if (flDelta > flMaxDelta) flDelta = flMaxDelta;

		*pNextCmdTime = *pNetTime + flCommandInterval - flDelta;
	}
	else {
		*pNextCmdTime = *pNetTime + 0.2;
	}
}

void CL_Move::Create() {
	uintptr_t pCLMove = Memory::FindSignature("engine.dll", "40 55 53 48 8D AC 24 38 F0 FF FF B8 C8 10 00 00 E8 ?? ?? ?? ?? 48 2B E0 0F 29 B4 24 B0 10 00 00");
	if (!pCLMove) { Log(LT_ERR, "CL_Move sig failed"); return; }

	Host_ShouldRun = reinterpret_cast<bool(__fastcall*)(void)>(Memory::GetAbsAddress(pCLMove + 0x44, 1, 5));
	pSignonState = reinterpret_cast<int*>(Memory::GetAbsAddress(pCLMove + 0x31, 2, 7));
	ppDemoPlayer = reinterpret_cast<void**>(Memory::GetAbsAddress(pCLMove + 0x51));
	pIsHLTV = reinterpret_cast<bool*>(Memory::GetAbsAddress(pCLMove + 0x6D, 2, 7));
	ppNetChannel = reinterpret_cast<INetChannel**>(Memory::GetAbsAddress(pCLMove + 0x7D));
	pNetTime = reinterpret_cast<double*>(Memory::GetAbsAddress(pCLMove + 0xBB, 4, 8));
	pNextCmdTime = reinterpret_cast<double*>(Memory::GetAbsAddress(pCLMove + 0xC3, 4, 8));
	pBaseClientState = Memory::GetAbsAddress(pCLMove + 0x107);
	pChokedCmds = reinterpret_cast<int*>(Memory::GetAbsAddress(pCLMove + 0x10E, 2, 6));
	pLastOutgoingCmd = reinterpret_cast<int*>(Memory::GetAbsAddress(pCLMove + 0x114, 2, 6));
	fnIsPaused = reinterpret_cast<bool(__fastcall*)(void*)>(Memory::GetAbsAddress(pCLMove + 0x11D, 1, 5));
	pIntervalPerTick = reinterpret_cast<float*>(Memory::GetAbsAddress(pCLMove + 0x122, 4, 8));
	ppDemoRecorder = reinterpret_cast<void**>(Memory::GetAbsAddress(pCLMove + 0x144));
	pCLCMoveVFTable = reinterpret_cast<uintptr_t>(Memory::GetAbsAddress(pCLMove + 0x187));
	pNETTickVFTable = reinterpret_cast<uintptr_t>(Memory::GetAbsAddress(pCLMove + 0x37A));
	pHostFrametimeUnbounded = reinterpret_cast<float*>(Memory::GetAbsAddress(pCLMove + 0x381, 4, 8));
	pHostFrametimeStdDeviation = reinterpret_cast<float*>(Memory::GetAbsAddress(pCLMove + 0x38D, 4, 8));
	pDeltaTick = reinterpret_cast<int*>(Memory::GetAbsAddress(pCLMove + 0x39F, 2, 6));

	pHostLimitLocal = g_pCVars->FindVar("host_limitlocal");
	pClCmdRate = g_pCVars->FindVar("cl_cmdrate");

	if (!pSignonState || !ppNetChannel || !pNextCmdTime || !pIntervalPerTick) {
		Log(LT_ERR, "CL_Move resolution failed"); return;
	}

//	MH_CreateHook(reinterpret_cast<void*>(pCLMove), &CLMove, reinterpret_cast<void**>(&oMove));
	Log(LT_SCS, "Hooked CL_Move");
}

void CL_Move::Destroy() {}
