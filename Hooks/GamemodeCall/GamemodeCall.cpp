#include "GamemodeCall.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"
#include "../../Lua/Lua/LuaBase.h"
#include <cstring>

// Function signatures
using CLuaGamemode_CallFn = __int64(__fastcall*)(void* _this, unsigned int a2);
using CLuaGamemode_CallWithArgsFn = __int64(__fastcall*)(void* _this, unsigned int a2);
using CLuaGamemode_CallFinishFn = __int64(__fastcall*)(void* _this, int NumArguments);
using CLuaGamemode_CallReturnsFn = __int64(__fastcall*)(void* _this, int NumReturns);
using CLuaGamemode_CallWithArgs_StringFn = __int64(__fastcall*)(void* _this, const char* a2);
using CLuaGamemode_Call__StringFn = __int64(__fastcall*)(void* _this, const char* a2);

// Original functions
CLuaGamemode_CallFn oCLuaGamemode_Call = nullptr;
CLuaGamemode_CallWithArgsFn oCLuaGamemode_CallWithArgs = nullptr;
CLuaGamemode_CallFinishFn oCLuaGamemode_CallFinish = nullptr;
CLuaGamemode_CallReturnsFn oCLuaGamemode_CallReturns = nullptr;
CLuaGamemode_CallWithArgs_StringFn oCLuaGamemode_CallWithArgs_String = nullptr;
CLuaGamemode_Call__StringFn oCLuaGamemode_Call__String = nullptr;

// Global state to track current hook being called
struct GamemodeCallState {
	const char* m_szHookName = nullptr;
	int m_iNumArguments = 0;
	bool m_bActive = false;
};

inline GamemodeCallState g_GamemodeCallState;

// Static buffer to store hook names
static char s_szHookNameBuffer[256];

// Helper to get hook name from stack (index 2)
const char* GetHookNameFromStack() {
	if (!g_rClient) return nullptr;
	
	// Hook name is at stack index 2 (1-indexed) or 1 (0-indexed)
	// Stack layout: [1: function] [2: hook name] [3: self table] [4+: arguments]
	g_rClient->Push(2); // Get value at index 2
	
	const char* szName = nullptr;
	if (g_rClient->IsType(-1, LUATYPE_String)) {
		szName = g_rClient->GetString(-1);
		// Store in static buffer since the string pointer might become invalid
		strncpy_s(s_szHookNameBuffer, sizeof(s_szHookNameBuffer), szName, _TRUNCATE);
		szName = s_szHookNameBuffer;
	}
	
	g_rClient->Pop(1); // Pop the string
	return szName;
}

// Hook implementations - we don't need to capture hook name here, it will be in CallFinish
__int64 __fastcall hkCLuaGamemode_Call(void* _this, unsigned int a2) {
	g_GamemodeCallState.m_bActive = true;
	g_GamemodeCallState.m_iNumArguments = 0;
	return oCLuaGamemode_Call(_this, a2);
}

__int64 __fastcall hkCLuaGamemode_CallWithArgs(void* _this, unsigned int a2) {
	g_GamemodeCallState.m_bActive = true;
	g_GamemodeCallState.m_iNumArguments = 0;
	return oCLuaGamemode_CallWithArgs(_this, a2);
}

__int64 __fastcall hkCLuaGamemode_Call__String(void* _this, const char* a2) {
	g_GamemodeCallState.m_bActive = true;
	g_GamemodeCallState.m_iNumArguments = 0;
	return oCLuaGamemode_Call__String(_this, a2);
}

__int64 __fastcall hkCLuaGamemode_CallWithArgs_String(void* _this, const char* a2) {
	g_GamemodeCallState.m_bActive = true;
	g_GamemodeCallState.m_iNumArguments = 0;
	return oCLuaGamemode_CallWithArgs_String(_this, a2);
}

