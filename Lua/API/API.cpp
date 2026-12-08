#include "API.h"

#include "API/INetChannel.h"
#include "API/CBS.h"
#include "API/CUserCmd.h"
#include "API/FileSystem.h"
#include "../Lua/AutoStack.h"
#include "API/ConVar.h"
#include "../../SE/Entity/CBaseEntity.h"
#include "../../SE/Simulation.h"
#include "../Lua/CFunction.h"
#include "API/CFunction.h"
#include <filesystem>
#include "../../Util/FileSystem.h"

#undef PlaySound

// stub
LUA_FUNCTION(Lawg) {
	L->CheckString(1); 
	const char* strOut = L->GetString(1); 
	
	x88Log(strOut);
	return 0; 
}


LUA_FUNCTION(GetSimulationTime) {
	L->CheckNumber(1);

	CBasePlayer* pPlayer = reinterpret_cast<CBasePlayer*>(g_pEntityList->GetClientEntity(L->GetNumber(1)));
	if (!pPlayer)
		return 0;

	L->PushNumber(pPlayer->GetSimulationTime());

	return 1;
}

LUA_FUNCTION(GetRegistry) {
	L->PushSpecial(SPECIAL_REG);
	return 1;
}

LUA_FUNCTION(SetVerbose) {
	L->CheckType(1, LUATYPE_Bool);
	g_bVerbosing = L->GetBool(1); 
	Log(LT_SCS, "g_bVerbosing %d", g_bVerbosing);
	return 0;
}

LUA_FUNCTION(GetVerbose) {
	L->PushBool(g_bVerbosing); 
	return 1;
}

LUA_FUNCTION(SetVerboseSource) {
	L->CheckString(1);
	const char* str = L->GetString(1);
	Log(LT_SCS, "str %s", str);
	g_strVerboseSrc = str; 
	Log(LT_SCS, "str %s", g_strVerboseSrc	);
	return 1;
}

LUA_FUNCTION(GetVerboseSource) {
	L->PushString(g_strVerboseSrc);
	return 1;
}

LUA_FUNCTION(SetSendPacket) { 
	L->CheckType(1, LUATYPE_Bool); 
	g_bSendPacket = L->GetBool(1); 
	return 0;
}

LUA_FUNCTION(GetSendPacket) {
	L->PushBool(g_bSendPacket);
	return 1;
}

LUA_FUNCTION(GetConVar) {
	L->CheckString(1); 
	ConVar* pCVar = g_pCVars->FindVar(L->GetString(1));
	if (pCVar) {
		L->PushUserType(pCVar, LUATYPE_ConVar);
	} else {
		L->PushNil();
	}

	return 1;
}

LUA_FUNCTION(SetViewAngles) {
	Angle* angView = L->CheckUserType<Angle>(1, LUATYPE_Angle);
	g_pEngine->SetViewAngles(*angView);
	return 0;
}

// Simulation 
LUA_FUNCTION(StartSimulation) {
	L->CheckNumber(1);

	CBasePlayer* ply = reinterpret_cast<CBasePlayer*>(g_pEntityList->GetClientEntity(L->GetNumber(1)));
	g_pSimulate.Start(ply);

	return 0;
}

LUA_FUNCTION(SimulateTick) {
	g_pSimulate.SimulateTick();

	return 0;
}

LUA_FUNCTION(GetSimulationData) {
	L->CreateTable();

	const auto& moveData = g_pSimulate.GetMoveData();

	L->PushAngle(moveData.m_vecViewAngles);
	L->SetField(-2, "m_vecViewAngles");

	L->PushVector(moveData.m_vecVelocity);
	L->SetField(-2, "m_vecVelocity");

	L->PushAngle(moveData.m_vecAngles);
	L->SetField(-2, "m_vecAngles");

	L->PushVector(moveData.m_vecAbsOrigin);
	L->SetField(-2, "m_vecAbsOrigin");

	return 1;
}

LUA_FUNCTION(FinishSimulation) {
	g_pSimulate.Finish();

	return 0;
}

