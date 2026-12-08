#pragma once
#include "../Hooks.h"

class MakeLuaNULLEntity : public Hook {
	public:
		void Create();
		void Destroy();
};