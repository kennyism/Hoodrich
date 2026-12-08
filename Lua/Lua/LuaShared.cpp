#include <functional>
#include <cstdarg>
#include <cstdlib>

#include "LJ/lua.hpp"
#include "../Lua.h"

#include <Windows.h>

template<typename FunctionType>
static FunctionType GetSymbol(const char* name) {
	HMODULE binary = nullptr;

	if (!GetModuleHandleEx(0, "bin/win64/lua_shared.dll", &binary))
		return nullptr;

	FunctionType symbol_pointer = reinterpret_cast<FunctionType>(GetProcAddress(binary, name));
	FreeLibrary(binary);
	return symbol_pointer;
}

#define CreateLoader( Return, Name, Arguments, Parameters )		\
	Return Name Arguments										\
	{															\
		typedef Return ( *Name##_type ) Arguments;				\
		static auto original = GetSymbol<Name##_type>( #Name );	\
		if( original != nullptr )								\
		{														\
			return original Parameters;							\
		}														\
																\
		std::abort( );											\
	}


extern "C" {
	CreateLoader(void, lua_getfenv, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_setfenv, (LuaState* a, int b), (a, b));
	CreateLoader(const char*, lua_pushvfstring, (LuaState* a, const char* b, va_list c), (a, b, c));
	CreateLoader(int, lua_error, (LuaState* a), (a));
	CreateLoader(LuaState*, lua_newstate, (lua_Alloc a, void* b), (a, b));
	CreateLoader(void, lua_close, (LuaState* a), (a));
	CreateLoader(LuaState*, lua_newthread, (LuaState* a), (a));
	CreateLoader(lua_CFunction, lua_atpanic, (LuaState* a, lua_CFunction b), (a, b));
	CreateLoader(int, lua_gettop, (LuaState* a), (a));
	CreateLoader(void, lua_settop, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_pushvalue, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_remove, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_insert, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_replace, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_checkstack, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_xmove, (LuaState* a, LuaState* b, int c), (a, b, c));
	CreateLoader(int, lua_isnumber, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_isstring, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_iscfunction, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_isuserdata, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_type, (LuaState* a, int b), (a, b));
	CreateLoader(const char*, lua_typename, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_equal, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(int, lua_rawequal, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(int, lua_lessthan, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(lua_Number, lua_tonumber, (LuaState* a, int b), (a, b));
	CreateLoader(lua_Integer, lua_tointeger, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_toboolean, (LuaState* a, int b), (a, b));
	CreateLoader(const char*, lua_tolstring, (LuaState* a, int b, size_t* c), (a, b, c));
	CreateLoader(size_t, lua_objlen, (LuaState* a, int b), (a, b));
	CreateLoader(lua_CFunction, lua_tocfunction, (LuaState* a, int b), (a, b));
	CreateLoader(void*, lua_touserdata, (LuaState* a, int b), (a, b));
	CreateLoader(LuaState*, lua_tothread, (LuaState* a, int b), (a, b));
	CreateLoader(const void*, lua_topointer, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_pushnil, (LuaState* a), (a));
	CreateLoader(void, lua_pushnumber, (LuaState* a, lua_Number b), (a, b));
	CreateLoader(void, lua_pushinteger, (LuaState* a, lua_Integer b), (a, b));
	CreateLoader(void, lua_pushlstring, (LuaState* a, const char* b, size_t c), (a, b, c));
	CreateLoader(void, lua_pushstring, (LuaState* a, const char* b), (a, b));
	CreateLoader(void, lua_pushcclosure, (LuaState* a, lua_CFunction b, int c), (a, b, c));
	CreateLoader(void, lua_pushboolean, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_pushlightuserdata, (LuaState* a, void* b), (a, b));
	CreateLoader(int, lua_pushthread, (LuaState* a), (a));
	CreateLoader(void, lua_gettable, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_getfield, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(void, lua_rawget, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_rawgeti, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(void, lua_createtable, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(void*, lua_newuserdata, (LuaState* a, size_t b), (a, b));
	CreateLoader(int, lua_getmetatable, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_settable, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_setfield, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(void, lua_rawset, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_rawseti, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(int, lua_setmetatable, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_call, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(int, lua_pcall, (LuaState* a, int b, int c, int d), (a, b, c, d));
	CreateLoader(int, lua_cpcall, (LuaState* a, lua_CFunction b, void* c), (a, b, c));
	CreateLoader(int, lua_load, (LuaState* a, lua_Reader b, void* c, const char* d), (a, b, c, d));
	CreateLoader(int, lua_dump, (LuaState* a, lua_Writer b, void* c), (a, b, c));
	CreateLoader(int, lua_resume_real, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_yield, (LuaState* a, int b), (a, b));
	CreateLoader(int, lua_status, (LuaState* a), (a));
	CreateLoader(int, lua_gc, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(int, lua_next, (LuaState* a, int b), (a, b));
	CreateLoader(void, lua_concat, (LuaState* a, int b), (a, b));
	CreateLoader(lua_Alloc, lua_getallocf, (LuaState* a, void** b), (a, b));
	CreateLoader(void, lua_setallocf, (LuaState* a, lua_Alloc b, void* c), (a, b, c));
	CreateLoader(void, lua_setlevel, (LuaState* a, LuaState* b), (a, b));
	CreateLoader(int, lua_getstack, (LuaState* a, int b, LuaDebug* c), (a, b, c));
	CreateLoader(int, lua_getinfo, (LuaState* a, const char* b, LuaDebug* c), (a, b, c));
	CreateLoader(const char*, lua_getlocal, (LuaState* a, const LuaDebug* b, int c), (a, b, c));
	CreateLoader(const char*, lua_setlocal, (LuaState* a, const LuaDebug* b, int c), (a, b, c));
	CreateLoader(const char*, lua_getupvalue, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(const char*, lua_setupvalue, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(int, lua_sethook, (LuaState* a, lua_Hook b, int c, int d), (a, b, c, d));
	CreateLoader(lua_Hook, lua_gethook, (LuaState* a), (a));
	CreateLoader(int, lua_gethookmask, (LuaState* a), (a));
	CreateLoader(int, lua_gethookcount, (LuaState* a), (a));
	CreateLoader(void*, lua_upvalueid, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(void, lua_upvaluejoin, (LuaState* a, int b, int c, int d, int e), (a, b, c, d, e));
	CreateLoader(int, lua_loadx, (LuaState* a, lua_Reader b, void* c, const char* d, const char* e), (a, b, c, d, e));

	CreateLoader(int, luaL_typerror, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(void, luaL_openlib, (LuaState* a, const char* b, const luaL_Reg* c, int d), (a, b, c, d));
	CreateLoader(void, luaL_register, (LuaState* a, const char* b, const luaL_Reg* c), (a, b, c));
	CreateLoader(int, luaL_getmetafield, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(int, luaL_callmeta, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(int, luaL_argerror, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(const char*, luaL_checklstring, (LuaState* a, int b, size_t* c), (a, b, c));
	CreateLoader(const char*, luaL_optlstring, (LuaState* a, int b, const char* c, size_t* d), (a, b, c, d));
	CreateLoader(lua_Number, luaL_checknumber, (LuaState* a, int b), (a, b));
	CreateLoader(lua_Number, luaL_optnumber, (LuaState* a, int b, lua_Number c), (a, b, c));
	CreateLoader(lua_Integer, luaL_checkinteger, (LuaState* a, int b), (a, b));
	CreateLoader(lua_Integer, luaL_optinteger, (LuaState* a, int b, lua_Integer c), (a, b, c));
	CreateLoader(void, luaL_checkstack, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(void, luaL_checktype, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(void, luaL_checkany, (LuaState* a, int b), (a, b));
	CreateLoader(int, luaL_newmetatable_type, (LuaState* a, const char* b, int c), (a, b, c));
	CreateLoader(int, luaL_newmetatable, (LuaState* a, const char* b), (a, b));
	CreateLoader(void*, luaL_checkudata, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(void, luaL_where, (LuaState* a, int b), (a, b));
	CreateLoader(int, luaL_checkoption, (LuaState* a, int b, const char* c, const char* const d[]), (a, b, c, d));
	CreateLoader(int, luaL_ref, (LuaState* a, int b), (a, b));
	CreateLoader(void, luaL_unref, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(int, luaL_loadfile, (LuaState* a, const char* b), (a, b));
	CreateLoader(int, luaL_loadbuffer, (LuaState* a, const char* b, size_t c, const char* d), (a, b, c, d));
	CreateLoader(int, luaL_loadstring, (LuaState* a, const char* b), (a, b));
	CreateLoader(LuaState*, luaL_newstate, (), ());
	CreateLoader(const char*, luaL_gsub, (LuaState* a, const char* b, const char* c, const char* d), (a, b, c, d));
	CreateLoader(const char*, luaL_findtable, (LuaState* a, int b, const char* c, int d), (a, b, c, d));
	CreateLoader(int, luaL_fileresult, (LuaState* a, int b, const char* c), (a, b, c));
	CreateLoader(int, luaL_execresult, (LuaState* a, int b), (a, b));
	CreateLoader(int, luaL_loadfilex, (LuaState* a, const char* b, const char* c), (a, b, c));
	CreateLoader(int, luaL_loadbufferx, (LuaState* a, const char* b, size_t c, const char* d, const char* e), (a, b, c, d, e));
	CreateLoader(void, luaL_traceback, (LuaState* a, LuaState* b, const char* c, int d), (a, b, c, d));
	CreateLoader(void, luaL_buffinit, (LuaState* a, luaL_Buffer* b), (a, b));
	CreateLoader(char*, luaL_prepbuffer, (luaL_Buffer* a), (a));
	CreateLoader(void, luaL_addlstring, (luaL_Buffer* a, const char* b, size_t c), (a, b, c));
	CreateLoader(void, luaL_addstring, (luaL_Buffer* a, const char* b), (a, b));
	CreateLoader(void, luaL_addvalue, (luaL_Buffer* a), (a));
	CreateLoader(void, luaL_pushresult, (luaL_Buffer* a), (a));

	const char* lua_pushfstring(LuaState* L, const char* fmt, ...)
	{
		typedef const char* (*lua_pushfstring_type)(LuaState*, const char*, ...);

		lua_pushfstring_type original = GetSymbol<lua_pushfstring_type>("lua_pushfstring");
		if (original != nullptr)
		{
			va_list vargs;
			va_start(vargs, fmt);
			const char* res = lua_pushvfstring(L, fmt, vargs);
			va_end(vargs);
			return res;
		}

		std::abort();
	}

	int luaL_error(LuaState* L, const char* fmt, ...)
	{
		typedef int (*luaL_error_type)(LuaState*, const char*, ...);

		luaL_error_type original = GetSymbol<luaL_error_type>("luaL_error");
		if (original != nullptr)
		{
			va_list vargs;
			va_start(vargs, fmt);
			lua_pushvfstring(L, fmt, vargs);
			va_end(vargs);
			return lua_error(L);
		}

		std::abort();
	}

	CreateLoader(int, luaopen_base, (LuaState* a), (a));
	CreateLoader(int, luaopen_math, (LuaState* a), (a));
	CreateLoader(int, luaopen_string, (LuaState* a), (a));
	CreateLoader(int, luaopen_table, (LuaState* a), (a));
	CreateLoader(int, luaopen_os, (LuaState* a), (a));
	CreateLoader(int, luaopen_package, (LuaState* a), (a));
	CreateLoader(int, luaopen_debug, (LuaState* a), (a));
	CreateLoader(int, luaopen_bit, (LuaState* a), (a));
	CreateLoader(int, luaopen_jit, (LuaState* a), (a));

	CreateLoader(void, luaL_openlibs, (LuaState* a), (a));

	CreateLoader(int, luaJIT_setmode, (LuaState* a, int b, int c), (a, b, c));
	CreateLoader(void, LUAJIT_VERSION_SYM, (), ());
}
