/*
** $Id: lua.h,v 1.218.1.5 2008/08/06 13:30:12 roberto Exp $
** Lua - An Extensible Extension Language
** Lua.org, PUC-Rio, Brazil (http://www.lua.org)
** See Copyright Notice at the end of this file
*/


#ifndef lua_h
#define lua_h

#include <stdarg.h>
#include <stddef.h>


#include "luaconf.h"


#define LUA_VERSION	"Lua 5.1"
#define LUA_RELEASE	"Lua 5.1.4"
#define LUA_VERSION_NUM	501
#define LUA_COPYRIGHT	"Copyright (C) 1994-2008 Lua.org, PUC-Rio"
#define LUA_AUTHORS	"R. Ierusalimschy, L. H. de Figueiredo & W. Celes"


/* mark for precompiled code (`<esc>Lua') */
#define	LUA_SIGNATURE	"\033Lua"

/* option for multiple returns in `lua_pcall' and `lua_call' */
#define LUA_MULTRET	(-1)


/*
** pseudo-indices
*/
#define LUA_REGISTRYINDEX	(-10000)
#define LUA_ENVIRONINDEX	(-10001)
#define LUA_GLOBALSINDEX	(-10002)
#define lua_upvalueindex(i)	(LUA_GLOBALSINDEX-(i))


/* thread status; 0 is OK */
#define LUA_YIELD	1
#define LUA_ERRRUN	2
#define LUA_ERRSYNTAX	3
#define LUA_ERRMEM	4
#define LUA_ERRERR	5


typedef struct LuaState LuaState;

typedef int (*lua_CFunction) (LuaState *L);


/*
** functions that read/write blocks when loading/dumping Lua chunks
*/
typedef const char * (*lua_Reader) (LuaState *L, void *ud, size_t *sz);

typedef int (*lua_Writer) (LuaState *L, const void* p, size_t sz, void* ud);


/*
** prototype for memory-allocation functions
*/
typedef void * (*lua_Alloc) (void *ud, void *ptr, size_t osize, size_t nsize);


/*
** basic types
*/
#define LUA_TNONE		(-1)

#define LUA_TNIL		0
#define LUA_TBOOLEAN		1
#define LUA_TLIGHTUSERDATA	2
#define LUA_TNUMBER		3
#define LUA_TSTRING		4
#define LUA_TTABLE		5
#define LUA_TFUNCTION		6
#define LUA_TUSERDATA		7
#define LUA_TTHREAD		8



/* minimum Lua stack available to a C function */
#define LUA_MINSTACK	20


/*
** generic extra include file
*/
#if defined(LUA_USER_H)
#include LUA_USER_H
#endif


/* type of numbers in Lua */
typedef LUA_NUMBER lua_Number;


/* type for integer functions */
typedef LUA_INTEGER lua_Integer;



/*
** state manipulation
*/
LUA_API LuaState *(lua_newstate) (lua_Alloc f, void *ud);
LUA_API void       (lua_close) (LuaState *L);
LUA_API LuaState *(lua_newthread) (LuaState *L);

LUA_API lua_CFunction (lua_atpanic) (LuaState *L, lua_CFunction panicf);


/*
** basic stack manipulation
*/
LUA_API int   (lua_gettop) (LuaState *L);
LUA_API void  (lua_settop) (LuaState *L, int idx);
LUA_API void  (lua_pushvalue) (LuaState *L, int idx);
LUA_API void  (lua_remove) (LuaState *L, int idx);
LUA_API void  (lua_insert) (LuaState *L, int idx);
LUA_API void  (lua_replace) (LuaState *L, int idx);
LUA_API int   (lua_checkstack) (LuaState *L, int sz);

LUA_API void  (lua_xmove) (LuaState *from, LuaState *to, int n);


/*
** access functions (stack -> C)
*/

LUA_API int             (lua_isnumber) (LuaState *L, int idx);
LUA_API int             (lua_isstring) (LuaState *L, int idx);
LUA_API int             (lua_iscfunction) (LuaState *L, int idx);
LUA_API int             (lua_isuserdata) (LuaState *L, int idx);
LUA_API int             (lua_type) (LuaState *L, int idx);
LUA_API const char     *(lua_typename) (LuaState *L, int tp);

LUA_API int            (lua_equal) (LuaState *L, int idx1, int idx2);
LUA_API int            (lua_rawequal) (LuaState *L, int idx1, int idx2);
LUA_API int            (lua_lessthan) (LuaState *L, int idx1, int idx2);

