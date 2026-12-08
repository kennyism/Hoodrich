#pragma once

#include <algorithm>
#include <vector>
#include "../Util/Util.h"

class Hook {
	public:
		virtual ~Hook() = default;

		virtual void Create() = 0;
		virtual void Destroy() = 0;
};

class Hooks {
	public:
		std::vector<Hook*> m_vList;

		bool Create();
		void Destroy();

		template <typename T>
		T* Get() {
			for (Hook* pHook : this->m_vList) {
				if (T* pFound = dynamic_cast<T*>(pHook))
					return pFound;
			}

			return nullptr;
		}
};

inline Hooks g_Hooks;
