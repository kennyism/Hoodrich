#pragma once
#include "../API.h"
#include "../../Lua/CallbackSystem.h"

LUA_FUNCTION(CBS_Add) {
	const char* szHook = L->CheckString(1);
	const char* szID = L->CheckString(2);
	L->CheckType(3, LUATYPE_Function); 

	L->Push(3);
	int iRef = L->ReferenceCreate();
	Callbacks.Add(szHook, szID, iRef); 
	Log(LT_SCS, "A callback was registered under the name %s, with the identifier %s [iRef: %d]", szHook, szID, iRef);
	return 0; 
}

LUA_FUNCTION(CBS_Remove) {
	const char* szHook = L->CheckString(1);
	const char* szID = L->CheckString(2);
	Callbacks.Remove(szHook, szID); 
	Log(LT_SCS, "A callback was removed under the name %s, with the identifier %s", szHook, szID);
	return 0; 
}