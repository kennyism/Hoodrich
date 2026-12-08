#include "OverrideView.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"
#include "../../SE/Classes/CViewSetup.h"

using OverrideViewFn = bool(__fastcall*)(ClientModeShared*, CViewSetup*);
OverrideViewFn oOverrideView = nullptr;

extern float flVMFOV;
extern bool bVMFOVModified;
extern float g_flOriginal;
bool __fastcall hkOverrideView(ClientModeShared* pThis, CViewSetup* pViewSetup) {
    bVMFOVModified = false;


    if (g_rClient) {
        auto it = Callbacks.GetCallbacks("OverrideView");
        if (it && !it->empty()) {
            for (auto& pCallback : *it) {
                AutoStack StackGuard(g_rClient);
                g_rClient->ReferencePush(pCallback->m_iReference);

                g_rClient->PushVector(pViewSetup->m_vecOrigin);
                g_rClient->PushAngle(pViewSetup->m_angAngles);
                g_rClient->PushNumber(pViewSetup->m_flFOV);
                g_rClient->PushNumber(flVMFOV);

                g_rClient->PCall(4, 4, 0);

                int iTop = g_rClient->Top();

                if (iTop >= 4 && g_rClient->IsType(-4, LUATYPE_Vector)) {
                    pViewSetup->m_vecOrigin = g_rClient->GetVector(-4);
                }

                if (iTop >= 3 && g_rClient->IsType(-3, LUATYPE_Angle)) {
                    pViewSetup->m_angAngles = g_rClient->GetAngle(-3);
                }

                if (iTop >= 2 && g_rClient->IsType(-2, LUATYPE_Number)) {
                    pViewSetup->m_flFOV = (float)g_rClient->GetNumber(-2);
                }

                if (iTop >= 1 && g_rClient->IsType(-1, LUATYPE_Number)) {
                    float newViewModelFOV = (float)g_rClient->GetNumber(-1);

                    if (newViewModelFOV != g_flOriginal) {
                        flVMFOV = newViewModelFOV;
                        bVMFOVModified = true;
                    }
                }
            }
        }
    }

	return oOverrideView(pThis, pViewSetup);
}

void OverrideView::Create() {
	MH_CreateHook(VMT::GetVTable(g_pClientMode)[16], &hkOverrideView, reinterpret_cast<void**>(&oOverrideView));
	Log(LT_SCS, "Hooked ClientModeShared::OverrideView");   
}

void OverrideView::Destroy() {} 