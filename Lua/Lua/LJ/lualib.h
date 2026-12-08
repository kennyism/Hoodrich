/*
** Standard library header.
** Copyright (C) 2005-2015 Mike Pall. See Copyright Notice in luajit.h
*/

#ifndef _LUALIB_H
#define _LUALIB_H

#include "lua.h"

#define LUA_FILEHANDLE	"FILE*"

#define LUA_COLIBNAME	"coroutine"
#define LUA_MATHLIBNAME	"math"
#define LUA_STRLIBNAME	"string"
#define LUA_TABLIBNAME	"table"
#define LUA_IOLIBNAME	"io"
#define LUA_OSLIBNAME	"os"
#define LUA_LOADLIBNAME	"package"
#define LUA_DBLIBNAME	"debug"
#define LUA_BITLIBNAME	"bit"
#define LUA_JITLIBNAME	"jit"
#define LUA_FFILIBNAME	"ffi"

LUALIB_API int luaopen_base(LuaState* L);
LUALIB_API int luaopen_math(LuaState* L);
LUALIB_API int luaopen_string(LuaState* L);
LUALIB_API int luaopen_table(LuaState* L);
LUALIB_API int luaopen_io(LuaState* L);
LUALIB_API int luaopen_os(LuaState* L);
LUALIB_API int luaopen_package(LuaState* L);
LUALIB_API int luaopen_debug(LuaState* L);
LUALIB_API int luaopen_bit(LuaState* L);
LUALIB_API int luaopen_jit(LuaState* L);
LUALIB_API int luaopen_ffi(LuaState* L);

LUALIB_API void luaL_openlibs(LuaState* L);

#ifndef lua_assert
#define lua_assert(x)	((void)0)
#endif

#endif
