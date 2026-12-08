#pragma once
#include "../Vector.h"
#include <cstdint>
class CBasePlayer;

class CMoveData {
	public:
		bool			m_bFirstRunOfFunctions : 1;
		bool			m_bGameCodeMovedPlayer : 1;
		uint32_t	m_nPlayerHandle;
		int				m_nImpulseCommand;
		Angle			m_vecViewAngles;
		Vector			m_vecAbsViewAngles;
		int				m_nButtons;
		int				m_nOldButtons;
		float			m_flForwardMove;
		float			m_flOldForwardMove;
		float			m_flSideMove;
		float			m_flUpMove;
		float			m_flMaxSpeed;
		float			m_flClientMaxSpeed;
		Vector			m_vecVelocity;
		Angle			m_vecAngles;
		Angle			m_vecOldAngles;
		float			m_outStepHeight;
		Vector			m_outWishVel;
		Vector			m_outJumpVel;
		Vector			m_vecConstraintCenter;
		float			m_flConstraintRadius;
		float			m_flConstraintWidth;
		float			m_flConstraintSpeedFactor;

		const Vector& GetAbsOrigin() const;

		Vector			m_vecAbsOrigin;										

};

inline const Vector& CMoveData::GetAbsOrigin() const {
	return m_vecAbsOrigin;
}

class IGameMovement {
	public:
		virtual			~IGameMovement(void) {}

		// Process the current movement command
		virtual void	ProcessMovement(CBasePlayer* pPlayer, CMoveData* pMove) = 0;
		virtual void	StartTrackPredictionErrors(CBasePlayer* pPlayer) = 0;
		virtual void	FinishTrackPredictionErrors(CBasePlayer* pPlayer) = 0;
		virtual void	DiffPrint(char const* fmt, ...) = 0;

		// Allows other parts of the engine to find out the normal and ducked player bbox sizes
		virtual Vector	GetPlayerMins(bool ducked) const = 0;
		virtual Vector	GetPlayerMaxs(bool ducked) const = 0;
		virtual Vector  GetPlayerViewOffset(bool ducked) const = 0;

		virtual void	_OffsetFunction() = 0; // It's some pure virtual function . . .
		virtual void	TracePlayerBBox() = 0; // these may be incorrect.. compared with .dylib and it has 1 less func
		virtual void	TryTouchGround() = 0;
		virtual void	PlayerSolidMask() = 0;
		virtual void	Unknown() = 0; // ???

		// Does most of the player movement logic.
		// Returns with origin, angles, and velocity modified in place.
		// were contacted during the move.
		virtual void	PlayerMove(void) = 0;
};
