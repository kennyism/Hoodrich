#pragma once
#include "../../Util/Util.h"

class ClientModeShared {
    public:
       VPROXY(ShouldDrawLocalPlayer, 14, bool, (void))
       VPROXY(ShouldDrawParticles, 15, bool, (void))
       VPROXY(ShouldDrawFog, 16, bool, (void))
       VPROXY(PostRender, 29, void, (void))
       VPROXY(GetServerName, 36, wchar_t*, (void))
};