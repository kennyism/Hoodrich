#include "VAudio.h"
#include "../../SE/Vector.h"
#include "../../Lua/Lua/CallbackSystem.h"

using VAudioLogFn = void*(__fastcall*)(int, const char* msg, ...);
VAudioLogFn oVAudioLog = nullptr;

void* __fastcall VAudioLog(int iUnk, const char* msg, ...) {
	return oVAudioLog(iUnk, "");
}


class CSfxTable
{
public:
	int					m_namePoolIndex;
	void* pSource;

	bool				m_bUseErrorFilename : 1;
	bool				m_bIsUISound : 1;
	bool				m_bIsLateLoad : 1;
	bool				m_bMixGroupsCached : 1;
	UINT				m_mixGroupCount;
	// UNDONE: Use a fixed bit vec here?
	UINT				m_mixGroupList[8];

private:
	// Only set in debug mode so you can see the name.
	const char* m_pDebugName;
};


enum soundlevel_t
{
	SNDLVL_NONE = 0,

	SNDLVL_20dB = 20,			// rustling leaves
	SNDLVL_25dB = 25,			// whispering
	SNDLVL_30dB = 30,			// library
	SNDLVL_35dB = 35,
	SNDLVL_40dB = 40,
	SNDLVL_45dB = 45,			// refrigerator

	SNDLVL_50dB = 50,	// 3.9	// average home
	SNDLVL_55dB = 55,	// 3.0

	SNDLVL_IDLE = 60,	// 2.0	
	SNDLVL_60dB = 60,	// 2.0	// normal conversation, clothes dryer

	SNDLVL_65dB = 65,	// 1.5	// washing machine, dishwasher
	SNDLVL_STATIC = 66,	// 1.25

	SNDLVL_70dB = 70,	// 1.0	// car, vacuum cleaner, mixer, electric sewing machine

	SNDLVL_NORM = 75,
	SNDLVL_75dB = 75,	// 0.8	// busy traffic

	SNDLVL_80dB = 80,	// 0.7	// mini-bike, alarm clock, noisy restaurant, office tabulator, outboard motor, passing snowmobile
	SNDLVL_TALKING = 80,	// 0.7
	SNDLVL_85dB = 85,	// 0.6	// average factory, electric shaver
	SNDLVL_90dB = 90,	// 0.5	// screaming child, passing motorcycle, convertible ride on frw
	SNDLVL_95dB = 95,
	SNDLVL_100dB = 100,	// 0.4	// subway train, diesel truck, woodworking shop, pneumatic drill, boiler shop, jackhammer
	SNDLVL_105dB = 105,			// helicopter, power mower
	SNDLVL_110dB = 110,			// snowmobile drvrs seat, inboard motorboat, sandblasting
	SNDLVL_120dB = 120,			// auto horn, propeller aircraft
	SNDLVL_130dB = 130,			// air raid siren

	SNDLVL_GUNFIRE = 140,	// 0.27	// THRESHOLD OF PAIN, gunshot, jet engine
	SNDLVL_140dB = 140,	// 0.2

	SNDLVL_150dB = 150,	// 0.2

	SNDLVL_180dB = 180,			// rocket launching

	// NOTE: Valid soundlevel_t values are 0-255.
	//       256-511 are reserved for sounds using goldsrc compatibility attenuation.
};


struct StartSoundParams_t {

	bool			staticsound;
	int				userdata;
	int				soundsource;
	int				entchannel;
	CSfxTable* pSfx;
	Vector			origin;
	Vector			direction;
	bool			bUpdatePositions;
	float			fvol;
	soundlevel_t	soundlevel;
	int				flags;
	int				pitch;
	int				specialdsp;
	bool			fromserver;
	float			delay;
	int				speakerentity;
	bool			suppressrecording;
	int				initialStreamPosition;
};


//-----------------------------------------------------------------------------
// forward declarations
//-----------------------------------------------------------------------------
class IMaterial;
class IMesh;
class IVertexBuffer;
class IIndexBuffer;
//-----------------------------------------------------------------------------
// Video mode info..
//-----------------------------------------------------------------------------
struct MaterialVideoMode_t
{
	int m_Width;			// if width and height are 0 and you select 
	int m_Height;			// windowed mode, it'll use the window size
	int m_Format;	// use ImageFormats (ignored for windowed mode)
	int m_RefreshRate;		// 0 == default (ignored for windowed mode)
};

