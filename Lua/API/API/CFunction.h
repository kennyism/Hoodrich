#pragma once

#include <unordered_map>
#include <memory>
#include <array>
#include "../../../SE/SE.h"
#include "../../Lua/LuaBase.h"
#include "../../../Util/Util.h"
#include "../../Lua/AutoStack.h"

// Thread-local flag to suppress original call
thread_local bool g_bSuppressOriginalCall = false;

struct CFunctionHook {
    CFunction m_pOriginal;
    CFunction m_pTarget;
    int m_iCallbackRef;
    bool m_bHooked;
    int m_iDetourIndex; // Index in the detour array

    CFunctionHook(CFunction target, CFunction original, int callbackRef, int detourIndex)
        : m_pTarget(target), m_pOriginal(original), m_iCallbackRef(callbackRef),
        m_bHooked(true), m_iDetourIndex(detourIndex) {
    }
};

// Maximum number of simultaneous hooks (can be increased if needed)
constexpr int MAX_CFUNCTION_HOOKS = 256;

// Global registry to map target functions to their hooks
inline std::unordered_map<CFunction, std::unique_ptr<CFunctionHook>> g_CFunctionHookRegistry;

// Array to store hook pointers by detour index
inline std::array<CFunctionHook*, MAX_CFUNCTION_HOOKS> g_DetourIndexToHook = {};

// Next available detour index
inline int g_iNextDetourIndex = 0;

constexpr int MAX_ARG_REFS = 32;

inline std::array<int, MAX_CFUNCTION_HOOKS> g_FreeDetourIndices = {};
inline int g_iFreeDetourCount = 0;

// Template to generate detour functions with known indices
template<int Index>
int CFunctionDetourImpl(LuaState* L) {
    CFunctionHook* pHook = g_DetourIndexToHook[Index];

    if (!pHook || !g_rClient) {
        return 0;
    }

    CLuaInterface* lua = g_rClient;

    g_bSuppressOriginalCall = false;

    int iArgCount = lua->Top();
    int iActualArgs = iArgCount;
    if (iArgCount > MAX_ARG_REFS) iArgCount = MAX_ARG_REFS;

    int argRefs[MAX_ARG_REFS];
    for (int i = 0; i < iArgCount; i++) {
        lua->Push(i + 1);
        argRefs[i] = lua->ReferenceCreate();
    }

    lua->ReferencePush(pHook->m_iCallbackRef);
    lua->Insert(1);

    int iCallResult = lua->PCall(iActualArgs, -1, 0);

    bool bSuppress = g_bSuppressOriginalCall;
    g_bSuppressOriginalCall = false;

    int iCallbackRetCount = lua->Top();

    if (iCallResult != 0) {
        // Error path: clear entire stack (error message + any leftovers)
        int iTop = lua->Top();
        if (iTop > 0) lua->Pop(iTop);

        // Re-push args in correct order for original call
        for (int i = 0; i < iArgCount; i++) {
            lua->ReferencePush(argRefs[i]);
            lua->ReferenceFree(argRefs[i]);
        }
        return pHook->m_pOriginal(L);
    }

    if (iCallbackRetCount > 0) {
        for (int i = 0; i < iArgCount; i++) {
            lua->ReferenceFree(argRefs[i]);
        }
        return iCallbackRetCount;
    }

    if (!bSuppress) {
        // Passthrough path: ensure stack is clean before re-push
        int iTop = lua->Top();
        if (iTop > 0) lua->Pop(iTop);

        for (int i = 0; i < iArgCount; i++) {
            lua->ReferencePush(argRefs[i]);
            lua->ReferenceFree(argRefs[i]);
        }
        return pHook->m_pOriginal(L);
    }

    for (int i = 0; i < iArgCount; i++) {
        lua->ReferenceFree(argRefs[i]);
    }

    return 0;
}

// Generate detour function pointers
// We'll create function pointers for indices 0-255
#define GENERATE_DETOUR_FUNC(n) \
    int CFunctionDetour##n(LuaState* L) { return CFunctionDetourImpl<n>(L); }

