#pragma once
#include <cstdint>

#define FCVAR_ARCHIVE 128
#define FCVAR_ARCHIVE_XBOX 16777216
#define FCVAR_CHEAT 16384
#define FCVAR_CLIENTCMD_CAN_EXECUTE 1073741824
#define FCVAR_CLIENTDLL 8
#define FCVAR_DEMO 65536
#define FCVAR_DONTRECORD 131072
#define FCVAR_GAMEDLL 4
#define FCVAR_LUA_CLIENT 262144
#define FCVAR_LUA_SERVER 524288
#define FCVAR_NEVER_AS_STRING 4096
#define FCVAR_NONE 0
#define FCVAR_NOTIFY 256
#define FCVAR_NOT_CONNECTED 4194304
#define FCVAR_PRINTABLEONLY 1024
#define FCVAR_PROTECTED 32
#define FCVAR_REPLICATED 8192
#define FCVAR_SERVER_CANNOT_QUERY 536870912
#define FCVAR_SERVER_CAN_EXECUTE 268435456
#define FCVAR_SPONLY 64
#define FCVAR_UNLOGGED 2048
#define FCVAR_UNREGISTERED 1
#define FCVAR_USERINFO 512

class ConVar {
	public:
		ConVar* pNextConvar;
		uint32_t 	bRegistered;
		char 		pad_0014[4];
		char* pszName;
		char* pszHelpString;
		uint32_t 	nflags;
		char 		pad_002C[4];
		void* s_pConCommandBases;
		ConVar* pParent;
		char* pszDefaultValue;
		char* pszValueStr;
		uint32_t 	strLength;
		float 		fVal;
		int32_t 	intValue;
		uint32_t 	bHasMin;
		float 		fMinVal;
		uint32_t 	bHasMax;
		float 		fMaxVal;
		char 		pad_006C[4];
		void* 		CALLBACKPTR;

		virtual void* Destr() = 0;
		virtual bool 		IsCommand(void)const = 0;
		virtual bool 		IsFlagSet(int)const = 0;
		virtual void 		AddFlags(int) = 0;
		virtual void 		RemoveFlags(int) = 0;
		virtual uint64_t 	GetFlags() = 0;
		virtual const char* GetName(void)const = 0;	
		virtual const char* GetHelpText(void)const = 0;
		virtual bool 		IsRegistered(void)const = 0;
		virtual void* GetDLLIdentifier(void)const = 0;
		virtual void 		CreateBase(char const*, char const*, int) = 0;
		virtual void 		Init(void) = 0;
		virtual void 		Shutdown(void) = 0;
		virtual void 		CopyString(void) = 0;
		virtual void 		InternalSetValue(char const*) = 0;
		virtual void 		InternalSetValue(float) = 0;
		virtual void 		InternalSetValue(int) = 0;
		virtual void 		SetValue(int) = 0;
		virtual void* ClampValue(float&) = 0;
		virtual void* ChangeStringValue(char const*, float) = 0;
		virtual void* Create(char const* name, char const* defaultValue, int flags, char const* helperString, bool hasMin, float fMin, bool hasMax, float fMax, void* fnCallback) = 0;
	};

	class CCVar {
		public:
			virtual void		Connect(void* (*)(char const*, int*)) = 0;
			virtual void 		Disconnect(void) = 0;
			virtual void* QueryInterface(char const*) = 0;
			virtual void* Init(void) = 0;
			virtual void 		Shutdown(void) = 0;

			virtual void* Nothing1(void) = 0;
			virtual void* Nothing2(void) = 0;
			virtual void* Nothing3(void) = 0;
			virtual void* Nothing4(void) = 0;

			virtual void* AllocateDLLIdentifier(void) = 0;
			virtual void 		RegisterConCommand(void*) = 0;
			virtual void 		UnregisterConCommand(void*) = 0;
			virtual void 		UnregisterConCommands(int) = 0;
			virtual const char* GetCommandLineValue(char const*) = 0;
			virtual void* FindCommandBase(char const*) = 0;
			virtual const void* FindCommandBase(char const*)const = 0;
			virtual ConVar* FindVar(char const* var_name) = 0;
			virtual ConVar* FindVar(char const* var_name)const = 0;
			virtual void* FindCommand(char const*) = 0;
			virtual void* FindCommand(char const*)const = 0;

			virtual void 		InstallGlobalChangeCallback(void (*)(ConVar*, char const*, float)) = 0;
			virtual void 		RemoveGlobalChangeCallback(void (*)(ConVar*, char const*, float)) = 0;
			virtual void 		CallGlobalChangeCallbacks(ConVar*, char const*, float) = 0;
			virtual void 		InstallConsoleDisplayFunc(void*) = 0;
			virtual void 		RemoveConsoleDisplayFunc(void*) = 0;
			virtual void 		ConsoleColorPrintf(void*, char const*, ...)const = 0;
			virtual void 		ConsolePrintf(char const*, ...)const = 0;
			virtual void 		ConsoleDPrintf(char const*, ...)const = 0;
			virtual void 		RevertFlaggedConVars(int) = 0;
			virtual void 		InstallCVarQuery(void*) = 0;
			virtual bool 		IsMaterialThreadSetAllowed(void)const = 0;
			virtual void 		QueueMaterialThreadSetValue(ConVar*, char const*) = 0;
			virtual void 		QueueMaterialThreadSetValue(ConVar*, int) = 0;
			virtual void 		QueueMaterialThreadSetValue(ConVar*, float) = 0;
			virtual bool 		HasQueuedMaterialThreadConVarSets(void)const = 0;
			virtual void 		ProcessQueuedMaterialThreadConVarSets(void) = 0;
			virtual void 		FactoryInternalIterator(void) = 0;
};