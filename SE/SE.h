#pragma once
#include <Windows.h>

#include "Classes/CUserCmd.h"
#include "Interfaces/CHLClient.h"
#include "Interfaces/ClientModeShared.h"
#include "Interfaces/IVEngineClient.h"
#include "Interfaces/IClientEntityList.h"

#include "Interfaces/IMoveHelper.h"
#include "../Lua/Lua.h"
#include "../Util/Util.h"
#include "Classes/CGlobalVars.h"
#include "Interfaces/ISurface.h"
#include "Interfaces/CPrediction.h"
#include "Classes/CClientState.h"
#include "../Lua/Lua/LuaShared.h"

#include "Interfaces/ConVar.h"
#include "Simulation.h"
#include "Interfaces/CInput.h"
#include "Interfaces/IMemAlloc.h"
#include "Classes/UtlVector.h"

inline INetChannel* chan;
#define offsetof(t, d) __builtin_offsetof(t, d)


class LuaLibraryFunc {
public:
    const char* m_pszName;
    char m_pad[4];
    CFunction m_pfnHandler;
};

class LuaLibrary {
public:
    virtual ~LuaLibrary() = default;
    virtual bool _UnkBool() = 0;
    virtual void _UnkVoid() = 0;

    bool m_bUnkBool;
    const char* m_pszTable;
    CUtlVector<LuaLibraryFunc*> m_vecLibFuncs;
};

struct LuaLibraryHolder_t {
    LuaLibraryHolder_t* m_pNext;
    size_t m_nSize;
    LuaLibrary* m_pLibrary;
};

class LuaClass {
public:
    virtual void SetMetaMethods() = 0;
    const char* m_pszName;
    const char* m_pszBaseClass;
    char m_pad[4];
    CUtlVector<LuaLibraryFunc*>* m_pvecLibFuncs;
    char m_pad2[28];
};

struct LuaClassHolder_t {
    CUtlVector<LuaClass*> m_vecClasses;
};


inline LuaLibraryHolder_t* g_pLuaLibraries;
inline LuaClassHolder_t* g_pLuaClasses;

// Interfaces

inline bool bProblem = false;

typedef void* (*CreateInterface_fn)(const char* szName, int* iReturnCode);
template<typename T> T GetInterface(const char* szModule, const char* szName) {
    HMODULE Handle = GetModuleHandle(szModule);

    if (!Handle)
        return nullptr;

    static CreateInterface_fn CreateInterface = (CreateInterface_fn)GetProcAddress(Handle, "CreateInterface");

    if (!CreateInterface)
        return nullptr;

    auto a = (T)CreateInterface(szName, 0);
    if (!(uintptr_t)a) {
        Log(LT_ERR, "failed to grab interface %s retard", szName);
        bProblem = true; 
    }

    return a;
}

inline CHLClient* g_pClient;
inline ClientModeShared* g_pClientMode;
inline IVEngineClient* g_pEngine;
inline IClientEntityList* g_pEntityList;
inline IMoveHelper* g_pMoveHelper;
inline CGlobalVars* g_pGlobalVars;
inline CClientState* g_pClientState;
inline ISurface* g_pSurface;
inline CPrediction* g_pPrediction;
inline IGameMovement* g_pMovement;
inline ILuaShared* g_pLuaShared;
inline ILuaInterface* g_pMenu;
inline CLuaInterface* g_rClient;
inline ILuaInterface* g_pServer;
inline CCVar* g_pCVars; 
inline CInput* g_pInput; 
inline IMemAlloc* g_pMemAlloc;
inline void* g_pLuaGameCallback; 

inline bool g_bVerbosing = false;
inline const char* g_strVerboseSrc = "@lua/asdasd.lua"; 

