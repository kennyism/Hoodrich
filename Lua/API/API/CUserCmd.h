#pragma once
#include "../API.h"
#include "../../../SE/SE.h"
#include "../../../SE/Classes/MD5.h"
#include "../../../SE/EnginePrediction.h"

#define CHECK_UCMD() \
	L->CheckType(1, LUATYPE_UserCmd); \ 
	CUserCmd* cmd = L->GetUserType<CUserCmd>(1, LUATYPE_UserCmd); \

LUA_FUNCTION(CMD_SetCommandNumber) {
	CHECK_UCMD()
	int iCommandNumber = L->CheckNumber(2);
	cmd->m_iCommandNumber = iCommandNumber; 
	return 0; 
}

LUA_FUNCTION(CMD_SetTickCount) {
	CHECK_UCMD()
	int iTickCount = L->CheckNumber(2);
	cmd->m_iTickCount = iTickCount; 
	return 0; 
}

LUA_FUNCTION(CMD_SetInWorldClicker) {
	CHECK_UCMD()
	L->CheckType(2, LUATYPE_Bool);

	bool bContext = L->GetBool(2);
	cmd->m_bContext = bContext;

	return 0; 
}

LUA_FUNCTION(CMD_GetInWorldClicker) {
	CHECK_UCMD()
	L->PushBool(cmd->m_bContext);
	return 1;
}

LUA_FUNCTION(CMD_SetWorldClickerAngles) {
	CHECK_UCMD()
	L->CheckType(2, LUATYPE_Vector);

	Vector vecContext = L->GetVector(2);
	cmd->m_vecContext = vecContext;

	return 0;
}
LUA_FUNCTION(CMD_GetWorldClickerAngles) {
	CHECK_UCMD()
	L->PushVector(cmd->m_vecContext);
	return 1;
}

LUA_FUNCTION(CMD_SetIsTyping) {
	CHECK_UCMD()
	L->CheckType(2, LUATYPE_Bool);
	
	bool bIsTyping = L->GetBool(2);
	cmd->m_bIsTyping = bIsTyping;
	return 0;
}

LUA_FUNCTION(CMD_GetIsTyping) {
	CHECK_UCMD()
	L->PushBool(cmd->m_bIsTyping);
	return 1;
}

LUA_FUNCTION(CMD_GetRandomSeed) {
	CHECK_UCMD()
	unsigned int iSeed = MD5_PseudoRandom(cmd->m_iCommandNumber) & 0x7FFFFFFF;
	L->PushNumber(iSeed % 256);
	return 1; 
}

LUA_FUNCTION(CMD_SetRandomSeed) {
	CHECK_UCMD()

	CUserCmd* pCmd = (CUserCmd*)L->CheckUserType<CUserCmd>(1, LUATYPE_UserCmd);

	int iNewSeed = L->CheckNumber(2);
	int iCommandNumber = 0;

	for (int i = pCmd->m_iCommandNumber + 1; !iCommandNumber; i++) {
		int iSeed = MD5_PseudoRandom(i) & 255;

		if (iSeed == iNewSeed)
			iCommandNumber = i;
	}

	pCmd->m_iCommandNumber = iCommandNumber;
	L->PushNumber(iCommandNumber);

	return 0;
}

LUA_FUNCTION(CMD_GetServerTime) {
	CHECK_UCMD()
	float flTime = EnginePrediction.GetServerTime(cmd);

	if (flTime) {
		L->PushNumber(flTime);
	}

	return 1;
}

LUA_FUNCTION(PREDICTION_Predict) {
	CHECK_UCMD()
	EnginePrediction.Predict(cmd);
	return 0; 
}

LUA_FUNCTION(PREDICTION_Stop) {
	EnginePrediction.Stop(); 
	return 0; 
}

