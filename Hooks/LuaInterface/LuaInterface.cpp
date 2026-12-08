#pragma once
#include "LuaInterface.h"
#include "../../SE/SE.h"

#include <vector>

using CreateLuaInterfaceFn = CLuaInterface * (__fastcall*)(ILuaShared*, int, bool);
CreateLuaInterfaceFn oCreateLuaInterface = nullptr;

CLuaInterface* __fastcall CreateLuaInterface(ILuaShared* pThis, int iState, bool bNew) {
	CLuaInterface* pIFace = oCreateLuaInterface(pThis, iState, bNew);

	if (iState == CLIENT) {
		g_rClient = g_pLuaShared->GetLuaInterface(CLIENT);

		Log(LT_SCS, "Client Lua Realm opened!");
	}

	return pIFace;
}


using CloseLuaInterfaceFn = int(__fastcall*)(ILuaShared*, CLuaInterface*);
CloseLuaInterfaceFn oCloseLuaInterface = nullptr;

extern std::vector<std::string> g_CachedSources;
extern void UnhookAll();
int __fastcall CloseLuaInterface(ILuaShared* pThis, CLuaInterface* pState) {
	if (pState == g_rClient) {
		UnhookAll();

		g_rClient = nullptr;
		g_CachedSources.clear();
		Log(LT_SCS, "cleared lua sources");
		Log(LT_SCS, "Client Lua Realm closed!");
	}

	return oCloseLuaInterface(pThis, pState);
}

void LuaInterface::Create() {
	MH_CreateHook(VMT::GetVTable(g_pLuaShared)[4], &CreateLuaInterface, reinterpret_cast<void**>(&oCreateLuaInterface));
	Log(LT_SCS, "Hooked ILuaShared::CreateLuaInterface");
	MH_CreateHook(VMT::GetVTable(g_pLuaShared)[5], &CloseLuaInterface, reinterpret_cast<void**>(&oCloseLuaInterface));
	Log(LT_SCS, "Hooked ILuaShared::CloseLuaInterface");
}

void LuaInterface::Destroy() {}