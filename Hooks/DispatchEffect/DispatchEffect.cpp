#include "DispatchEffect.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"

struct CEffectData {
	Vector			m_vOrigin;
	Vector			m_vStart;
	Vector			m_vNormal;
	Angle			m_vAngles;
	int				m_fFlags;
	int				m_nEntIndex;
	float			m_flScale;
	float			m_flMagnitude;
	float			m_flRadius;
	int				m_nAttachmentIndex;
	short			m_nSurfaceProp;
	int				m_nMaterial;
	int				m_nDamageType;
	int				m_nHitbox;
	unsigned char	m_nColor;
};

using ClientEffectCallback = void(__cdecl*)(const CEffectData& data);

class CClientEffectRegistration {
	public:
		const char* m_pEffectName;
		ClientEffectCallback m_pFunction;
		CClientEffectRegistration* m_pNext;
};

ClientEffectCallback oDispatchEffect = nullptr;
void __cdecl hkDispatchEffect(const CEffectData& data) {
	bool bShouldDispatch = true; 

    if (g_rClient) {
        Callbacks.Call("DispatchEffect", [&data](CLuaInterface* L) {
			L->PushUserType_Value<CEffectData>(data, LUATYPE_EffectData);
            return 1;
        }, [&bShouldDispatch](CLuaInterface* L) {
             if (L->IsType(-1, LUATYPE_Bool))
                 bShouldDispatch = L->GetBool(-1);
        });
    }

	if (bShouldDispatch) {
		oDispatchEffect(data);
	}
}

void DispatchEffect::Create() {
	static CClientEffectRegistration* s_pHead = *reinterpret_cast<CClientEffectRegistration**>(Memory::GetAbsAddress(Memory::FindSignature("client.dll", "48 89 5C 24 30 48 8B 1D ?? ?? ?? ?? 48 85 DB") + 0x5));

	for (CClientEffectRegistration* pReg = s_pHead; pReg; pReg = pReg->m_pNext) {
		if (pReg->m_pEffectName && strcmp(pReg->m_pEffectName, "Impact") == 0) {
			oDispatchEffect = pReg->m_pFunction;
			pReg->m_pFunction = hkDispatchEffect;
		}
	}

	Log(LT_SCS, "Hooked DispatchEffect");
}

void DispatchEffect::Destroy() {
	static CClientEffectRegistration* s_pHead = *reinterpret_cast<CClientEffectRegistration**>(Memory::GetAbsAddress(Memory::FindSignature("client.dll", "48 89 5C 24 30 48 8B 1D ?? ?? ?? ?? 48 85 DB") + 0x5));

	for (CClientEffectRegistration* pReg = s_pHead; pReg; pReg = pReg->m_pNext) {
		if (pReg->m_pEffectName && strcmp(pReg->m_pEffectName, "Impact") == 0) {
			pReg->m_pFunction = oDispatchEffect;
		}
	}
}