// Generate all detour functions (0-255)
GENERATE_DETOUR_FUNC(0) GENERATE_DETOUR_FUNC(1) GENERATE_DETOUR_FUNC(2) GENERATE_DETOUR_FUNC(3)
GENERATE_DETOUR_FUNC(4) GENERATE_DETOUR_FUNC(5) GENERATE_DETOUR_FUNC(6) GENERATE_DETOUR_FUNC(7)
GENERATE_DETOUR_FUNC(8) GENERATE_DETOUR_FUNC(9) GENERATE_DETOUR_FUNC(10) GENERATE_DETOUR_FUNC(11)
GENERATE_DETOUR_FUNC(12) GENERATE_DETOUR_FUNC(13) GENERATE_DETOUR_FUNC(14) GENERATE_DETOUR_FUNC(15)
GENERATE_DETOUR_FUNC(16) GENERATE_DETOUR_FUNC(17) GENERATE_DETOUR_FUNC(18) GENERATE_DETOUR_FUNC(19)
GENERATE_DETOUR_FUNC(20) GENERATE_DETOUR_FUNC(21) GENERATE_DETOUR_FUNC(22) GENERATE_DETOUR_FUNC(23)
GENERATE_DETOUR_FUNC(24) GENERATE_DETOUR_FUNC(25) GENERATE_DETOUR_FUNC(26) GENERATE_DETOUR_FUNC(27)
GENERATE_DETOUR_FUNC(28) GENERATE_DETOUR_FUNC(29) GENERATE_DETOUR_FUNC(30) GENERATE_DETOUR_FUNC(31)
GENERATE_DETOUR_FUNC(32) GENERATE_DETOUR_FUNC(33) GENERATE_DETOUR_FUNC(34) GENERATE_DETOUR_FUNC(35)
GENERATE_DETOUR_FUNC(36) GENERATE_DETOUR_FUNC(37) GENERATE_DETOUR_FUNC(38) GENERATE_DETOUR_FUNC(39)
GENERATE_DETOUR_FUNC(40) GENERATE_DETOUR_FUNC(41) GENERATE_DETOUR_FUNC(42) GENERATE_DETOUR_FUNC(43)
GENERATE_DETOUR_FUNC(44) GENERATE_DETOUR_FUNC(45) GENERATE_DETOUR_FUNC(46) GENERATE_DETOUR_FUNC(47)
GENERATE_DETOUR_FUNC(48) GENERATE_DETOUR_FUNC(49) GENERATE_DETOUR_FUNC(50) GENERATE_DETOUR_FUNC(51)
GENERATE_DETOUR_FUNC(52) GENERATE_DETOUR_FUNC(53) GENERATE_DETOUR_FUNC(54) GENERATE_DETOUR_FUNC(55)
GENERATE_DETOUR_FUNC(56) GENERATE_DETOUR_FUNC(57) GENERATE_DETOUR_FUNC(58) GENERATE_DETOUR_FUNC(59)
GENERATE_DETOUR_FUNC(60) GENERATE_DETOUR_FUNC(61) GENERATE_DETOUR_FUNC(62) GENERATE_DETOUR_FUNC(63)
GENERATE_DETOUR_FUNC(64) GENERATE_DETOUR_FUNC(65) GENERATE_DETOUR_FUNC(66) GENERATE_DETOUR_FUNC(67)
GENERATE_DETOUR_FUNC(68) GENERATE_DETOUR_FUNC(69) GENERATE_DETOUR_FUNC(70) GENERATE_DETOUR_FUNC(71)
GENERATE_DETOUR_FUNC(72) GENERATE_DETOUR_FUNC(73) GENERATE_DETOUR_FUNC(74) GENERATE_DETOUR_FUNC(75)
GENERATE_DETOUR_FUNC(76) GENERATE_DETOUR_FUNC(77) GENERATE_DETOUR_FUNC(78) GENERATE_DETOUR_FUNC(79)
GENERATE_DETOUR_FUNC(80) GENERATE_DETOUR_FUNC(81) GENERATE_DETOUR_FUNC(82) GENERATE_DETOUR_FUNC(83)
GENERATE_DETOUR_FUNC(84) GENERATE_DETOUR_FUNC(85) GENERATE_DETOUR_FUNC(86) GENERATE_DETOUR_FUNC(87)
GENERATE_DETOUR_FUNC(88) GENERATE_DETOUR_FUNC(89) GENERATE_DETOUR_FUNC(90) GENERATE_DETOUR_FUNC(91)
GENERATE_DETOUR_FUNC(92) GENERATE_DETOUR_FUNC(93) GENERATE_DETOUR_FUNC(94) GENERATE_DETOUR_FUNC(95)
GENERATE_DETOUR_FUNC(96) GENERATE_DETOUR_FUNC(97) GENERATE_DETOUR_FUNC(98) GENERATE_DETOUR_FUNC(99)
GENERATE_DETOUR_FUNC(100) GENERATE_DETOUR_FUNC(101) GENERATE_DETOUR_FUNC(102) GENERATE_DETOUR_FUNC(103)
GENERATE_DETOUR_FUNC(104) GENERATE_DETOUR_FUNC(105) GENERATE_DETOUR_FUNC(106) GENERATE_DETOUR_FUNC(107)
GENERATE_DETOUR_FUNC(108) GENERATE_DETOUR_FUNC(109) GENERATE_DETOUR_FUNC(110) GENERATE_DETOUR_FUNC(111)
GENERATE_DETOUR_FUNC(112) GENERATE_DETOUR_FUNC(113) GENERATE_DETOUR_FUNC(114) GENERATE_DETOUR_FUNC(115)
GENERATE_DETOUR_FUNC(116) GENERATE_DETOUR_FUNC(117) GENERATE_DETOUR_FUNC(118) GENERATE_DETOUR_FUNC(119)
GENERATE_DETOUR_FUNC(120) GENERATE_DETOUR_FUNC(121) GENERATE_DETOUR_FUNC(122) GENERATE_DETOUR_FUNC(123)
GENERATE_DETOUR_FUNC(124) GENERATE_DETOUR_FUNC(125) GENERATE_DETOUR_FUNC(126) GENERATE_DETOUR_FUNC(127)
GENERATE_DETOUR_FUNC(128) GENERATE_DETOUR_FUNC(129) GENERATE_DETOUR_FUNC(130) GENERATE_DETOUR_FUNC(131)
GENERATE_DETOUR_FUNC(132) GENERATE_DETOUR_FUNC(133) GENERATE_DETOUR_FUNC(134) GENERATE_DETOUR_FUNC(135)
GENERATE_DETOUR_FUNC(136) GENERATE_DETOUR_FUNC(137) GENERATE_DETOUR_FUNC(138) GENERATE_DETOUR_FUNC(139)
GENERATE_DETOUR_FUNC(140) GENERATE_DETOUR_FUNC(141) GENERATE_DETOUR_FUNC(142) GENERATE_DETOUR_FUNC(143)
GENERATE_DETOUR_FUNC(144) GENERATE_DETOUR_FUNC(145) GENERATE_DETOUR_FUNC(146) GENERATE_DETOUR_FUNC(147)
GENERATE_DETOUR_FUNC(148) GENERATE_DETOUR_FUNC(149) GENERATE_DETOUR_FUNC(150) GENERATE_DETOUR_FUNC(151)
GENERATE_DETOUR_FUNC(152) GENERATE_DETOUR_FUNC(153) GENERATE_DETOUR_FUNC(154) GENERATE_DETOUR_FUNC(155)
GENERATE_DETOUR_FUNC(156) GENERATE_DETOUR_FUNC(157) GENERATE_DETOUR_FUNC(158) GENERATE_DETOUR_FUNC(159)
GENERATE_DETOUR_FUNC(160) GENERATE_DETOUR_FUNC(161) GENERATE_DETOUR_FUNC(162) GENERATE_DETOUR_FUNC(163)
GENERATE_DETOUR_FUNC(164) GENERATE_DETOUR_FUNC(165) GENERATE_DETOUR_FUNC(166) GENERATE_DETOUR_FUNC(167)
GENERATE_DETOUR_FUNC(168) GENERATE_DETOUR_FUNC(169) GENERATE_DETOUR_FUNC(170) GENERATE_DETOUR_FUNC(171)
GENERATE_DETOUR_FUNC(172) GENERATE_DETOUR_FUNC(173) GENERATE_DETOUR_FUNC(174) GENERATE_DETOUR_FUNC(175)
GENERATE_DETOUR_FUNC(176) GENERATE_DETOUR_FUNC(177) GENERATE_DETOUR_FUNC(178) GENERATE_DETOUR_FUNC(179)
GENERATE_DETOUR_FUNC(180) GENERATE_DETOUR_FUNC(181) GENERATE_DETOUR_FUNC(182) GENERATE_DETOUR_FUNC(183)
GENERATE_DETOUR_FUNC(184) GENERATE_DETOUR_FUNC(185) GENERATE_DETOUR_FUNC(186) GENERATE_DETOUR_FUNC(187)
GENERATE_DETOUR_FUNC(188) GENERATE_DETOUR_FUNC(189) GENERATE_DETOUR_FUNC(190) GENERATE_DETOUR_FUNC(191)
GENERATE_DETOUR_FUNC(192) GENERATE_DETOUR_FUNC(193) GENERATE_DETOUR_FUNC(194) GENERATE_DETOUR_FUNC(195)
GENERATE_DETOUR_FUNC(196) GENERATE_DETOUR_FUNC(197) GENERATE_DETOUR_FUNC(198) GENERATE_DETOUR_FUNC(199)
GENERATE_DETOUR_FUNC(200) GENERATE_DETOUR_FUNC(201) GENERATE_DETOUR_FUNC(202) GENERATE_DETOUR_FUNC(203)
GENERATE_DETOUR_FUNC(204) GENERATE_DETOUR_FUNC(205) GENERATE_DETOUR_FUNC(206) GENERATE_DETOUR_FUNC(207)
GENERATE_DETOUR_FUNC(208) GENERATE_DETOUR_FUNC(209) GENERATE_DETOUR_FUNC(210) GENERATE_DETOUR_FUNC(211)
GENERATE_DETOUR_FUNC(212) GENERATE_DETOUR_FUNC(213) GENERATE_DETOUR_FUNC(214) GENERATE_DETOUR_FUNC(215)
GENERATE_DETOUR_FUNC(216) GENERATE_DETOUR_FUNC(217) GENERATE_DETOUR_FUNC(218) GENERATE_DETOUR_FUNC(219)
GENERATE_DETOUR_FUNC(220) GENERATE_DETOUR_FUNC(221) GENERATE_DETOUR_FUNC(222) GENERATE_DETOUR_FUNC(223)
GENERATE_DETOUR_FUNC(224) GENERATE_DETOUR_FUNC(225) GENERATE_DETOUR_FUNC(226) GENERATE_DETOUR_FUNC(227)
GENERATE_DETOUR_FUNC(228) GENERATE_DETOUR_FUNC(229) GENERATE_DETOUR_FUNC(230) GENERATE_DETOUR_FUNC(231)
GENERATE_DETOUR_FUNC(232) GENERATE_DETOUR_FUNC(233) GENERATE_DETOUR_FUNC(234) GENERATE_DETOUR_FUNC(235)
GENERATE_DETOUR_FUNC(236) GENERATE_DETOUR_FUNC(237) GENERATE_DETOUR_FUNC(238) GENERATE_DETOUR_FUNC(239)
GENERATE_DETOUR_FUNC(240) GENERATE_DETOUR_FUNC(241) GENERATE_DETOUR_FUNC(242) GENERATE_DETOUR_FUNC(243)
GENERATE_DETOUR_FUNC(244) GENERATE_DETOUR_FUNC(245) GENERATE_DETOUR_FUNC(246) GENERATE_DETOUR_FUNC(247)
GENERATE_DETOUR_FUNC(248) GENERATE_DETOUR_FUNC(249) GENERATE_DETOUR_FUNC(250) GENERATE_DETOUR_FUNC(251)
GENERATE_DETOUR_FUNC(252) GENERATE_DETOUR_FUNC(253) GENERATE_DETOUR_FUNC(254) GENERATE_DETOUR_FUNC(255)