typedef unsigned int   uint;



void __fastcall Push_Entity(CBaseEntity* pEnt) {
	// 40 53 48 83 EC ? 48 8B D9 48 8B 0D ? ? ? ? 48 85 C9 0F 84 ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 48 85 C0 74
	using GetActiveWeaponFn = void(__fastcall*)(CBaseEntity* pEnt);
	static GetActiveWeaponFn _GetActiveWeapon = (GetActiveWeaponFn)Memory::FindSignature("client.dll", "40 53 48 83 EC ? 48 8B D9 48 8B 0D ? ? ? ? 48 85 C9 0F 84 ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 48 85 C0 74");

	return _GetActiveWeapon(pEnt);
}

struct MaterialSystem_Config_t
{

	void SetFlag(unsigned int flag, bool val)
	{
		if (val)
		{
			m_Flags |= flag;
		}
		else
		{
			m_Flags &= ~flag;
		}
	}

	// control panel stuff
	MaterialVideoMode_t m_VideoMode;
	float m_fMonitorGamma;
	float m_fGammaTVRangeMin;
	float m_fGammaTVRangeMax;
	float m_fGammaTVExponent;
	bool m_bGammaTVEnabled;

	int m_nAASamples;
	int m_nForceAnisotropicLevel;
	int skipMipLevels;
	int dxSupportLevel;
	unsigned int m_Flags;
	bool bEditMode;				// true if in Hammer.
	unsigned char proxiesTestMode;	// 0 = normal, 1 = no proxies, 2 = alpha test all, 3 = color mod all
	bool bCompressedTextures;
	bool bFilterLightmaps;
	bool bFilterTextures;
	bool bReverseDepth;
	bool bBufferPrimitives;
	bool bDrawFlat;
	bool bMeasureFillRate;
	bool bVisualizeFillRate;
	bool bNoTransparency;
	bool bSoftwareLighting;
	bool bAllowCheats;
	char nShowMipLevels;
	bool bShowLowResImage;
	bool bShowNormalMap;
	bool bMipMapTextures;
	unsigned char nFullbright;
	bool m_bFastNoBump;
	bool m_bSuppressRendering;

	// debug modes
	bool bShowSpecular; // This is the fast version that doesn't require reloading materials
	bool bShowDiffuse;  // This is the fast version that doesn't require reloading materials

	// misc
	int m_nReserved;	// Currently unused

	// No depth bias
	float m_SlopeScaleDepthBias_Normal;
	float m_DepthBias_Normal;

	// Depth bias for rendering decals closer to the camera
	float m_SlopeScaleDepthBias_Decal;
	float m_DepthBias_Decal;

	// Depth bias for biasing shadow depth map rendering away from the camera
	float m_SlopeScaleDepthBias_ShadowMap;
	float m_DepthBias_ShadowMap;

	uint m_WindowedSizeLimitWidth;
	uint m_WindowedSizeLimitHeight;
	int m_nAAQuality;
	bool m_bShadowDepthTexture;
	bool m_bMotionBlur;
	bool m_bSupportFlashlight;

	int m_nVRModeAdapter;

};

using SDSFn = int(*)(StartSoundParams_t&);
SDSFn oS_StartDynamicSound = nullptr;

int S_StartDynamicSound(StartSoundParams_t& params) {
	if (g_rClient) {
		Callbacks.Call("S_StartDynamicSound", [&params](CLuaInterface* L) {
			L->CreateTable();

			Push_Entity(g_pEntityList->GetClientEntity(params.soundsource));
			L->SetField(-2, "m_pEntity");

			L->PushVector(params.origin);
			L->SetField(-2, "m_vecOrigin");

			L->PushBool(params.fromserver);
			L->SetField(-2, "m_bFromServer");

			return 1; }, EMPTY_CALLBACK_RETURN);
	}

	return oS_StartDynamicSound(params);
}


using OCFGFn = bool(*)(void*, MaterialSystem_Config_t&, bool);
OCFGFn oOverrideCfg = nullptr;

bool OverrideConfig(void* pThis, MaterialSystem_Config_t& cfg, bool bForceUpdate) {
	if (g_rClient) {
		Callbacks.Call("OverrideConfig", EMPTY_CALLBACK_ARGUMENTS, [&cfg](CLuaInterface* L) {
			if (L->IsType(-1, LUATYPE_Bool)) {
				cfg.nFullbright = L->GetBool(-1);
			}
		});
	}

	return oOverrideCfg(pThis, cfg, bForceUpdate);
}