LUA_FUNCTION(EditSimulationData) {
	L->CheckType(1, LUATYPE_Table);

	auto fieldExists = [&](const char* name) -> bool {
		L->GetField(1, name);
		bool isNil = L->IsType(-1, LUATYPE_Nil);
		L->Pop();
		return !isNil;
		};

	auto& moveData = g_pSimulate.GetMoveData();
	if (fieldExists("m_nButtons")) {
		L->GetField(1, "m_nButtons");
		moveData.m_nButtons = L->GetNumber();
	}

	if (fieldExists("m_nOldButtons")) {
		L->GetField(1, "m_nOldButtons");
		moveData.m_nOldButtons = L->GetNumber();
	}

	if (fieldExists("m_flForwardMove")) {
		L->GetField(1, "m_flForwardMove");
		moveData.m_flForwardMove = L->GetNumber();
	}

	if (fieldExists("m_flSideMove")) {
		L->GetField(1, "m_flSideMove");
		moveData.m_flSideMove = L->GetNumber();
	}

	if (fieldExists("m_vecViewAngles")) {
		L->GetField(1, "m_vecViewAngles");
		moveData.m_vecViewAngles = *L->GetUserType<Angle>(-1, LUATYPE_Angle);
	}

	return 0;
}

LUA_FUNCTION(GetOriginal) {
	L->CheckString(1);
	L->CheckString(2);
	
	CFunction pFunc = LuaHook::FindCFunction(L->GetString(1), L->GetString(2));

	if (pFunc) {
		L->PushCFunction(pFunc);
	} else {
		L->PushNil();
	}

	return 1;
}

extern "C" {
	int lua_iscfunction(LuaState* a, int b);
}

LUA_FUNCTION(HookCFunction) {
	L->CheckType(1, LUATYPE_Function);
	L->CheckType(2, LUATYPE_Function);

	if (lua_iscfunction(L->state, 1) != 1) {	
		L->ArgError(1, "input function is not a CFunction!");
	}

	// Get the C function pointer
	CFunction pTarget = L->GetCFunction(1);
	if (!pTarget) {
		L->ArgError(1, "failed to get CFunction pointer!");
	}

	// Get the callback function (second argument)
	// Create a reference to it
	L->Push(2); // Push callback to top
	int iCallbackRef = L->ReferenceCreate();

	// Hook the function
	CFunction pOriginal = g_CFunctionHooks.Hook(g_rClient, pTarget, iCallbackRef);
	
	if (!pOriginal) {
		// Hook failed, free the reference
		L->ReferenceFree(iCallbackRef);
		L->ArgError(1, "failed to hook CFunction!");
	}

	// Push the original function with its upvalues intact
	int nup = 0;
	ILuaInterface* IL = (ILuaInterface*)L;
	while (IL->GetUpvalue(1, nup + 1) != nullptr) {
		nup++;
	}
	L->PushCClosure(pOriginal, nup);

	return 1;
}

LUA_FUNCTION(SuppressOriginalCall) {
	// Set the thread-local flag to suppress the original call
	g_bSuppressOriginalCall = true;
	return 0;
}

LUA_FUNCTION(UnhookCFunction) {
	L->CheckType(1, LUATYPE_Function);

	if (lua_iscfunction(L->state, 1) != 1) {
		L->ArgError(1, "input function is not a CFunction!");
	}

	CFunction pTarget = L->GetCFunction(1);
	if (!pTarget) {
		L->ArgError(1, "failed to get CFunction pointer!");
	}

	bool bSuccess = g_CFunctionHooks.Unhook(pTarget);
	
	if (!bSuccess) {
		L->ArgError(1, "function is not hooked!");
	}

	return 0;
}

LUA_FUNCTION(PlaySound) {
	L->CheckString(1);

	return 0;
}

LUA_FUNCTION(SetTickBase) {
	int iNew = L->CheckNumber(1);
	((CBasePlayer*)g_pEntityList->GetClientEntity(g_pEngine->GetLocalPlayer()))->GetTickBase() = iNew;
	return 1;
}

LUA_FUNCTION(GetTickBase) {
	L->PushNumber(((CBasePlayer*)g_pEntityList->GetClientEntity(g_pEngine->GetLocalPlayer()))->GetTickBase());
	return 1;
}


LUA_FUNCTION(ComputeHitboxSurroundingBox) {
	L->CheckNumber(1);
	Vector vMins = Vector(0, 0, 0);
	Vector vMaxs = Vector(0, 0, 0);

	CBasePlayer* pPlayer = reinterpret_cast<CBasePlayer*>(g_pEntityList->GetClientEntity(L->GetNumber(1)));
	if (!pPlayer) {
		L->PushNil();
		return 1;
	}

	if (!pPlayer->ComputeHitboxSurroundingBox(&vMins, &vMaxs)) {
		L->PushNil();
		return 1;
	}

	L->PushVector(vMins);
	L->PushVector(vMaxs);
	return 2;
}

