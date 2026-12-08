#include "SwapBuffers.h"
#include "../../Lua/Lua/CallbackSystem.h"

using SwapBuffersFn = void(__fastcall*)();
SwapBuffersFn oSB = nullptr;

void __fastcall hkSwapBuffers() {
    static void* pSnapshot = (void*)(Memory::FindSignature("engine.dll", "40 55 48 8D AC 24 ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 85 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 48 89 B4 24 ?? ?? ?? ?? 48 8B 01 FF 90") + 0x49D);

    void* pRet = _ReturnAddress();

    if (pRet == pSnapshot && g_rClient) {
        g_pSurface->StartDrawing();
        Callbacks.Call("PostRender", EMPTY_CALLBACK_ARGUMENTS, EMPTY_CALLBACK_RETURN);
        g_pSurface->FinishDrawing();
    }

    oSB();
}

void SwapBuffer::Create() {
    MH_CreateHook((void*)Memory::RelativeToReal(Memory::FindSignature("engine.dll", "E8 ?? ?? ?? ?? FF 15 ?? ?? ?? ?? 0F 57 F6"), 1, 5), &hkSwapBuffers, reinterpret_cast<void**>(&oSB));
    Log(LT_SCS, "Hooked Shader_SwapBuffers");
}

void SwapBuffer::Destroy() {}