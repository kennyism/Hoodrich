/*
** $Id: lauxlib.h,v 1.88.1.1 2007/12/27 13:02:25 roberto Exp $
** Auxiliary functions for building Lua libraries
** See Copyright Notice in lua.h
*/


#ifndef lauxlib_h
#define lauxlib_h


#include <stddef.h>
#include <stdio.h>

#include "lua.h"


#define luaL_getn(L,i)          ((int)lua_objlen(L, i))
#define luaL_setn(L,i,j)        ((void)0)  /* no op! */

/* extra error code for `luaL_load' */
#define LUA_ERRFILE     (LUA_ERRERR+1)

typedef struct luaL_Reg {
  const char *name;
  lua_CFunction func;
} luaL_Reg;

LUALIB_API void (luaL_openlib) (LuaState *L, const char *libname,
                                const luaL_Reg *l, int nup);
LUALIB_API void (luaL_register) (LuaState *L, const char *libname,
                                const luaL_Reg *l);
LUALIB_API int (luaL_getmetafield) (LuaState *L, int obj, const char *e);
LUALIB_API int (luaL_callmeta) (LuaState *L, int obj, const char *e);
LUALIB_API int (luaL_typerror) (LuaState *L, int narg, const char *tname);
LUALIB_API int (luaL_argerror) (LuaState *L, int numarg, const char *extramsg);
LUALIB_API const char *(luaL_checklstring) (LuaState *L, int numArg,
                                                          size_t *l);
LUALIB_API const char *(luaL_optlstring) (LuaState *L, int numArg,
                                          const char *def, size_t *l);
LUALIB_API lua_Number (luaL_checknumber) (LuaState *L, int numArg);
LUALIB_API lua_Number (luaL_optnumber) (LuaState *L, int nArg, lua_Number def);

LUALIB_API lua_Integer (luaL_checkinteger) (LuaState *L, int numArg);
LUALIB_API lua_Integer (luaL_optinteger) (LuaState *L, int nArg,
                                          lua_Integer def);

LUALIB_API void (luaL_checkstack) (LuaState *L, int sz, const char *msg);
LUALIB_API void (luaL_checktype) (LuaState *L, int narg, int t);
LUALIB_API void (luaL_checkany) (LuaState *L, int narg);

LUALIB_API int   (luaL_newmetatable) (LuaState *L, const char *tname);
LUALIB_API void *(luaL_checkudata) (LuaState *L, int ud, const char *tname);

LUALIB_API void (luaL_where) (LuaState *L, int lvl);
LUALIB_API int (luaL_error) (LuaState *L, const char *fmt, ...);

LUALIB_API int (luaL_checkoption) (LuaState *L, int narg, const char *def,
                                   const char *const lst[]);

LUALIB_API int (luaL_ref) (LuaState *L, int t);
LUALIB_API void (luaL_unref) (LuaState *L, int t, int ref);

LUALIB_API int (luaL_loadfile) (LuaState *L, const char *filename);
LUALIB_API int (luaL_loadbuffer) (LuaState *L, const char *buff, size_t sz,
                                  const char *name);
LUALIB_API int (luaL_loadstring) (LuaState *L, const char *s);

LUALIB_API LuaState *(luaL_newstate) (void);


LUALIB_API const char *(luaL_gsub) (LuaState *L, const char *s, const char *p,
                                                  const char *r);

LUALIB_API const char *(luaL_findtable) (LuaState *L, int idx,
                                         const char *fname, int szhint);

/* From Lua 5.2. */
LUALIB_API int luaL_fileresult(LuaState *L, int stat, const char *fname);
LUALIB_API int luaL_execresult(LuaState *L, int stat);
LUALIB_API int (luaL_loadfilex) (LuaState *L, const char *filename,
				 const char *mode);
LUALIB_API int (luaL_loadbufferx) (LuaState *L, const char *buff, size_t sz,
				   const char *name, const char *mode);
LUALIB_API void luaL_traceback (LuaState *L, LuaState *L1, const char *msg,
				int level);


/*
** ===============================================================
** some useful macros
** ===============================================================
*/

#define luaL_argcheck(L, cond,numarg,extramsg)	\
		((void)((cond) || luaL_argerror(L, (numarg), (extramsg))))
#define luaL_checkstring(L,n)	(luaL_checklstring(L, (n), NULL))
#define luaL_optstring(L,n,d)	(luaL_optlstring(L, (n), (d), NULL))
#define luaL_checkint(L,n)	((int)luaL_checkinteger(L, (n)))
#define luaL_optint(L,n,d)	((int)luaL_optinteger(L, (n), (d)))
#define luaL_checklong(L,n)	((long)luaL_checkinteger(L, (n)))
#define luaL_optlong(L,n,d)	((long)luaL_optinteger(L, (n), (d)))

#define luaL_typename(L,i)	lua_typename(L, lua_type(L,(i)))

#define luaL_dofile(L, fn) \
	(luaL_loadfile(L, fn) || lua_pcall(L, 0, LUA_MULTRET, 0))

#define luaL_dostring(L, s) \
	(luaL_loadstring(L, s) || lua_pcall(L, 0, LUA_MULTRET, 0))

#define luaL_getmetatable(L,n)	(lua_getfield(L, LUA_REGISTRYINDEX, (n)))

#define luaL_opt(L,f,n,d)	(lua_isnoneornil(L,(n)) ? (d) : f(L,(n)))

/*
** {======================================================
** Generic Buffer manipulation
** =======================================================
*/



typedef struct luaL_Buffer {
  char *p;			/* current position in buffer */
  int lvl;  /* number of strings in the stack (level) */
  LuaState *L;
  char buffer[LUAL_BUFFERSIZE];
} luaL_Buffer;

#define luaL_addchar(B,c) \
  ((void)((B)->p < ((B)->buffer+LUAL_BUFFERSIZE) || luaL_prepbuffer(B)), \
   (*(B)->p++ = (char)(c)))

/* compatibility only */
#define luaL_putchar(B,c)	luaL_addchar(B,c)

#define luaL_addsize(B,n)	((B)->p += (n))

LUALIB_API void (luaL_buffinit) (LuaState *L, luaL_Buffer *B);
LUALIB_API char *(luaL_prepbuffer) (luaL_Buffer *B);
LUALIB_API void (luaL_addlstring) (luaL_Buffer *B, const char *s, size_t l);
LUALIB_API void (luaL_addstring) (luaL_Buffer *B, const char *s);
LUALIB_API void (luaL_addvalue) (luaL_Buffer *B);
LUALIB_API void (luaL_pushresult) (luaL_Buffer *B);


/* }====================================================== */


/* compatibility with ref system */

/* pre-defined references */
#define LUA_NOREF       (-2)
#define LUA_REFNIL      (-1)

#define lua_ref(L,lock) ((lock) ? luaL_ref(L, LUA_REGISTRYINDEX) : \
      (lua_pushstring(L, "unlocked references are obsolete"), lua_error(L), 0))

#define lua_unref(L,ref)        luaL_unref(L, LUA_REGISTRYINDEX, (ref))

#define lua_getref(L,ref)       lua_rawgeti(L, LUA_REGISTRYINDEX, (ref))


#define luaL_reg	luaL_Reg

#endif