// (void*)Memory::FindSignature("client.dll", "48 8B C4 48 89 58 ? F3 0F 11 48"))

using ShouldInterpFn = bool(*)(CBaseEntity*, float);
ShouldInterpFn oShouldInterp = nullptr;

bool ShouldInterpolate(CBaseEntity* pThis, float flCurTime) {
	bool ShouldCallOriginal = true; 
	if (g_rClient) {
		Callbacks.Call("ShouldInterpolate", [pThis](CLuaInterface* L) {
			Push_Entity(pThis);

		return 1; }, [&ShouldCallOriginal](CLuaInterface* L) {
			if (L->IsType(-1, LUATYPE_Bool)) {
				ShouldCallOriginal = L->GetBool(-1);
			}
		});
	}

	if (ShouldCallOriginal) {
		return oShouldInterp(pThis, flCurTime);
	} else {
		return true;
	}
}

struct FireBulletsInfo_t {
	int m_iShots;
	Vector m_vecSrc;
	Vector m_vecDirShooting;
	Vector m_vecSpread;
	float m_flDistance;
	int m_iAmmoType;
	int m_iTracerFreq;
	float m_flDamage;
	int m_iPlayerDamage; // Damage to be used instead of m_flDamage if we hit a
	// player
	int m_nFlags;        // See FireBulletsFlags_t
	float m_flDamageForceScale;
	CBaseEntity* m_pAttacker;
	CBaseEntity* m_pAdditionalIgnoreEnt;
	bool m_bPrimaryAttack;
	bool m_bUseServerRandomSeed;
};

using FireBulletsFn = __int64(*)(CBaseEntity*, FireBulletsInfo_t&);
FireBulletsFn oFireBullets = nullptr;


__int64 FireBullets(CBaseEntity* pThis, FireBulletsInfo_t& i) {
	if (g_rClient) {
		Callbacks.Call("FireBullets", [&i, pThis](CLuaInterface* L) {
			L->CreateTable();
			L->PushVector(i.m_vecSpread);
			L->SetField(-2, "m_vecSpread");

			Push_Entity(i.m_pAttacker);
			L->SetField(-2, "m_pAttacker");
		return 1; }, EMPTY_CALLBACK_RETURN);
	}

	__int64 iRet = oFireBullets(pThis, i);

	if (g_rClient) {
		Callbacks.Call("PostFireBullets", [&i, pThis](CLuaInterface* L) {
			L->CreateTable();
			L->PushVector(i.m_vecSpread);
			L->SetField(-2, "m_vecSpread");

			Push_Entity(i.m_pAttacker);
			L->SetField(-2, "m_pAttacker");
		return 1; }, EMPTY_CALLBACK_RETURN);
	}

	return iRet;
}


void VAudio::Create() {
	MH_CreateHook((void*)Memory::FindSignature("vaudio_speex.dll", "48 89 54 24 ? 4C 89 44 24 ? 4C 89 4C 24"), &VAudioLog, reinterpret_cast<void**>(&oVAudioLog));
	MH_CreateHook((void*)Memory::FindSignature("engine.dll", "40 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 ? ? ? ? 48 8B F9 48 8B 0D"), &S_StartDynamicSound, reinterpret_cast<void**>(&oS_StartDynamicSound));
	MH_CreateHook((void*)Memory::FindSignature("materialsystem.dll", "40 55 53 57 41 56"), &OverrideConfig, reinterpret_cast<void**>(&oOverrideCfg));
	MH_CreateHook((void*)Memory::FindSignature("client.dll", "48 8B C4 48 89 58 ? F3 0F 11 48"), &ShouldInterpolate, reinterpret_cast<void**>(&oShouldInterp));
	MH_CreateHook((void*)Memory::FindSignature("client.dll", "40 55 53 56 57 41 54 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 44 0F 29 8C 24"), &FireBullets, reinterpret_cast<void**>(&oFireBullets));
	Log(LT_SCS, "Hooked S_StartDynamicSound");
	Log(LT_SCS, "Hooked IMaterialSystem::OverrideMaterialConfig");
	Log(LT_SCS, "Hooked CBaseEntity::ShouldInterpolate");
	Log(LT_SCS, "Hooked CBaseEntity::FireBullets");

}

void VAudio::Destroy() {}

