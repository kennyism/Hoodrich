#pragma once
#include "../Hooks.h"

class LuaInterface : public Hook {
	public:
		void Create();
		void Destroy();
};