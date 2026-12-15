// Function: je_game_00685c80
// Address:  0x00685c80 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:53:17.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685c80
/*
 * Notes:
 * OnAnimationPauseCallback (BioWare_GameLogic.cpp) is a `__cdecl` animation event callback that triggers the `"pause"` animation on an entity's model player when the controller is in an eligible playback mode, falling back to setting a fallback state/duration parameter if playback fails.
 * 
 * Parameters and layout:
 * - `__cdecl` calling convention (caller cleans stack, plain `ret`): `(int nEventType, void* pEventData, CAuroraAnimStateController* pController)`. Only the third argument (`pController` at `[esp+0x10]` after `push esi`) is used.
 * - `pController+0x4` (`int m_nMode`): current animation controller mode.
 * - `pController+0x10` (`CAuroraModelPlayer* m_pModelPlayer`): polymorphic model animation player.
 * - `CAuroraModelPlayer` vtable+0x18: `virtual int PlayAnimation(const char*, float, int, int, float, int)`.
 * - `CAuroraAnimStateController` vtable+0x24: `virtual void SetStateFlag(int)`.
 * 
 * Algorithm and side effects:
 * 1. Checks if `pController->m_nMode` is `1`, `2`, or `4`. Otherwise returns immediately.
 * 2. Calls `m_pModelPlayer->PlayAnimation("pause", 1.0f, 0, 0, -1.0f, 0)`.
 * 3. If `PlayAnimation` returns `0` (failure), invokes `pController->SetStateFlag(0x40000000)`.
 * 
 * Codegen:
 * - MSVC 7.1 (`/O2`) preserves `pController` in `esi`, checks `1/2/4` with sequential `cmp` instructions, pushes the IEEE-754 float constants `1.0f` (`0x3f800000`) and `-1.0f` (`0xbf800000`) as immediates, and dispatches both virtual calls directly through their vtables.
 */

#include "je_common.h"

class CAuroraModelPlayer {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual int PlayAnimation(const char* szAnimName, float fSpeed, int nFlags, int nStartFrame, float fBlendTime, int nPriority);
};

class CAuroraAnimStateController {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void SetStateFlag(int nFlag);

    int m_nMode;
    unsigned char m_pad08[0x8];
    CAuroraModelPlayer* m_pModelPlayer;
};

void __cdecl OnAnimationPauseCallback(int nEventType, void* pEventData, CAuroraAnimStateController* pController) {
    int nMode = pController->m_nMode;
    if (nMode == 1 || nMode == 2 || nMode == 4) {
        if (!pController->m_pModelPlayer->PlayAnimation("pause", 1.0f, 0, 0, -1.0f, 0)) {
            pController->SetStateFlag(0x40000000);
        }
    }
}