LUA_API lua_Number      (lua_tonumber) (LuaState *L, int idx);
LUA_API lua_Integer     (lua_tointeger) (LuaState *L, int idx);
LUA_API int             (lua_toboolean) (LuaState *L, int idx);
LUA_API const char     *(lua_tolstring) (LuaState *L, int idx, size_t *len);
LUA_API size_t          (lua_objlen) (LuaState *L, int idx);
LUA_API lua_CFunction   (lua_tocfunction) (LuaState *L, int idx);
LUA_API void	       *(lua_touserdata) (LuaState *L, int idx);
LUA_API LuaState      *(lua_tothread) (LuaState *L, int idx);
LUA_API const void     *(lua_topointer) (LuaState *L, int idx);


/*
** push functions (C -> stack)
*/
LUA_API void  (lua_pushnil) (LuaState *L);
LUA_API void  (lua_pushnumber) (LuaState *L, lua_Number n);
LUA_API void  (lua_pushinteger) (LuaState *L, lua_Integer n);
LUA_API void  (lua_pushlstring) (LuaState *L, const char *s, size_t l);
LUA_API void  (lua_pushstring) (LuaState *L, const char *s);
LUA_API const char *(lua_pushvfstring) (LuaState *L, const char *fmt,
                                                      va_list argp);
LUA_API const char *(lua_pushfstring) (LuaState *L, const char *fmt, ...);
LUA_API void  (lua_pushcclosure) (LuaState *L, lua_CFunction fn, int n);
LUA_API void  (lua_pushboolean) (LuaState *L, int b);
LUA_API void  (lua_pushlightuserdata) (LuaState *L, void *p);
LUA_API int   (lua_pushthread) (LuaState *L);


/*
** get functions (Lua -> stack)
*/
LUA_API void  (lua_gettable) (LuaState *L, int idx);
LUA_API void  (lua_getfield) (LuaState *L, int idx, const char *k);
LUA_API void  (lua_rawget) (LuaState *L, int idx);
LUA_API void  (lua_rawgeti) (LuaState *L, int idx, int n);
LUA_API void  (lua_createtable) (LuaState *L, int narr, int nrec);
LUA_API void *(lua_newuserdata) (LuaState *L, size_t sz);
LUA_API int   (lua_getmetatable) (LuaState *L, int objindex);
LUA_API void  (lua_getfenv) (LuaState *L, int idx);


/*
** set functions (stack -> Lua)
*/
LUA_API void  (lua_settable) (LuaState *L, int idx);
LUA_API void  (lua_setfield) (LuaState *L, int idx, const char *k);
LUA_API void  (lua_rawset) (LuaState *L, int idx);
LUA_API void  (lua_rawseti) (LuaState *L, int idx, int n);
LUA_API int   (lua_setmetatable) (LuaState *L, int objindex);
LUA_API int   (lua_setfenv) (LuaState *L, int idx);


/*
** `load' and `call' functions (load and run Lua code)
*/
LUA_API void  (lua_call) (LuaState *L, int nargs, int nresults);
LUA_API int   (lua_pcall) (LuaState *L, int nargs, int nresults, int errfunc);
LUA_API int   (lua_cpcall) (LuaState *L, lua_CFunction func, void *ud);
LUA_API int   (lua_load) (LuaState *L, lua_Reader reader, void *dt,
                                        const char *chunkname);

LUA_API int (lua_dump) (LuaState *L, lua_Writer writer, void *data);


/*
** coroutine functions
*/
LUA_API int  (lua_yield) (LuaState *L, int nresults);
LUA_API int  (lua_resume) (LuaState *L, int narg);
LUA_API int  (lua_status) (LuaState *L);

/*
** garbage-collection function and options
*/

#define LUA_GCSTOP		0
#define LUA_GCRESTART		1
#define LUA_GCCOLLECT		2
#define LUA_GCCOUNT		3
#define LUA_GCCOUNTB		4
#define LUA_GCSTEP		5
#define LUA_GCSETPAUSE		6
#define LUA_GCSETSTEPMUL	7

LUA_API int (lua_gc) (LuaState *L, int what, int data);


/*
** miscellaneous functions
*/

LUA_API int   (lua_error) (LuaState *L);

LUA_API int   (lua_next) (LuaState *L, int idx);

LUA_API void  (lua_concat) (LuaState *L, int n);

LUA_API lua_Alloc (lua_getallocf) (LuaState *L, void **ud);
LUA_API void lua_setallocf (LuaState *L, lua_Alloc f, void *ud);



/*
** ===============================================================
** some useful macros
** ===============================================================
*/

#define lua_pop(L,n)		lua_settop(L, -(n)-1)

#define lua_newtable(L)		lua_createtable(L, 0, 0)

#define lua_register(L,n,f) (lua_pushcfunction(L, (f)), lua_setglobal(L, (n)))

#define lua_pushcfunction(L,f)	lua_pushcclosure(L, (f), 0)

#define lua_strlen(L,i)		lua_objlen(L, (i))

