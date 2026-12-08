#pragma once

#include "DTRecv.h"

class IClientNetworkable;

typedef IClientNetworkable* (*CreateClientClassFn)(int iEnt, int iSerial);
typedef IClientNetworkable* (*CreateEventFn)();

class ClientClass {
	public:
		CreateClientClassFn		m_pCreateFn;
		CreateEventFn			m_pCreateEventFn;
		const char* m_pNetworkName;
		RecvTable* m_pRecvTable;
		ClientClass* m_pNext;
		int						m_ClassID;
};
