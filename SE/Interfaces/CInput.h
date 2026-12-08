#pragma once

#include <cstdint>
#include "CPrediction.h"
#include "CRC32.h"
#include "../Classes/CUserCmd.h"

class bf_write;
class bf_read;

class CInput {
	// Interface
public:

	virtual		void		Init_All(void);
	virtual		void		Shutdown_All(void);
	virtual		int			GetButtonBits(int);
	virtual		void		CreateMove(int sequence_number, float input_sample_frametime, bool active);
	virtual		void		ExtraMouseSample(float frametime, bool active);
	virtual		bool		WriteUsercmdDeltaToBuffer(bf_write* buf, int from, int to, bool isnewcommand);
	virtual		void		EncodeUserCmdToBuffer(bf_write& buf, int slot);
	virtual		void		DecodeUserCmdFromBuffer(bf_read& buf, int slot);

	virtual		CUserCmd* GetUserCmd(int sequence_number);

	virtual		void		MakeWeaponSelection(void* weapon);

	virtual		float		KeyState(void* key);
	virtual		int			KeyEvent(int down, void* keynum, const char* pszCurrentBinding);
	virtual		void* FindKey(const char* name); // kbutton_t*

	virtual		void		ControllerCommands(void);
	virtual		void		Joystick_Advanced(void);
	virtual		void		Joystick_SetSampleTime(float frametime);
	virtual		void		IN_SetSampleTime(float frametime);

	virtual		void		AccumulateMouse(void);
	virtual		void		ActivateMouse(void);
	virtual		void		DeactivateMouse(void);

	virtual		void		ClearStates(void);
	virtual		float		GetLookSpring(void);

	virtual		void		GetFullscreenMousePos(int* mx, int* my, int* unclampedx = NULL, int* unclampedy = NULL);
	virtual		void		SetFullscreenMousePos(int mx, int my);
	virtual		void		ResetMouse(void);

	//	virtual		bool		IsNoClipping( void );
	virtual		float		GetLastForwardMove(void);
	virtual		float		Joystick_GetForward(void);
	virtual		float		Joystick_GetSide(void);
	virtual		float		Joystick_GetPitch(void);
	virtual		float		Joystick_GetYaw(void);
	virtual		void		ClearInputButton(int bits);

	virtual		void		CAM_Think(void);
	virtual		int			CAM_IsThirdPerson(void);
	virtual		void		CAM_ToThirdPerson(void);
	virtual		void		CAM_ToFirstPerson(void);
	virtual		void		CAM_StartMouseMove(void);
	virtual		void		CAM_EndMouseMove(void);
	virtual		void		CAM_StartDistance(void);
	virtual		void		CAM_EndDistance(void);
	virtual		int			CAM_InterceptingMouse(void);

	// orthographic camera info
	virtual		void		CAM_ToOrthographic();
	virtual		bool		CAM_IsOrthographic() const;
	virtual		void		CAM_OrthographicSize(float& w, float& h) const;

	virtual		float		CAM_CapYaw(float fVal) const { return fVal; }
	virtual		float		CAM_CapPitch(float fVal) const { return fVal; }

#if defined( HL2_CLIENT_DLL )
	// IK back channel info
	virtual		void		AddIKGroundContactInfo(int entindex, float minheight, float maxheight);
#endif
	virtual		void		LevelInit(void);

	virtual		void		CAM_SetCameraThirdData(void* pCameraData, const Angle& vecCameraOffset);
	virtual		void		CAM_CameraThirdThink(void);

	virtual	bool		EnableJoystickMode();

	virtual void AdjustYaw(float speed, Angle& viewangles);
	virtual void ApplyMouse(Angle& viewangles, CUserCmd* cmd, float mouse_x, float mouse_y);
	virtual void MouseMove(CUserCmd* cmd);

	// Joystick  movement input helpers
	virtual float JoyStickAdjustYaw(float flSpeed) { return flSpeed; }