__int64 __fastcall hkCLuaGamemode_CallFinish(void* _this, int NumArguments) {
	if (g_GamemodeCallState.m_bActive && g_rClient) {
		g_GamemodeCallState.m_iNumArguments = NumArguments;
		AutoStack StackGuard(g_rClient);
		
		// Get hook name from stack index 2
		// Stack layout: [1: function] [2: hook name] [3: self table] [4+: arguments]
		const char* szHookName = GetHookNameFromStack();
		
		if (szHookName) {
			g_GamemodeCallState.m_szHookName = szHookName;
			
			// Capture arguments from the stack
			// Arguments start from index 4 onwards (after function, hook name, self table)
			int iTop = g_rClient->Top();
			int iStartIndex = 4; // Start after function, hook name, and self table
			
			// Call our callback with hook name and arguments
			Callbacks.Call("OnGamemodeCall", [&](CLuaInterface* L) {
				// Push hook name as first argument
				L->PushString(szHookName);
				
				// Push all arguments from the stack (starting from index 4)
				int iArgs = 1; // Start with 1 (hook name)
				for (int i = iStartIndex; i <= iTop; i++) {
					L->Push(i);
					iArgs++;
				}
				
				return iArgs;
			}, EMPTY_CALLBACK_RETURN);
		}
	}
	
	return oCLuaGamemode_CallFinish(_this, NumArguments);
}

__int64 __fastcall hkCLuaGamemode_CallReturns(void* _this, int NumReturns) {
	if (g_GamemodeCallState.m_bActive && g_rClient && g_GamemodeCallState.m_szHookName) {
		// Reset state after the hook call is complete
		g_GamemodeCallState.m_bActive = false;
		g_GamemodeCallState.m_szHookName = nullptr;
		g_GamemodeCallState.m_iNumArguments = 0;
	}
	
	return oCLuaGamemode_CallReturns(_this, NumReturns);
}