void Lua::Push(CLuaInterface* L) {
	AutoStack AStack(L);
	L->PushSpecial(SPECIAL_GLOB);

	L->CreateTable(); {
		L->PushCFunction("GetOriginal", GetOriginal);
		L->PushCFunction("EditSimulationData", EditSimulationData);
		L->PushCFunction("FinishSimulation", FinishSimulation);
		L->PushCFunction("GetSimulationData", GetSimulationData);
		L->PushCFunction("SimulateTick", SimulateTick);
		L->PushCFunction("StartSimulation", StartSimulation);

		L->PushCFunction("GetTickBase", GetTickBase);
		L->PushCFunction("SetTickBase", SetTickBase);
		
		L->PushCFunction("ComputeHitboxSurroundingBox", ComputeHitboxSurroundingBox);
		L->PushCFunction("GetConVar", GetConVar);
		L->PushCFunction("SetSendPacket", SetSendPacket);
		L->PushCFunction("GetSendPacket", GetSendPacket);
		L->PushCFunction("SetViewAngles", SetViewAngles);

		L->PushCFunction("SetVerbose", SetVerbose);
		L->PushCFunction("GetVerbose", GetVerbose);

		L->PushCFunction("SetVerboseSource", SetVerboseSource);
		L->PushCFunction("GetVerboseSource", GetVerboseSource);

		L->PushCFunction("Write", FS_Write);
		L->PushCFunction("Read", FS_Read);
		L->PushCFunction("CreateDirectory", FS_CreateDirectory);
		L->PushCFunction("Find", FS_Find);
		L->PushCFunction("Exists", FS_Exists);
		L->PushCFunction("Delete", FS_Delete);
		L->PushCFunction("IsDir", FS_IsDir);

		L->PushCFunction("Predict", PREDICTION_Predict);
		L->PushCFunction("Stop", PREDICTION_Stop);
		L->PushCFunction("Log", Lawg);
		L->PushCFunction("GetSimulationTime", GetSimulationTime);
		L->PushCFunction("getregistry", GetRegistry);

		L->PushCFunction("Add", CBS_Add);
		L->PushCFunction("Remove", CBS_Remove);

		L->PushCFunction("GetOutSequence", GetOutSequence);
		L->PushCFunction("SetOutSequence", SetOutSequence);
		L->PushCFunction("InSequence", NCH_InSequence);
		L->PushCFunction("PacketDrop", NCH_PacketDrop);
		L->PushCFunction("ChokedPackets", NCH_ChokedPackets);
		L->PushCFunction("GetLatency", NCH_GetLatency);

		L->PushCFunction("SetCommandNumber", CMD_SetCommandNumber);
		L->PushCFunction("SetTickCount", CMD_SetTickCount);
		L->PushCFunction("SetInWorldClicker", CMD_SetInWorldClicker);
		L->PushCFunction("GetInWorldClicker", CMD_GetInWorldClicker);
		L->PushCFunction("SetWorldClickerAngles", CMD_SetWorldClickerAngles);
		L->PushCFunction("GetWorldClickerAngles", CMD_GetWorldClickerAngles);
		L->PushCFunction("SetIsTyping", CMD_SetIsTyping);
		L->PushCFunction("GetIsTyping", CMD_GetIsTyping);
		L->PushCFunction("GetRandomSeed", CMD_GetRandomSeed);
		L->PushCFunction("SetRandomSeed", CMD_SetRandomSeed);
		L->PushCFunction("GetServerTime", CMD_GetServerTime);

		L->PushCFunction("SendValue", CV_SendValue);
		L->PushCFunction("RemoveFlag", CV_RemoveFlag);

		L->PushCFunction("PlaySound", PlaySound);

			L->PushCFunction("HookCFunction", HookCFunction);
			L->PushCFunction("SuppressOriginalCall", SuppressOriginalCall);
			L->PushCFunction("UnhookCFunction", UnhookCFunction);
	}

	L->SetField(-2, "hood");

	// Also create API table with Detours subtable for compatibility
	L->CreateTable(); {
		L->CreateTable(); {
			L->PushCFunction("HookCFunction", HookCFunction);
			L->PushCFunction("SuppressOriginalCall", SuppressOriginalCall);
			L->PushCFunction("UnhookCFunction", UnhookCFunction);
		}
		L->SetField(-2, "Detours");
	}
	L->SetField(-2, "API");
}

void Lua::Destroy(CLuaInterface* L) {

}