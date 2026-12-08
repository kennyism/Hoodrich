#pragma once

#define GMOD_LUASHARED_INTERFACE "LUASHARED003"

#include <string>
#include <vector>

class LuaClientDatatableHook;
class IGet;
class CSteamAPIContext;

namespace Bootil {
	class Buffer;
	
	struct AutoBuffer {
		void* m_pData;
		unsigned int m_iSize;
		unsigned int m_iPos;
		unsigned int m_iWritten;
	};
}

class CLuaInterface;

enum {
	CLIENT = 0,
	SERVER,
	MENU
};


struct File {
	int m_iTime;
	std::string m_strName;
	std::string m_strSource;
	std::string m_strContents;
	Bootil::AutoBuffer m_Compressed;
	unsigned int m_iTimesLoadedServer;
	unsigned int m_iTimesLoadedClient;
};

class ILuaShared {
	public:
		virtual ~ILuaShared() = 0;
		virtual void Init(void* (*)(const char*, int*), bool, CSteamAPIContext*, IGet*) = 0;
		virtual void Shutdown() = 0;
		virtual void DumpStats() = 0;
		virtual CLuaInterface* CreateLuaInterface(unsigned char, bool) = 0;
		virtual void CloseLuaInterface(CLuaInterface*) = 0;
		virtual CLuaInterface* GetLuaInterface(unsigned char) = 0;
		virtual File* LoadFile(const std::string& path, const std::string& pathId, bool fromDatatable, bool fromFile) = 0;
		virtual File* GetCache(const std::string&);
		virtual void MountLua(const char*) = 0;
		virtual void MountLuaAdd(const char*, const char*) = 0;
		virtual void UnMountLua(const char*) = 0;
		virtual void SetFileContents(const char*, const char*) = 0;
		virtual void SetLuaFindHook(LuaClientDatatableHook*) = 0;
		virtual void FindScripts(const std::string&, const std::string&, std::vector<std::string>&) = 0;
		virtual const char* GetStackTraces() = 0;
		virtual void InvalidateCache(const std::string&) = 0;
		virtual void EmptyCache() = 0;
};