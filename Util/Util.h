#pragma once
#include "Console/Console.h"
#include "Memory/Memory.h"
#include "Memory/VMT.h"
#include "MinHook/MinHook.h"

#define VWRAP(Argument)			\
	VMT::RefWrapper(Argument)

#define VPROXY(MethodName, Index, ReturnType, Arguments, ...)				\
	ReturnType MethodName Arguments											\
	{																		\
		return VMT::Call<ReturnType>((void*)this, Index, ## __VA_ARGS__);	\
	}

#define SIGPROXY(MethodName, ModuleName, Signature, ReturnType, Arguments, ...)							\
	ReturnType MethodName Arguments																		\
	{																									\
		static uintptr_t MethodAddr = Memory::FindSignature(##ModuleName, ##Signature);					\
		return VMT::CallAddr<ReturnType>((void*)this, MethodAddr, ## __VA_ARGS__);						\
	}

#define CLPROXY(MethodName, Signature, ReturnType, Arguments, ...) SIGPROXY(MethodName, "client.dll", Signature, ReturnType, Arguments, __VA_ARGS__)
#define ENPROXY(MethodName, Signature, ReturnType, Arguments, ...) SIGPROXY(MethodName, "engine.dll", Signature, ReturnType, Arguments, __VA_ARGS__)

#define PROXYVAR(MethodName, Type, Index)			\
	Type* MethodName()								\
	{												\
		return VMT::GetVarAt<Type>(this, Index);	\
	}

#define OFFSETVAR(type, funcName, offset) type& fnName() const noexcept { return *reinterpret_cast<type*>(reinterpret_cast<std::uintptr_t>(this) + offset); }
