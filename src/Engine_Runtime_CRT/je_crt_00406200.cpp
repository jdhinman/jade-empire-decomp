// Function: je_crt_00406200
// Address:  0x00406200 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:56:05.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406200
/*
 * Notes:
 * Role & Subsystem:
 * `CAnimHost::TriggerDefaultBlend` (VA 0x00406200, 37 bytes) in `Engine_Runtime_CRT.cpp`. Null-safe virtual dispatch helper invoked by `je_crt_00407ba0` to trigger a default 6-argument playback/blend request on an animation or effect controller interface via vtable slot 6 (`+0x18`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CAnimHost*`): Owning host object (unused by this wrapper).
 * - `pController` (`[esp+0x4]`, `CAnimController*`): Nullable target controller interface.
 * - `CAnimController` vtable slot 6 (`+0x18`, `PlayDefaultBlend`): Virtual `__thiscall` method taking 6 32-bit arguments (24 bytes, callee-cleaned): `(0, 1.0f, 0x1000, 0, -1.0f, 0)`.
 * 
 * Algorithm & Side Effects:
 * - Tests `pController != NULL`. If null, returns immediately (`ret 0x4`) with no side effects.
 * - Otherwise loads the vtable pointer from `[pController]` and dispatches `pController->PlayDefaultBlend(0, 1.0f, 0x1000, 0, -1.0f, 0)`, where `0x3f800000` is IEEE-754 `1.0f`, `0xbf800000` is `-1.0f`, and `0x1000` (4096) is a playback/blend flag mask.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 4 bytes).
 * - Passing float literals `1.0f` and `-1.0f` directly as arguments causes MSVC 7.1 to push their raw IEEE-754 immediate encodings (`0x3f800000` and `0xbf800000`) directly onto the stack without touching the x87 FPU, matching all 12 instructions identically.
 */

#include "je_common.h"

class CAnimController {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void PlayDefaultBlend(
        uint32_t nAnimId,
        float fSpeed,
        uint32_t nFlags,
        uint32_t nPriority,
        float fBlendTime,
        uint32_t nReserved
    );
};

class CAnimHost {
public:
    void TriggerDefaultBlend(CAnimController* pController);
};

void CAnimHost::TriggerDefaultBlend(CAnimController* pController) {
    if (pController) {
        pController->PlayDefaultBlend(0, 1.0f, 0x1000, 0, -1.0f, 0);
    }
}
