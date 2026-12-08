#pragma once
#include "../Hooks.h"

class SwapBuffer : public Hook {
    public:
        void Create() override;
        void Destroy() override;
};