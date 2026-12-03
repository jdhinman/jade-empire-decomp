// Function: je_crt_00456440
// Address:  0x00456440 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:29.599Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456440
/*
 * Notes:
 * Purpose: Updates a bounded floating-point value (such as a decay timer, gauge, or meter) by subtracting a rate-scaled delta and clamping the result to [0.0f, m_fMaxValue]. Struct offsets (ECX = this): +0x04 float m_fMaxValue (upper clamp limit), +0x08 float m_fCurrentValue (updated value), +0x10 float m_fDecayRate (decay multiplier). ABI & Codegen: Non-static __thiscall member method taking (float fDelta, int bFastStep) and cleaning 8 bytes (ret 0x8). Expressing the step scale as (bFastStep ? fDelta * 0.2f : fDelta * 0.01f) keeps fDelta loaded on ST(0) before the branch, matching fld [esp+4] / je / fmul 0.2f / jmp / fmul 0.01f. Using (fNext > 0.0f) ? fNext : 0.0f produces fcom 0.0f + test ah, 0x41 + je, and writing m_fCurrentValue = fNext before m_fCurrentValue = (fNext < m_fMaxValue) ? fNext : m_fMaxValue reproduces the exact fcom [ecx+4] / fst [ecx+8] / test ah, 0x5 / jp / fstp [ecx+8] sequence. Edge cases: NaN inputs fail fNext > 0.0f and reset fNext to 0.0f; negative m_fMaxValue causes the upper clamp to win after the lower clamp.
 */

#include "je_common.h"

struct CDecayTimer {
    uint32_t m_nReserved00;
    float m_fMaxValue;
    float m_fCurrentValue;
    uint32_t m_nReserved0C;
    float m_fDecayRate;

    void sub_00456440(float fDelta, int bFastStep);
};

void CDecayTimer::sub_00456440(float fDelta, int bFastStep) {
    float fScaledDelta = bFastStep ? (fDelta * 0.2f) : (fDelta * 0.01f);
    float fNext = m_fCurrentValue - fScaledDelta * m_fDecayRate;
    fNext = (fNext > 0.0f) ? fNext : 0.0f;
    m_fCurrentValue = fNext;
    m_fCurrentValue = (fNext < m_fMaxValue) ? fNext : m_fMaxValue;
}
