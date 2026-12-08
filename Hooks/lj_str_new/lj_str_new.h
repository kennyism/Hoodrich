#pragma once
#include "../Hooks.h"

class LJStrNew : public Hook {
	public:
		void Create();
		void Destroy();
};