	typedef struct
	{
		unsigned int AxisFlags;
		unsigned int AxisMap;
		unsigned int ControlMap;
	} joy_axis_t;

	enum
	{
		GAME_AXIS_NONE = 0,
		GAME_AXIS_FORWARD,
		GAME_AXIS_PITCH,
		GAME_AXIS_SIDE,
		GAME_AXIS_YAW,
		MAX_GAME_AXES
	};

	enum
	{
		CAM_COMMAND_NONE = 0,
		CAM_COMMAND_TOTHIRDPERSON = 1,
		CAM_COMMAND_TOFIRSTPERSON = 2
	};

	enum
	{
		MOUSE_ACCEL_THRESHHOLD1 = 0,	// if mouse moves > this many mickey's double it
		MOUSE_ACCEL_THRESHHOLD2,		// if mouse moves > this many mickey's double it a second time
		MOUSE_SPEED_FACTOR,				// 0 = disabled, 1 = threshold 1 enabled, 2 = threshold 2 enabled

		NUM_MOUSE_PARAMS,
	};

	// Has the mouse been initialized?
	bool		m_fMouseInitialized;
	// Is the mosue active?
	bool		m_fMouseActive;
	// Has the joystick advanced initialization been run?
	bool		m_fJoystickAdvancedInit;
	// Used to support hotplugging by reinitializing the advanced joystick system when we toggle between some/none joysticks.
	bool		m_fHadJoysticks;

	// Accumulated mouse deltas
	float		m_flAccumulatedMouseXMovement;
	float		m_flAccumulatedMouseYMovement;
	float		m_flPreviousMouseXPosition;
	float		m_flPreviousMouseYPosition;
	float		m_flRemainingJoystickSampleTime;
	float		m_flKeyboardSampleTime;

	// Flag to restore systemparameters when exiting
	bool		m_fRestoreSPI;
	// Original mouse parameters
	int			m_rgOrigMouseParms[NUM_MOUSE_PARAMS];
	// Current mouse parameters.
	int			m_rgNewMouseParms[NUM_MOUSE_PARAMS];
	bool		m_rgCheckMouseParam[NUM_MOUSE_PARAMS];
	// Are the parameters valid
	bool		m_fMouseParmsValid;
	// Joystick Axis data
	joy_axis_t m_rgAxes[6];
	// List of queryable keys
	void* m_pKeys;

	// Is the 3rd person camera using the mouse?
	bool		m_fCameraInterceptingMouse;
	// Are we in 3rd person view?
	bool		m_fCameraInThirdPerson;
	// Should we move view along with mouse?
	bool		m_fCameraMovingWithMouse;


	// Is the camera in distance moving mode?
	bool		m_fCameraDistanceMove;
	// Old and current mouse position readings.
	int			m_nCameraOldX;
	int			m_nCameraOldY;
	int			m_nCameraX;
	int			m_nCameraY;

	// orthographic camera settings
	bool		m_CameraIsOrthographic;

	Angle		m_angPreviousViewAngles;

	float		m_flLastForwardMove;

	float m_flPreviousJoystickForward;
	float m_flPreviousJoystickSide;
	float m_flPreviousJoystickPitch;
	float m_flPreviousJoystickYaw;

	class CVerifiedUserCmd {
	public:
		CUserCmd	m_cmd;
		CRC32_t		m_crc;
	};

	CUserCmd* m_pCommands;
	CVerifiedUserCmd* m_pVerifiedCommands;

	//CameraThirdData_t* m_pCameraThirdData;

	// Set until polled by CreateMove and cleared
	//CHandle< C_BaseCombatWeapon > m_hSelectedWeapon;




	CVerifiedUserCmd* GetVerifiedCommand(int seq) {
		CVerifiedUserCmd* verifiedCmd = reinterpret_cast<CVerifiedUserCmd*>(reinterpret_cast<std::uintptr_t>(m_pVerifiedCommands) + 328 * (seq % 90));
		return verifiedCmd;
	}

};