#define lua_isfunction(L,n)	(lua_type(L, (n)) == LUA_TFUNCTION)
#define lua_istable(L,n)	(lua_type(L, (n)) == LUA_TTABLE)
#define lua_islightuserdata(L,n)	(lua_type(L, (n)) == LUA_TLIGHTUSERDATA)
#define lua_isnil(L,n)		(lua_type(L, (n)) == LUA_TNIL)
#define lua_isboolean(L,n)	(lua_type(L, (n)) == LUA_TBOOLEAN)
#define lua_isthread(L,n)	(lua_type(L, (n)) == LUA_TTHREAD)
#define lua_isnone(L,n)		(lua_type(L, (n)) == LUA_TNONE)
#define lua_isnoneornil(L, n)	(lua_type(L, (n)) <= 0)

#define lua_pushliteral(L, s)	\
	lua_pushlstring(L, "" s, (sizeof(s)/sizeof(char))-1)

#define lua_setglobal(L,s)	lua_setfield(L, LUA_GLOBALSINDEX, (s))
#define lua_getglobal(L,s)	lua_getfield(L, LUA_GLOBALSINDEX, (s))

#define lua_tostring(L,i)	lua_tolstring(L, (i), NULL)



/*
** compatibility macros and functions
*/

#define lua_open()	luaL_newstate()

#define lua_getregistry(L)	lua_pushvalue(L, LUA_REGISTRYINDEX)

#define lua_getgccount(L)	lua_gc(L, LUA_GCCOUNT, 0)

#define lua_Chunkreader		lua_Reader
#define lua_Chunkwriter		lua_Writer


/* hack */
LUA_API void lua_setlevel	(LuaState *from, LuaState *to);


/*
** {======================================================================
** Debug API
** =======================================================================
*/


/*
** Event codes
*/
#define LUA_HOOKCALL	0
#define LUA_HOOKRET	1
#define LUA_HOOKLINE	2
#define LUA_HOOKCOUNT	3
#define LUA_HOOKTAILRET 4


/*
** Event masks
*/
#define LUA_MASKCALL	(1 << LUA_HOOKCALL)
#define LUA_MASKRET	(1 << LUA_HOOKRET)
#define LUA_MASKLINE	(1 << LUA_HOOKLINE)
#define LUA_MASKCOUNT	(1 << LUA_HOOKCOUNT)

typedef struct LuaDebug LuaDebug;  /* activation record */


/* Functions to be called by the debuger in specific events */
typedef void (*lua_Hook) (LuaState *L, LuaDebug *ar);


LUA_API int lua_getstack (LuaState *L, int level, LuaDebug *ar);
LUA_API int lua_getinfo (LuaState *L, const char *what, LuaDebug *ar);
LUA_API const char *lua_getlocal (LuaState *L, const LuaDebug *ar, int n);
LUA_API const char *lua_setlocal (LuaState *L, const LuaDebug *ar, int n);
LUA_API const char *lua_getupvalue (LuaState *L, int funcindex, int n);
LUA_API const char *lua_setupvalue (LuaState *L, int funcindex, int n);
LUA_API int lua_sethook (LuaState *L, lua_Hook func, int mask, int count);
LUA_API lua_Hook lua_gethook (LuaState *L);
LUA_API int lua_gethookmask (LuaState *L);
LUA_API int lua_gethookcount (LuaState *L);

/* From Lua 5.2. */
LUA_API void *lua_upvalueid (LuaState *L, int idx, int n);
LUA_API void lua_upvaluejoin (LuaState *L, int idx1, int n1, int idx2, int n2);
LUA_API int lua_loadx (LuaState *L, lua_Reader reader, void *dt,
		       const char *chunkname, const char *mode);


struct LuaDebug {
  int event;
  const char *name;	/* (n) */
  const char *namewhat;	/* (n) `global', `local', `field', `method' */
  const char *what;	/* (S) `Lua', `C', `main', `tail' */
  const char *source;	/* (S) */
  int currentline;	/* (l) */
  int nups;		/* (u) number of upvalues */
  int linedefined;	/* (S) */
  int lastlinedefined;	/* (S) */
  char short_src[LUA_IDSIZE]; /* (S) */
  /* private part */
  int i_ci;  /* active function */
};

/* }====================================================================== */


/******************************************************************************
* Copyright (C) 1994-2008 Lua.org, PUC-Rio.  All rights reserved.
*
* Permission is hereby granted, free of charge, to any person obtaining
* a copy of this software and associated documentation files (the
* "Software"), to deal in the Software without restriction, including
* without limitation the rights to use, copy, modify, merge, publish,
* distribute, sublicense, and/or sell copies of the Software, and to
* permit persons to whom the Software is furnished to do so, subject to
* the following conditions:
*
* The above copyright notice and this permission notice shall be
* included in all copies or substantial portions of the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
******************************************************************************/


#endif
