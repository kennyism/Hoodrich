#pragma once 
#include "../Vector.h"

class CViewSetup {
	public:
		int			x;
		int			m_nUnscaledX;
		int			y;
		int			m_nUnscaledY;
		int			width;
		int			m_nUnscaledWidth;
		int			height;
		int			m_eStereoEye;
		int			m_nUnscaledHeight;
		bool		m_bOrtho;
		float		m_OrthoLeft;
		float		m_OrthoTop;
		float		m_OrthoRight;
		float		m_OrthoBottom;
		float		m_flFOV;
		float		m_flViewModelFOV;
		Vector		m_vecOrigin;
		Angle		m_angAngles;
		float		zNear;
		float		zFar;
		float		zNearViewmodel;
		float		zFarViewmodel;
		bool		m_bRenderToSubrectOfLargerScreen;
		float		m_flAspectRatio;
		bool		m_bOffCenter;
		float		m_flOffCenterTop;
		float		m_flOffCenterBottom;
		float		m_flOffCenterLeft;
		float		m_flOffCenterRight;
		bool		m_bDoBloomAndToneMapping;
		bool		m_bCacheFullSceneState;
		bool        m_bViewToProjectionOverride;
		void*     m_ViewToProjection;
};