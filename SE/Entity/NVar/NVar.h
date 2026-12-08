#pragma once

#include <unordered_map>
#include <string>

#include "../../../Util/Util.h"
#include "DTRecv.h"

namespace NetVars {
	inline std::unordered_map<size_t, RecvProp*> List;

	template <typename T>
	T* GetNetVar(void* Object, std::string VarName) {
		std::hash<std::string> Hash;
		RecvProp* Prop = NetVars::List[Hash(VarName)];

		if (!Prop)
			return nullptr;

		return VMT::GetVarAt<T>(Object, Prop->m_Offset);
	}

	void StoreRecvTable(RecvTable* Table);
	void Create();
	void Destroy();
}

#define NVar(Type, MethodName, szVarName)					\
	Type& MethodName()										\
	{														\
		return *NetVars::GetNetVar<Type>(this, szVarName);	\
	}