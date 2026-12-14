// Function: je_game_004b8280
// Address:  0x004b8280 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:07:49.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8280
/*
 * Notes:
 * Role & Subsystem:
 * `CNWSCreature::ClearSpecialAnimState` (VA 0x004b8280, 38 bytes) in `BioWare_GameLogic.cpp`. Clears bit `0x10` in the creature's state flags (`+0x4`) and resets its embedded animation subcomponent (`+0x528`) via `ResetAnimBlend` (`0x00405be0`) whenever an active visual/effect handle is present at offset `+0x7d4`.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CNWSCreature*`): Target creature/game object.
 * - `this + 0x004` (`m_nStateFlags`, `uint32_t`): Bitfield where flag bit `0x10` is cleared (`and [ecx+0x4], 0xffffffef`).
 * - `this + 0x528` (`m_animComponent`, `CAnimSubComponent`): Embedded animation/blend subobject passed as `this` (`add ecx, 0x528`) to `0x00405be0`.
 * - `this + 0x7d4` (`m_nActiveVisualHandle`, `uint32_t`): Guard value; function is a no-op if `0`.
 * 
 * Algorithm & Side Effects:
 * - Checks `m_nActiveVisualHandle != 0`. If zero, returns immediately with no side effects.
 * - Otherwise clears bit 4 (`~0x10`) of `m_nStateFlags` and invokes `m_animComponent.ResetAnimBlend(0, 1.0f, 0, 0, 0)` (`0x00405be0`, `__thiscall`, callee cleans 20 bytes), passing IEEE-754 `1.0f` (`0x3f800000`) as the second argument.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, 0 stack args).
 * - Passing float literal `1.0f` pushes immediate `0x3f800000` directly onto the stack, and calling a method on the embedded member at `+0x528` emits `add ecx, 0x528; call 0x405be0`, matching all 11 instructions identically.
 */

#include "je_common.h"

class CAnimSubComponent {
public:
    uint32_t m_nReserved;

    void ResetAnimBlend(uint32_t nAnimId, float fWeight, uint32_t nFlags, uint32_t nPriority, uint32_t nMode);
};

class CNWSCreature {
public:
    uint32_t m_nObjectHeader;
    uint32_t m_nStateFlags;
    uint8_t m_pad08[0x520];
    CAnimSubComponent m_animComponent;
    uint8_t m_pad52c[0x2a8];
    uint32_t m_nActiveVisualHandle;

    void ClearSpecialAnimState();
};

void CNWSCreature::ClearSpecialAnimState() {
    if (m_nActiveVisualHandle != 0) {
        m_nStateFlags &= ~0x10;
        m_animComponent.ResetAnimBlend(0, 1.0f, 0, 0, 0);
    }
}
