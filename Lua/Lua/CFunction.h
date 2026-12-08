#include <cstring>
#include "../../SE/SE.h"
#include "../../Util/Util.h"
#include "LuaBase.h"

namespace LuaHook {
    inline CFunction FindCFunction(const char* table, const char* func_name) {
        if (!g_pLuaLibraries || !table || !func_name)
            return nullptr;

        auto cur = g_pLuaLibraries->m_pNext;
        if (!cur)
            return nullptr;

        cur = cur->m_pNext;
        if (!cur)
            return nullptr;

        for (size_t i = 0; i < g_pLuaLibraries->m_nSize && cur; i++, cur = cur->m_pNext) {
            auto lib = cur->m_pLibrary;

            if (!lib || !lib->m_pszTable)
                continue;

            if (!strcmp(lib->m_pszTable, table)) {
                for (size_t j = 0; j < lib->m_vecLibFuncs.size(); j++) {
                    auto func = lib->m_vecLibFuncs[j];

                    if (!func || !func->m_pszName)
                        continue;

                    if (!strcmp(func->m_pszName, func_name)) {
                        return func->m_pfnHandler;
                    }
                }

                return nullptr;
            }
        }

        if (!g_pLuaClasses)
            return nullptr;

        for (size_t i = 0; i < g_pLuaClasses->m_vecClasses.size(); i++) {
            auto lua_class = g_pLuaClasses->m_vecClasses[i];

            if (!lua_class || !lua_class->m_pszName)
                continue;

            if (!strcmp(lua_class->m_pszName, table)) {
                if (!lua_class->m_pvecLibFuncs)
                    return nullptr;

                for (size_t j = 0; j < lua_class->m_pvecLibFuncs->size(); j++) {
                    auto func = (*lua_class->m_pvecLibFuncs)[j];

                    if (!func || !func->m_pszName)
                        continue;

                    if (!strcmp(func->m_pszName, func_name)) {
                        return func->m_pfnHandler;
                    }
                }

                return nullptr;
            }
        }

        return nullptr;
    }
}