// Array of detour function pointers
inline CFunction g_DetourFunctions[MAX_CFUNCTION_HOOKS] = {
    CFunctionDetour0, CFunctionDetour1, CFunctionDetour2, CFunctionDetour3,
    CFunctionDetour4, CFunctionDetour5, CFunctionDetour6, CFunctionDetour7,
    CFunctionDetour8, CFunctionDetour9, CFunctionDetour10, CFunctionDetour11,
    CFunctionDetour12, CFunctionDetour13, CFunctionDetour14, CFunctionDetour15,
    CFunctionDetour16, CFunctionDetour17, CFunctionDetour18, CFunctionDetour19,
    CFunctionDetour20, CFunctionDetour21, CFunctionDetour22, CFunctionDetour23,
    CFunctionDetour24, CFunctionDetour25, CFunctionDetour26, CFunctionDetour27,
    CFunctionDetour28, CFunctionDetour29, CFunctionDetour30, CFunctionDetour31,
    CFunctionDetour32, CFunctionDetour33, CFunctionDetour34, CFunctionDetour35,
    CFunctionDetour36, CFunctionDetour37, CFunctionDetour38, CFunctionDetour39,
    CFunctionDetour40, CFunctionDetour41, CFunctionDetour42, CFunctionDetour43,
    CFunctionDetour44, CFunctionDetour45, CFunctionDetour46, CFunctionDetour47,
    CFunctionDetour48, CFunctionDetour49, CFunctionDetour50, CFunctionDetour51,
    CFunctionDetour52, CFunctionDetour53, CFunctionDetour54, CFunctionDetour55,
    CFunctionDetour56, CFunctionDetour57, CFunctionDetour58, CFunctionDetour59,
    CFunctionDetour60, CFunctionDetour61, CFunctionDetour62, CFunctionDetour63,
    CFunctionDetour64, CFunctionDetour65, CFunctionDetour66, CFunctionDetour67,
    CFunctionDetour68, CFunctionDetour69, CFunctionDetour70, CFunctionDetour71,
    CFunctionDetour72, CFunctionDetour73, CFunctionDetour74, CFunctionDetour75,
    CFunctionDetour76, CFunctionDetour77, CFunctionDetour78, CFunctionDetour79,
    CFunctionDetour80, CFunctionDetour81, CFunctionDetour82, CFunctionDetour83,
    CFunctionDetour84, CFunctionDetour85, CFunctionDetour86, CFunctionDetour87,
    CFunctionDetour88, CFunctionDetour89, CFunctionDetour90, CFunctionDetour91,
    CFunctionDetour92, CFunctionDetour93, CFunctionDetour94, CFunctionDetour95,
    CFunctionDetour96, CFunctionDetour97, CFunctionDetour98, CFunctionDetour99,
    CFunctionDetour100, CFunctionDetour101, CFunctionDetour102, CFunctionDetour103,
    CFunctionDetour104, CFunctionDetour105, CFunctionDetour106, CFunctionDetour107,
    CFunctionDetour108, CFunctionDetour109, CFunctionDetour110, CFunctionDetour111,
    CFunctionDetour112, CFunctionDetour113, CFunctionDetour114, CFunctionDetour115,
    CFunctionDetour116, CFunctionDetour117, CFunctionDetour118, CFunctionDetour119,
    CFunctionDetour120, CFunctionDetour121, CFunctionDetour122, CFunctionDetour123,
    CFunctionDetour124, CFunctionDetour125, CFunctionDetour126, CFunctionDetour127,
    CFunctionDetour128, CFunctionDetour129, CFunctionDetour130, CFunctionDetour131,
    CFunctionDetour132, CFunctionDetour133, CFunctionDetour134, CFunctionDetour135,
    CFunctionDetour136, CFunctionDetour137, CFunctionDetour138, CFunctionDetour139,
    CFunctionDetour140, CFunctionDetour141, CFunctionDetour142, CFunctionDetour143,
    CFunctionDetour144, CFunctionDetour145, CFunctionDetour146, CFunctionDetour147,
    CFunctionDetour148, CFunctionDetour149, CFunctionDetour150, CFunctionDetour151,
    CFunctionDetour152, CFunctionDetour153, CFunctionDetour154, CFunctionDetour155,
    CFunctionDetour156, CFunctionDetour157, CFunctionDetour158, CFunctionDetour159,
    CFunctionDetour160, CFunctionDetour161, CFunctionDetour162, CFunctionDetour163,
    CFunctionDetour164, CFunctionDetour165, CFunctionDetour166, CFunctionDetour167,
    CFunctionDetour168, CFunctionDetour169, CFunctionDetour170, CFunctionDetour171,
    CFunctionDetour172, CFunctionDetour173, CFunctionDetour174, CFunctionDetour175,
    CFunctionDetour176, CFunctionDetour177, CFunctionDetour178, CFunctionDetour179,
    CFunctionDetour180, CFunctionDetour181, CFunctionDetour182, CFunctionDetour183,
    CFunctionDetour184, CFunctionDetour185, CFunctionDetour186, CFunctionDetour187,
    CFunctionDetour188, CFunctionDetour189, CFunctionDetour190, CFunctionDetour191,
    CFunctionDetour192, CFunctionDetour193, CFunctionDetour194, CFunctionDetour195,
    CFunctionDetour196, CFunctionDetour197, CFunctionDetour198, CFunctionDetour199,
    CFunctionDetour200, CFunctionDetour201, CFunctionDetour202, CFunctionDetour203,
    CFunctionDetour204, CFunctionDetour205, CFunctionDetour206, CFunctionDetour207,
    CFunctionDetour208, CFunctionDetour209, CFunctionDetour210, CFunctionDetour211,
    CFunctionDetour212, CFunctionDetour213, CFunctionDetour214, CFunctionDetour215,
    CFunctionDetour216, CFunctionDetour217, CFunctionDetour218, CFunctionDetour219,
    CFunctionDetour220, CFunctionDetour221, CFunctionDetour222, CFunctionDetour223,
    CFunctionDetour224, CFunctionDetour225, CFunctionDetour226, CFunctionDetour227,
    CFunctionDetour228, CFunctionDetour229, CFunctionDetour230, CFunctionDetour231,
    CFunctionDetour232, CFunctionDetour233, CFunctionDetour234, CFunctionDetour235,
    CFunctionDetour236, CFunctionDetour237, CFunctionDetour238, CFunctionDetour239,
    CFunctionDetour240, CFunctionDetour241, CFunctionDetour242, CFunctionDetour243,
    CFunctionDetour244, CFunctionDetour245, CFunctionDetour246, CFunctionDetour247,
    CFunctionDetour248, CFunctionDetour249, CFunctionDetour250, CFunctionDetour251,
    CFunctionDetour252, CFunctionDetour253, CFunctionDetour254, CFunctionDetour255
};

