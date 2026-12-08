#pragma once
#include "../API.h"
#include "../../../SE/SE.h"
#include "../../../SE/Interfaces/ConVar.h"
#include "../../../SE/Interfaces/INetChannel.h"

LUA_FUNCTION(CV_SendValue) {
	ConVar* CV = L->CheckUserType<ConVar>(1, LUATYPE_ConVar);
	
	bool bNumber = L->IsType(2, LUATYPE_Number); 
	bool bString = L->IsType(2, LUATYPE_String); 

	if (!bNumber && !bString) {
		L->PushBool(false);
		return 0;
	} 
	
	if (bNumber) {
		CV->SetValue(L->GetNumber(2));
		L->PushBool(true);
		return 1; 
	} else if (bString) {
		INetChannel* chan = g_pEngine->GetNetChannel();

		uint8_t msgBuf[1024];
		NetMessageWriteable msg(NetMessage::net_SetConVar, msgBuf, sizeof(msgBuf));
		msg.w.WriteUInt(static_cast<uint32_t>(NetMessage::net_SetConVar), NET_MESSAGE_BITS);
		msg.w.WriteByte(1);
		msg.w.WriteString(CV->GetName());

		msg.w.WriteString(L->GetString(2));
		chan->SendNetMsg(msg, true);

		L->PushBool(true); 
		return 1; 
	}
}

LUA_FUNCTION(CV_RemoveFlag) {
	ConVar* CV = L->CheckUserType<ConVar>(1, LUATYPE_ConVar);
	int iFlag = L->CheckNumber(2); 
	CV->RemoveFlags(iFlag);
	return 0; 
}