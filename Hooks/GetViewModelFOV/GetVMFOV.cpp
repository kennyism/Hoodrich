#include "GetVMFOV.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"

using GetVMFOVFn = float(*)(void* self);
GetVMFOVFn oGetVMFOV = nullptr;

float flVMFOV = 0.0f;
bool bVMFOVModified = false;
float g_flOriginal = 0.0f; 

float hkGetVMFOV(void* self) {
    float flOriginal = oGetVMFOV(self);
    g_flOriginal = flOriginal; 

    if (bVMFOVModified) {
        return flVMFOV;
    }


    return flOriginal;
}

void GetVMFOV::Create() {
	MH_CreateHook((void*)Memory::FindSignature("client.dll", "40 53 48 83 EC 20 E8 ? ? ? ? 48 8B 0D ? ? ? ?"), &hkGetVMFOV, reinterpret_cast<void**>(&oGetVMFOV));
	Log(LT_SCS, "Hooked GetViewmodelFOV");
}

void GetVMFOV::Destroy() {}