void GamemodeCall::Create() {
	// Hook CLuaGamemode::Call
	void* pCall = (void*)Memory::FindSignature("client.dll", "40 53 48 83 EC ? 48 89 6C 24 ? 48 8B D9 48 8B 0D ? ? ? ? 8B EA 48 89 74 24 ? 8B B1 ? ? ? ? 85 F6 74 ? C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 45 33 C0 C6 44 24 ? ? 48 8D 15 ? ? ? ? FF 15 ? ? ? ? FF 15 ? ? ? ? 84 C0 75 ? 48 8B 0D ? ? ? ? 8B D5 48 8B 01 FF 90 ? ? ? ? 48 8B D0 48 8D 0D ? ? ? ? FF 15 ? ? ? ? 48 8B 03 48 8B CB 48 89 7C 24 ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 48 8B 0D ? ? ? ? 8B D5 48 8B 01 FF 90 ? ? ? ? 48 8B 03 48 8B CB FF 90 ? ? ? ? 48 8B 0D");
	if (pCall) {
		MH_CreateHook(pCall, &hkCLuaGamemode_Call, reinterpret_cast<void**>(&oCLuaGamemode_Call));
		Log(LT_SCS, "Hooked CLuaGamemode::Call");
	} else {
		Log(LT_ERR, "Failed to find CLuaGamemode::Call signature");
	}
	
	// Hook CLuaGamemode::CallWithArgs
	void* pCallWithArgs = (void*)Memory::FindSignature("client.dll", "40 53 48 83 EC ? 48 89 6C 24 ? 48 8B D9 48 8B 0D ? ? ? ? 8B EA 48 89 74 24 ? 8B B1 ? ? ? ? 85 F6 74 ? C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 45 33 C0 C6 44 24 ? ? 48 8D 15 ? ? ? ? FF 15 ? ? ? ? FF 15 ? ? ? ? 84 C0 75 ? 48 8B 0D ? ? ? ? 8B D5 48 8B 01 FF 90 ? ? ? ? 48 8B D0 48 8D 0D ? ? ? ? FF 15 ? ? ? ? 48 8B 03 48 8B CB 48 89 7C 24 ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 48 8B 0D ? ? ? ? 8B D5 48 8B 01 FF 90 ? ? ? ? 48 8B 03 48 8B CB FF 90 ? ? ? ? B3");
	if (pCallWithArgs) {
		MH_CreateHook(pCallWithArgs, &hkCLuaGamemode_CallWithArgs, reinterpret_cast<void**>(&oCLuaGamemode_CallWithArgs));
		Log(LT_SCS, "Hooked CLuaGamemode::CallWithArgs");
	} else {
		Log(LT_ERR, "Failed to find CLuaGamemode::CallWithArgs signature");
	}
	
	// Hook CLuaGamemode::CallFinish
	void* pCallFinish = (void*)Memory::FindSignature("client.dll", "40 53 48 83 EC ? 48 8B 0D ? ? ? ? 8D 5A");
	if (pCallFinish) {
		MH_CreateHook(pCallFinish, &hkCLuaGamemode_CallFinish, reinterpret_cast<void**>(&oCLuaGamemode_CallFinish));
		Log(LT_SCS, "Hooked CLuaGamemode::CallFinish");
	} else {
		Log(LT_ERR, "Failed to find CLuaGamemode::CallFinish signature");
	}
	
	// Hook CLuaGamemode::CallReturns
	void* pCallReturns = (void*)Memory::FindSignature("client.dll", "48 8B 0D ? ? ? ? 83 C2");
	if (pCallReturns) {
		MH_CreateHook(pCallReturns, &hkCLuaGamemode_CallReturns, reinterpret_cast<void**>(&oCLuaGamemode_CallReturns));
		Log(LT_SCS, "Hooked CLuaGamemode::CallReturns");
	} else {
		Log(LT_ERR, "Failed to find CLuaGamemode::CallReturns signature");
	}
	
	// Hook CLuaGamemode::CallWithArgs_String
	void* pCallWithArgs_String = (void*)Memory::FindSignature("client.dll", "40 53 48 83 EC ? 48 89 6C 24 ? 48 8B D9 48 8B 0D ? ? ? ? 48 8B EA 48 89 74 24 ? 8B B1 ? ? ? ? 85 F6 74 ? C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 45 33 C0 C6 44 24 ? ? 48 8D 15 ? ? ? ? FF 15 ? ? ? ? FF 15 ? ? ? ? 84 C0 75 ? 48 8B D5 48 8D 0D ? ? ? ? FF 15 ? ? ? ? 48 8B 03 48 8B CB 48 89 7C 24 ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 48 8B 0D ? ? ? ? 45 33 C0 48 8B D5 48 8B 01 FF 90 ? ? ? ? 48 8B 03 48 8B CB FF 90 ? ? ? ? B3");
	if (pCallWithArgs_String) {
		MH_CreateHook(pCallWithArgs_String, &hkCLuaGamemode_CallWithArgs_String, reinterpret_cast<void**>(&oCLuaGamemode_CallWithArgs_String));
		Log(LT_SCS, "Hooked CLuaGamemode::CallWithArgs (string)");
	} else {
		Log(LT_ERR, "Failed to find CLuaGamemode::CallWithArgs (string) signature");
	}
	
	// Hook CLuaGamemode::Call__String
	void* pCall__String = (void*)Memory::FindSignature("client.dll", "40 53 48 83 EC ? 48 89 6C 24 ? 48 8B D9 48 8B 0D ? ? ? ? 48 8B EA 48 89 74 24 ? 8B B1 ? ? ? ? 85 F6 74 ? C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 45 33 C0 C6 44 24 ? ? 48 8D 15 ? ? ? ? FF 15 ? ? ? ? FF 15 ? ? ? ? 84 C0 75 ? 48 8B D5 48 8D 0D ? ? ? ? FF 15 ? ? ? ? 48 8B 03 48 8B CB 48 89 7C 24 ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 84 C0 74 ? 48 8B 43 ? 48 8D 4B ? FF 90 ? ? ? ? 48 8B 0D ? ? ? ? 45 33 C0 48 8B D5 48 8B 01 FF 90 ? ? ? ? 48 8B 03 48 8B CB FF 90 ? ? ? ? 48 8B 0D");
	if (pCall__String) {
		MH_CreateHook(pCall__String, &hkCLuaGamemode_Call__String, reinterpret_cast<void**>(&oCLuaGamemode_Call__String));
		Log(LT_SCS, "Hooked CLuaGamemode::Call (string)");
	} else {
		Log(LT_ERR, "Failed to find CLuaGamemode::Call (string) signature");
	}
}

void GamemodeCall::Destroy() {
	// Hooks will be automatically removed by MinHook
}

