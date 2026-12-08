#include "EnginePrediction.h"
#include "SE.h"
#include "Entity/CBaseEntity.h"
#include <bit>

Prediction::Prediction() : m_flOldCurTime(0.f), m_flOldFrameTime(0.f), m_iPredictionRandomSeed(nullptr) {
	memset(&m_MoveData, 0, sizeof(m_MoveData));
	m_iPredictionRandomSeed = std::bit_cast<int*>(Memory::GetAbsAddress(Memory::FindSignature("client.dll", "48 85 C9 75 0B C7 05 ?? ?? ?? ?? FF FF FF FF C3 8B 41 30") + 5, 2, 10));
}

float Prediction::GetServerTime(CUserCmd* cmd) const {
	CBasePlayer* me = std::bit_cast<CBasePlayer*>(g_pEntityList->GetClientEntity(g_pEngine->GetLocalPlayer()));

	static CUserCmd* pLastCmd = nullptr;

	if (cmd)
		pLastCmd = cmd;

	if (!me) {
		return g_pGlobalVars->m_flCurTime;
	}

	int iTickBase = me->GetTickBase();

	if (pLastCmd && !pLastCmd->m_bHasBeenPredicted)
		iTickBase++;

	return iTickBase * g_pGlobalVars->m_flTickInterval;
}

void Prediction::Predict(CUserCmd* cmd) {
	CBasePlayer* me = reinterpret_cast<CBasePlayer*>(g_pEntityList->GetClientEntity(g_pEngine->GetLocalPlayer()));

	me->GetCurrentCommand() = cmd;

	*m_iPredictionRandomSeed = cmd->m_iRandomSeed;

	m_flOldCurTime = g_pGlobalVars->m_flCurTime;
	m_flOldFrameTime = g_pGlobalVars->m_flFrameTime;

	g_pGlobalVars->m_flCurTime = me->GetTickBase() * g_pGlobalVars->m_flTickInterval;
	g_pGlobalVars->m_flFrameTime = g_pGlobalVars->m_flTickInterval;

	g_pPrediction->SetLocalViewAngles(cmd->m_angViewAngles);
	g_pMovement->StartTrackPredictionErrors(me);

	memset(&m_MoveData, 0, sizeof(m_MoveData));

	g_pPrediction->SetupMove(me, cmd, g_pMoveHelper, &m_MoveData);
	g_pMovement->ProcessMovement(me, &m_MoveData);
	g_pPrediction->FinishMove(me, cmd, &m_MoveData);

	int iTickBase = me->GetTickBase();

	if (g_pGlobalVars->m_flFrameTime > 0.f)
		iTickBase++;
}

void Prediction::Stop() {
	CBasePlayer* me = std::bit_cast<CBasePlayer*>(g_pEntityList->GetClientEntity(g_pEngine->GetLocalPlayer()));

	g_pMovement->FinishTrackPredictionErrors(me);

	g_pGlobalVars->m_flCurTime = m_flOldCurTime;
	g_pGlobalVars->m_flFrameTime = m_flOldFrameTime;

	*m_iPredictionRandomSeed = -1;
	me->GetCurrentCommand() = nullptr;
}
