#pragma once
#include "../Hooks.h"

class LuaError : public Hook {
	public:
		void Create();
		void Destroy();
};