inline void g_fnGrabAllInterfaces() {
    g_pClient = GetInterface<CHLClient*>("client.dll", "VClient017");
    g_pEntityList = GetInterface<IClientEntityList*>("client.dll", "VClientEntityList003");
    g_pEngine = GetInterface<IVEngineClient*>("engine.dll", "VEngineClient015");
    g_pClientMode = *reinterpret_cast<ClientModeShared**>(Memory::GetAbsAddress(VMT::GetVTable<std::uintptr_t>(g_pClient, 10)));
    g_pMoveHelper = reinterpret_cast<IMoveHelper*>(Memory::GetAbsAddress(Memory::FindSignature("client.dll", "48 89 78 68 89 78 70 48 8B 43 10 48 89 78 74 89 78 7C 48 8B 0D") + 21));
    g_pLuaShared = GetInterface<ILuaShared*>("lua_shared.dll", "LUASHARED003");

    g_pGlobalVars = *reinterpret_cast<CGlobalVars**>(Memory::GetAbsAddress(VMT::GetVTable<std::uintptr_t>(g_pClient, 0) + 0x94));
    g_pPrediction = GetInterface<CPrediction*>("client.dll", "VClientPrediction001");
    g_pMovement = GetInterface<IGameMovement*>("client.dll", "GameMovement001");

    g_pSurface = GetInterface<ISurface*>("vguimatsurface.dll", "VGUI_Surface030");

    g_pCVars = GetInterface<CCVar*>("vstdlib.dll", "VEngineCvar007");
    g_pLuaGameCallback = (void*)Memory::FindSignature("client.dll", "40 55 53 56 57 41 55 41 56 48 8D AC 24");
    g_pInput = *reinterpret_cast<CInput**>(Memory::GetAbsAddress(VMT::GetVTable<uintptr_t>(g_pClient, 21) + 0x3F));

    void* pChokedCmds = Memory::GetAbsAddress(Memory::FindSignature("engine.dll", "40 55 53 48 8D AC 24 38 F0 FF FF B8 C8 10 00 00 E8 ?? ?? ?? ?? 48 2B E0 0F 29 B4 24 B0 10 00 00") + 0x10E, 2);
    if (!pChokedCmds) {
        Log(LT_ERR, "pChokedCmds is FUCKING NULLPTR");
        bProblem = true;
    }

    g_pClientState = reinterpret_cast<CClientState*>(reinterpret_cast<std::uintptr_t>(pChokedCmds) - offsetof(CClientState, chokedcommands) - 1);
    if (!g_pClientState) {
        Log(LT_ERR, "g_pClientState is FUCKING NULLPTR");
        bProblem = true;
    }

    g_pMemAlloc = *reinterpret_cast<IMemAlloc**>(GetProcAddress(GetModuleHandleA("tier0.dll"), "g_pMemAlloc"));
    if (!g_pMemAlloc) {
        Log(LT_ERR, "g_pMemAlloc is FUCKING NULLPTR");
        bProblem = true;
    }


    // lua

    g_rClient = g_pLuaShared->GetLuaInterface(CLIENT);

    uintptr_t LuaLibraries = Memory::FindSignature("client.dll", "48 89 1D ? ? ? ? 40 84 ED");

    if (LuaLibraries) {
        g_pLuaLibraries = *reinterpret_cast<LuaLibraryHolder_t**>(Memory::RelativeToReal(LuaLibraries, 3, 7)); 
    } else { Log(LT_ERR, "LuaLibraries is FUCKING NULLPTR"); bProblem = true; }

    uintptr_t LuaClasses = Memory::FindSignature("client.dll", "48 8B 05 ? ? ? ? 48 8D 7F 08");

    if (LuaClasses) {
        g_pLuaClasses = *reinterpret_cast<LuaClassHolder_t**>(Memory::RelativeToReal(LuaClasses, 3, 7));
    } else { Log(LT_ERR, "LuaClasses is FUCKING NULLPTR"); bProblem = true; }

    if (!bProblem) {
        Log(LT_SCS, "interfaces have been grabbed and no problems occured.. ur good to play now");
    } else {
        Log(LT_ERR, "WOOPSIES! looks like kenny made a little fucky wucky! his module is outdated! please spam dm him for a new one!!!");
    }
   
    printf("\n");
}

inline bool bHasLuaFinished; // has Lua finished doing it's thing?

// Cache


inline bool g_bSendPacket = true;
inline float g_flAccumulateTime = 0.f;
inline float g_floAccumulateTime = 0.f;