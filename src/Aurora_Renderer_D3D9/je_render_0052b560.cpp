// Function: je_render_0052b560
// Address:  0x0052b560 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:46:58.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0052b560
/*
 * Notes:
 * CAuroraEffectTimer::IsActive (55 bytes, __thiscall, 0 stack parameters, plain ret) is a floating-point lifetime predicate in the Aurora D3D9 renderer subsystem that tests whether a timed visual effect or emitter is still active.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CAuroraEffectTimer*` with three consecutive 32-bit `float` timing fields:
 *   - `+0xD4` (`m_fFrameDelta`): current step / accumulated offset added to elapsed time.
 *   - `+0xD8` (`m_fElapsedTime`): elapsed duration so far.
 *   - `+0xDC` (`m_fMaxDuration`): total lifetime duration (`0.0f` indicates an infinite / persistent effect).
 * 
 * Algorithm and side effects:
 * 1. Compares `m_fMaxDuration == 0.0f`; if equal, immediately returns `1` (persistent effects never expire).
 * 2. Otherwise evaluates `m_fElapsedTime + m_fFrameDelta < m_fMaxDuration`; if strictly less, returns `1`.
 * 3. Otherwise returns `0` (`xor eax, eax`), indicating the effect has reached or exceeded its duration.
 * 
 * Edge cases and codegen notes:
 * - Pure read-only leaf predicate with no side effects, no stack frame, and no callee-saved spills.
 * - Because NaN comparisons set the x87 unordered flag (C2), a NaN `m_fMaxDuration` or sum causes the equality check to fail and the `<` check to branch to `return 0`.
 * - Under MSVC 7.1 `/O2 /G7`, `0.0f` is loaded via `fld DWORD PTR ds:<addr>` (rather than `fldz`), equality uses `fucompp; fnstsw ax; test ah, 0x44; jnp`, and the sum comparison uses `fcomp [ecx+0xdc]; fnstsw ax; test ah, 0x5; jp`.
 */

#include "je_common.h"

class CAuroraEffectTimer {
public:
    uint8_t m_pad00[0xD4];
    float m_fFrameDelta;
    float m_fElapsedTime;
    float m_fMaxDuration;

    int32_t IsActive();
};

int32_t CAuroraEffectTimer::IsActive() {
    if (m_fMaxDuration == 0.0f) {
        return 1;
    }
    if (m_fElapsedTime + m_fFrameDelta < m_fMaxDuration) {
        return 1;
    }
    return 0;
}
