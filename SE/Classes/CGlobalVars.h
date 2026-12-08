#pragma once

class CGlobalVars {
	public:
		float	m_flRealTime;
		int		m_iFrameCount;
		float	m_flAbsoluteFrameTime;
		float	m_flCurTime;
		float	m_flFrameTime;
		int		m_iMaxClients;
		int		m_iTickCount;
		float	m_flTickInterval;
		float	m_flInterpAmount;
		int		m_iSimTicksThisFrame;
		int		m_iNetworkProtocol;
		void*   m_pSaveData;

	private:
		bool	m_bClient;
		int		m_nTimestampNetworkingBase;
		int		m_nTimestampRandomizeWindow;
};
