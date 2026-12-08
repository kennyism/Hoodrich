#include <map>
#include <string>
#include <vector>
#include <functional>
#include <memory>
#include "../../SE/SE.h"
#include "AutoStack.h"

using fnIntLua = std::function<int(CLuaInterface* LUA)>;
using fnVoidLua = std::function<void(CLuaInterface* LUA)>;

class Callback {
    public:
        std::string m_strIdentifier;
        std::string m_strName;
        int m_iReference;

        Callback(std::string strIdentifier, std::string strName, int iReference)
            : m_strIdentifier(std::move(strIdentifier)),
              m_strName(std::move(strName)),
              m_iReference(iReference) {}
};

class CallbackSystem {
    private:
        std::map<std::string, std::vector<std::unique_ptr<Callback>>> m_mapCallbacks;

    public:
        std::vector<std::unique_ptr<Callback>>* GetCallbacks(const std::string& strIdentifier) {
            auto it = m_mapCallbacks.find(strIdentifier);
            return (it != m_mapCallbacks.end()) ? &it->second : nullptr;
        }

        void Add(const std::string& strIdentifier, const std::string& strName, int iReference) {
            auto& vecCallbacks = m_mapCallbacks[strIdentifier];
            auto it = std::find_if(vecCallbacks.begin(), vecCallbacks.end(),
                [&strName](const auto& pCallback) { return pCallback->m_strName == strName; });

            if (it != vecCallbacks.end()) {
                (*it)->m_iReference = iReference;
            } else {
                vecCallbacks.push_back(std::make_unique<Callback>(strIdentifier, strName, iReference));
            }
        }

        void Remove(const std::string& strIdentifier, const std::string& strName) {
            auto itMap = m_mapCallbacks.find(strIdentifier);
            if (itMap == m_mapCallbacks.end()) return;

            auto& vecCallbacks = itMap->second;
            auto itVec = std::find_if(vecCallbacks.begin(), vecCallbacks.end(), 
                [&strName](const auto& pCallback) { return pCallback->m_strName == strName; });

            if (itVec != vecCallbacks.end()) {
                g_rClient->ReferenceFree((*itVec)->m_iReference);
                vecCallbacks.erase(itVec);
            }
        }

        void Clear() {
            for (auto& pair : m_mapCallbacks) {
                for (auto& pCallback : pair.second) {
                    g_rClient->ReferenceFree(pCallback->m_iReference); 
                }
            }

            m_mapCallbacks.clear();
        }

        void Call(const char* strIdentifier, fnIntLua fnArguments = [](CLuaInterface*) { return 0; }, fnVoidLua fnReturn = [](CLuaInterface*) {}, int iArgCount = 1) {
            auto it = m_mapCallbacks.find(strIdentifier);
            if (it == m_mapCallbacks.end()) return;

            for (auto& pCallback : it->second) {
                AutoStack StackGuard(g_rClient);
                g_rClient->ReferencePush(pCallback->m_iReference);
                int iArgs = fnArguments(g_rClient);
                g_rClient->PCall(iArgs, iArgCount, 0);
                fnReturn(g_rClient);
            }
        }
};

#define EMPTY_CALLBACK_ARGUMENTS [](ILuaBase* LUA) { return 0; }
#define EMPTY_CALLBACK_RETURN [](ILuaBase* LUA) {}

inline CallbackSystem Callbacks;