class CFunctionHookSystem {
public:
    // Hook a C function
    CFunction Hook(CLuaInterface* L, CFunction target, int callbackRef) {
        if (!target || !L) return nullptr;

        auto it = g_CFunctionHookRegistry.find(target);
        if (it != g_CFunctionHookRegistry.end()) {
            if (callbackRef > 0) {
                L->ReferenceFree(callbackRef);
            }
            return it->second->m_pOriginal;
        }

        int iDetourIndex;
        if (g_iFreeDetourCount > 0) {
            iDetourIndex = g_FreeDetourIndices[--g_iFreeDetourCount];
        }
        else if (g_iNextDetourIndex < MAX_CFUNCTION_HOOKS) {
            iDetourIndex = g_iNextDetourIndex++;
        }
        else {
            return nullptr;
        }

        CFunction pDetour = g_DetourFunctions[iDetourIndex];

        // Create hook entry
        auto pHook = std::make_unique<CFunctionHook>(target, target, callbackRef, iDetourIndex);
        CFunction original = target;

        // Create hook with MinHook
        MH_STATUS status = MH_CreateHook(
            reinterpret_cast<void*>(target),
            reinterpret_cast<void*>(pDetour),
            reinterpret_cast<void**>(&original)
        );

        if (status != MH_OK) {
            if (g_iFreeDetourCount < MAX_CFUNCTION_HOOKS) {
                g_FreeDetourIndices[g_iFreeDetourCount++] = iDetourIndex;
            }
            return nullptr;
        }

        // Enable the hook
        MH_EnableHook(reinterpret_cast<void*>(target));

        // Store original in hook
        pHook->m_pOriginal = original;

        // Store hook pointer in detour index array
        g_DetourIndexToHook[iDetourIndex] = pHook.get();

        // Store hook in registry
        g_CFunctionHookRegistry[target] = std::move(pHook);

        return original;
    }

