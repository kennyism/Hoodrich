#pragma once

#include <string>
#include <vector>
#include <sstream>
#include <cstdint>
#include <Windows.h>

namespace Memory {
	void* GetAbsAddress(std::uintptr_t inst, std::uintptr_t instOffset = 3, std::uintptr_t instSize = 7);

	void ParseSignature(const std::string& Signature, std::vector<uint8_t>& Pattern, std::vector<bool>& Mask);
	uintptr_t ScanMemory(uintptr_t Base, size_t Size, std::vector<uint8_t>& Pattern, std::vector<bool>& Mask);
	bool GetModuleInfo(const wchar_t* Name, uintptr_t& Base, size_t& Size);
	uintptr_t FindSignature(const std::string Module, const std::string Signature);

	uintptr_t RelativeToReal(uintptr_t Address, int Offset, int InstructionSize);

	template <typename T>
	T ResolveMethod(uintptr_t Address, int Offset, int InstructionSize) {
		uintptr_t RealAddress = RelativeToReal(Address, Offset, InstructionSize);

		return reinterpret_cast<T>(RealAddress);
	}
};