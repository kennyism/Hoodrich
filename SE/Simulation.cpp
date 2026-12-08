#include "SE.h"
#include "Entity/CBaseEntity.h"
#include "Interfaces/CPrediction.h"
#include "Simulation.h"

void PlayerDataBackup::Store(CBasePlayer* player) {
	m_vecOrigin = player->GetAbsOrigin();
	m_vecVelocity = player->GetVelocity();
	m_vecBaseVelocity = player->GetBaseVelocity();
	m_vecViewOffset = player->GetViewOffset();
	m_hGroundEntity = player->GetGroundEntity();
	m_fFlags = player->GetFlags();
	m_flDucktime = player->GetDuckTime();
	m_flDuckJumpTime = player->GetDuckJumpTime();
	m_bDucked = player->IsDucked();
	m_bDucking = player->IsDucking();
	m_bInDuckJump = player->IsInDuckJump();
}

void PlayerDataBackup::Restore(CBasePlayer* player) {
	player->GetAbsOrigin() = m_vecOrigin;
	player->GetVelocity() = m_vecVelocity;
	player->GetBaseVelocity() = m_vecBaseVelocity;
	player->GetViewOffset() = m_vecViewOffset;
	player->GetGroundEntity() = m_hGroundEntity;
	player->GetFlags() = m_fFlags;
	player->GetDuckTime() = m_flDucktime;
	player->GetDuckJumpTime() = m_flDuckJumpTime;
	player->IsDucked() = m_bDucked;
	player->IsDucking() = m_bDucking;
	player->IsInDuckJump() = m_bInDuckJump;
}

MovementSimulation::MovementSimulation() : _player(nullptr), _moveData{ 0 } {

}

void MovementSimulation::Start(CBasePlayer* player) {
	_player = player;

	player->GetCurrentCommand() = &_dummyCmd;

	_playerDataBackup.Store(player);

	_oldInPrediction = g_pPrediction->GetInPrediction();
	_oldFirstTimePredicted = g_pPrediction->GetIsFirstTimePredicted();
	_oldFrameTime = g_pGlobalVars->m_flFrameTime;

	// the hacks that make it work
	{
		if (player->GetFlags() & static_cast<int>(EntityFlags::DUCKING)) {
			// breaks origin's z if FL_DUCKING is not removed
			player->GetFlags() &= ~static_cast<int>(EntityFlags::DUCKING);
			// (mins/maxs will be fine when ducking as long as m_bDucked is true)
			player->IsDucked() = true;
			player->GetDuckTime() = 0.0f;
			player->GetDuckJumpTime() = 0.0f;
			player->IsDucking() = false;
			player->IsInDuckJump() = false;
		}

		player->GetGroundEntity() = NULL;

		if (player->GetFlags() & static_cast<int>(EntityFlags::ONGROUND))
			player->GetAbsOrigin().z += 0.03125f; //to prevent getting stuck in the ground

	}

	// Setup move data
	SetupMoveData(player);
}

void MovementSimulation::SimulateTick() {
	if (!_player)
		return;

	g_pPrediction->GetInPrediction() = true;
	g_pPrediction->GetIsFirstTimePredicted() = false;
	g_pGlobalVars->m_flFrameTime = g_pGlobalVars->m_flTickInterval;

	g_pMovement->ProcessMovement(_player, &_moveData);
}

void MovementSimulation::Finish() {
	if (!_player)
		return;

	_player->GetCurrentCommand() = nullptr;

	_playerDataBackup.Restore(_player);

	g_pPrediction->GetInPrediction() = _oldInPrediction;
	g_pPrediction->GetIsFirstTimePredicted() = _oldFirstTimePredicted;
	g_pGlobalVars->m_flFrameTime = _oldFrameTime;

	_player = nullptr;

	memset(&_moveData, 0, sizeof(CMoveData));
	memset(&_playerDataBackup, 0, sizeof(PlayerDataBackup));
}

void MovementSimulation::SetupMoveData(CBasePlayer* player) {
	_moveData.m_bFirstRunOfFunctions = false;
	_moveData.m_bGameCodeMovedPlayer = false;
	_moveData.m_nPlayerHandle = player->GetRefEHandle();
	_moveData.m_vecVelocity = player->GetVelocity();
	_moveData.m_vecAbsOrigin = player->GetAbsOrigin();
	_moveData.m_vecViewAngles = { player->EyePitch(), player->EyeYaw(), 0.0f };

	Vector forward = _moveData.m_vecViewAngles.Forward();
	Vector right = _moveData.m_vecViewAngles.Right();
	_moveData.m_flForwardMove = (_moveData.m_vecVelocity.y - right.y / right.x * _moveData.m_vecVelocity.x) / (forward.y - right.y / right.x * forward.x);
	_moveData.m_flSideMove = (_moveData.m_vecVelocity.x - forward.x * _moveData.m_flForwardMove) / right.x;
}

MovementSimulation g_pSimulate;