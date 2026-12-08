#pragma once
#include "../API.h"
#include "../../../SE/SE.h"
#include "../../../SE/Interfaces/INetChannel.h"


#define NCH_GETSET(FUNC, type, field) \
    LUA_FUNCTION(NCH_##FUNC) { \
        if (L->Top() > 1) { \
            field = L->Check##type(2); \
            return 0; \
        } else { \
            L->Push##type(field); \
            return 1; \
        } \
    }

LUA_FUNCTION(GetOutSequence) {
    L->PushNumber(g_pEngine->GetNetChannel()->m_nOutSequenceNr);
    return 1; 
}

LUA_FUNCTION(SetOutSequence) {
    L->CheckNumber(1);
    g_pEngine->GetNetChannel()->m_nOutSequenceNr = L->GetNumber(1);
    return 0; 
}

NCH_GETSET(InSequence, Number, g_pEngine->GetNetChannel()->m_nInSequenceNr)
NCH_GETSET(ChokedPackets, Number, g_pEngine->GetNetChannel()->m_nChokedPackets)
NCH_GETSET(PacketDrop, Number, g_pEngine->GetNetChannel()->m_PacketDrop)

LUA_FUNCTION(NCH_GetLatency) {
	int iFlow = L->CheckNumber(1);

	L->PushNumber(g_pEngine->GetNetChannel()->GetLatency(iFlow));
	return 1;
}