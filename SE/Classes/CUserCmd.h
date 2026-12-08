#pragma once
#include "../Vector.h"
#include "../Interfaces/CRC32.h"
#include <vcruntime_string.h>
#include <cstdint>

class CUserCmd {
	public:
		CUserCmd() {
			Reset();
		}

		void Reset() {
			memset(this, 0, sizeof(CUserCmd));
		}

		int m_iCommandNumber;
		int m_iTickCount;
		Angle m_angViewAngles;
		float m_flForwardMove;
		float m_flSideMove;
		float m_flUpMove;
		int m_iButtons;
		unsigned char m_chImpulse;
		int m_iWeaponSelect;
		int m_iWeaponSubType;
		int m_iRandomSeed;
		short m_shMouseX;
		short m_shMouseY;
		bool m_bHasBeenPredicted;
		char m_chButtonsPressed[5];
		char ScrollWheelSpeed; 
		bool m_bContext;	
		Vector m_vecContext;
		bool m_bIsTyping;
		Vector m_vecMotionSensorPositions[20];
		bool m_bForced;	

		CRC32_t GetChecksum() {
			CRC32_t checksum;

			CRC32::Init(&checksum);

			CRC32::ProcessBuffer(&checksum, &m_iCommandNumber, sizeof(m_iCommandNumber));
			CRC32::ProcessBuffer(&checksum, &m_iTickCount, sizeof(m_iTickCount));
			CRC32::ProcessBuffer(&checksum, &m_angViewAngles, sizeof(m_angViewAngles));
			CRC32::ProcessBuffer(&checksum, &m_flForwardMove, sizeof(m_flForwardMove));
			CRC32::ProcessBuffer(&checksum, &m_flSideMove, sizeof(m_flSideMove));
			CRC32::ProcessBuffer(&checksum, &m_flUpMove, sizeof(m_flUpMove));
			CRC32::ProcessBuffer(&checksum, &m_iButtons, sizeof(m_iButtons));
			CRC32::ProcessBuffer(&checksum, &m_chImpulse, sizeof(m_chImpulse));
			CRC32::ProcessBuffer(&checksum, &m_iWeaponSelect, sizeof(m_iWeaponSelect));
			CRC32::ProcessBuffer(&checksum, &m_iWeaponSubType, sizeof(m_iWeaponSubType));
			CRC32::ProcessBuffer(&checksum, &m_iRandomSeed, sizeof(m_iRandomSeed));
			CRC32::ProcessBuffer(&checksum, &m_shMouseX, sizeof(m_shMouseX));
			CRC32::ProcessBuffer(&checksum, &m_shMouseY, sizeof(m_shMouseY));

			CRC32::Final(&checksum);

			return checksum;
		}
};