    // Unhook a C function
    bool Unhook(CFunction target) {
        if (!target) return false;

        auto it = g_CFunctionHookRegistry.find(target);
        if (it == g_CFunctionHookRegistry.end()) {
            return false; // Not hooked
        }

        CFunctionHook* pHook = it->second.get();

        g_DetourIndexToHook[pHook->m_iDetourIndex] = nullptr;

        if (g_iFreeDetourCount < MAX_CFUNCTION_HOOKS) {
            g_FreeDetourIndices[g_iFreeDetourCount++] = pHook->m_iDetourIndex;
        }

        MH_DisableHook(reinterpret_cast<void*>(target));
        MH_RemoveHook(reinterpret_cast<void*>(target));

        if (g_rClient && pHook->m_iCallbackRef > 0) {
            g_rClient->ReferenceFree(pHook->m_iCallbackRef);
        }

        g_CFunctionHookRegistry.erase(it);

        return true;
    }

    // Unhook all C functions
};

inline CFunctionHookSystem g_CFunctionHooks;

void UnhookAll() {
    // Create a copy of the registry keys since we'll be modifying the map
    std::vector<CFunction> targets;
    targets.reserve(g_CFunctionHookRegistry.size());

    for (const auto& pair : g_CFunctionHookRegistry) {
        targets.push_back(pair.first);
    }

    // Unhook each function
    for (CFunction target : targets) {
        g_CFunctionHooks.Unhook(target);
    }

    // Reset detour index counter
    g_iNextDetourIndex = 0;
}
