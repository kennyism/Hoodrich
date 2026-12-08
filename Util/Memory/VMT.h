#pragma once

#include <utility>
#include <cstdint>

namespace VMT {
	static inline void** GetVTable(void* pObject) {
		return *reinterpret_cast<void***>(pObject);
	}

	template <typename T>
	static inline T GetVTable(void* pObject, std::uintptr_t idx) {
		return reinterpret_cast<T>(GetVTable(pObject)[idx]);
	}

	template <typename Type>
	Type* GetVarAt(void* Object, uintptr_t Index) {
		return reinterpret_cast<Type*>(reinterpret_cast<uintptr_t>(Object) + Index);
	}

	static inline void** Get(void* obj) {
		return *reinterpret_cast<void***>(obj);
	}

	template <typename T>
	static inline T Get(void* obj, std::uintptr_t index) {
		return reinterpret_cast<T>(Get(obj)[index]);
	}
	template <typename T>
	struct RefWrapper {
		T& ref;
		explicit RefWrapper(T& r) : ref(r) {}
	};

	template <typename T>
	T& UnWrap(RefWrapper<T> Wrapper) {
		return Wrapper.ref;
	}

	template <typename T>
	T&& UnWrap(T&& Value) {
		return std::forward<T>(Value);
	}

	template <typename ReturnType, typename... TArguments>
	ReturnType Call(void* Object, uintptr_t Index, TArguments&&... Arguments) {
		using MethodType = ReturnType(__thiscall*)(void*, std::decay_t<TArguments>...);

		void* pMethod = VMT::GetVTable(Object)[Index];
		MethodType vMethod = reinterpret_cast<MethodType>(pMethod);

		return vMethod(Object, std::forward<TArguments>(Arguments)...);
	}

	template <typename ReturnType, typename... TArguments>
	ReturnType CallAddr(void* Object, uintptr_t MethodAddr, TArguments&&... Arguments) {
		using MethodType = ReturnType(__thiscall*)(void*, std::decay_t<TArguments>...);
		MethodType vMethod = reinterpret_cast<MethodType>(MethodAddr);

		return vMethod(Object, std::forward<TArguments>(Arguments)...);
	}
}