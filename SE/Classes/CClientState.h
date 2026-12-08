#pragma once
#include "../Vector.h"

#define SIGNONSTATE_NONE		0
#define SIGNONSTATE_CHALLENGE	1
#define SIGNONSTATE_CONNECTED	2
#define SIGNONSTATE_NEW			3
#define SIGNONSTATE_PRESPAWN	4
#define SIGNONSTATE_SPAWN		5
#define SIGNONSTATE_FULL		6
#define SIGNONSTATE_CHANGELEVEL	7

class CClientState {
	public:
		int m_nDeltaTick;

		char pad_0001[1380];

		float		m_flLastServerTickTime;
		bool		insimulation;

		int			oldtickcount;
		float		m_tickRemainder;
		float		m_frameTime;

		int			lastoutgoingcommand;
		int			chokedcommands;
		int			last_command_ack;
		int			command_ack;
		int			m_nSoundSequence;
		bool		ishltv;

		char		pad_0002[75];

		Angle		m_angViewAngles;
};