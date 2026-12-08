#pragma once
#include "Lua/LuaBase.h"

struct LuaState {
    unsigned char _ignore_this_common_lua_header_[92 + 22];
    ILuaBase* L;
};


#define LUA_FUNCTION( FUNC )                            \
            int FUNC##__Imp( ILuaBase *LUA );   \
            int FUNC( LuaState* LUA )                            \
            {                                                   \
                ILuaBase *L = LUA->L;     \
                L->SetState(LUA);                               \
                return FUNC##__Imp( L );                      \
            }                                                   \
            int FUNC##__Imp( [[maybe_unused]] ILuaBase *L )

#define LUA_FUNCTION_EXTERN(FUNC)								\
		        int FUNC##__Imp(ILuaBase* L);							\
		        int FUNC(LuaState* L);

#define LUA_FUNCTION_GETTER(FUNC, type, field)					\
		        LUA_FUNCTION(FUNC) { LUA->Push##type(field); return 1; }

#define LUA_FUNCTION_SETTER(FUNC, type, field)					\
		        LUA_FUNCTION(FUNC) { LUA->Check##type(1); field = L->GetNumber(1); return 1; }

#define LUA_FUNCTION_BSETTER(FUNC, field)					\
		        LUA_FUNCTION(FUNC) { L->CheckType(1, 1); field = L->GetBool(1); return 1; }

#define LUA_FUNCTION_EXTERN_GETSET(FUNC)						\
		        LUA_FUNCTION_EXTERN(Get ## FUNC);						\
		        LUA_FUNCTION_EXTERN(Set ## FUNC);

#define LUA_FUNCTION_GETSET(FUNC, type, field)					\
		        LUA_FUNCTION_GETTER(Get ## FUNC, type, field);			\
		        LUA_FUNCTION_SETTER(Set ## FUNC, type, field);

    