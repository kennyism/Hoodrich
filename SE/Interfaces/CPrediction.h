#pragma once
#include "../../Util/Util.h"
#include "IMovement.h"
#include "../Interfaces/IMoveHelper.h"

class CUserCmd;
class CBasePlayer;
class CBaseEntity;
class Vector;
class Angle;



class CPrediction {
	public:
		virtual			~CPrediction(void) = 0;
		virtual void	Init(void) = 0;
		virtual void	Shutdown(void) = 0;

		// IPrediction

		// World update ( un-modded ) most recently received
		// Is frame data valid
		// Last command acknowledged to have been run by server (un-modded)
		// Last command (most recent) sent to server (un-modded)
		virtual void    Update(int startframe, bool validframe, int incoming_acknowledged, int outgoing_command) = 0;

		virtual void	OnReceivedUncompressedPacket(void) = 0;
		virtual void	PreEntityPacketReceived(int commands_acknowledged, int current_world_update_packet) = 0;
		virtual void	PostEntityPacketReceived(void) = 0;
		virtual void	PostNetworkDataReceived(int commands_acknowledged) = 0;
		virtual bool	InPrediction(void) const = 0;
		virtual bool	IsFirstTimePredicted(void) const = 0;
		virtual int		GetIncomingPacketNumber(void) const = 0;

		// The engine needs to be able to access a few predicted values
		virtual void	GetViewOrigin(Vector& org) = 0;
		virtual void	SetViewOrigin(Vector& org) = 0;
		virtual void	GetViewAngles(Angle& ang) = 0;
		virtual void	SetViewAngles(Angle& ang) = 0;

		virtual void	GetLocalViewAngles(Angle& ang) = 0;
		virtual void	SetLocalViewAngles(Angle& ang) = 0;

		virtual void	RunCommand(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* moveHelper) = 0;

		// Internal

		virtual void	SetupMove(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* pHelper, CMoveData* move) = 0;
		virtual void	FinishMove(CBasePlayer* player, CUserCmd* ucmd, CMoveData* move) = 0;
		virtual void	SetIdealPitch(CBasePlayer* player, const Vector& origin, const Angle& angles, const Vector& viewheight) = 0;

		virtual void	_Update(bool received_new_world_update, bool validframe, int incoming_acknowledged, int outgoing_command) = 0; 

		// Future kennedy if you ever use these they might be broken already, they were ripped from zxcmodule
		// Although, this is a very old unused class

		bool& GetInPrediction() const noexcept {
			return *reinterpret_cast<bool*>(reinterpret_cast<std::uintptr_t>(this) + 0x0C);
		}

		bool& GetIsFirstTimePredicted() const noexcept {
			return *reinterpret_cast<bool*>(reinterpret_cast<std::uintptr_t>(this) + 0x0D);
		}
};