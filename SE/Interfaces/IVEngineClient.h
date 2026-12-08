#pragma once
#include "../../Util/Util.h"

#include "../Vector.h"
#include "../Classes/Const.h"

class INetChannelInfo;
class INetChannel;
class IVEngineClient {
	public:
		VPROXY(GetScreenSize, 5, void, (int& width, int& height), VWRAP(width), VWRAP(height))
		VPROXY(GetPlayerInfo, 8, bool, (int idx, PlayerInfo_t* Info), idx, Info)
		VPROXY(GetLocalPlayer, 12, int, ())
		VPROXY(GetViewAngles, 19, Angle, (Angle& va), va)
		VPROXY(SetViewAngles, 20, void, (Angle& va), va)
		VPROXY(GetNetChannelInfo, 72, INetChannelInfo*, ())
		VPROXY(GetScreenAspectRatio, 95, float, ())
		VPROXY(UnrestrictedCmd, 106, void, (const char* szCmdString), szCmdString)

			INetChannel* GetNetChannel() { return reinterpret_cast<INetChannel*>(GetNetChannelInfo()); }
};