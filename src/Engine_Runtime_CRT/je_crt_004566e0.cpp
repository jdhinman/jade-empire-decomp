// Function: je_crt_004566e0
// Address:  0x004566e0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:43:32.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004566e0
/*
 * Notes:
 * CStatMeter::SetMaxValue is a __thiscall numeric-bar/stat-meter setter in Engine_Runtime_CRT.cpp (70 bytes, VA 0x004566e0, taking int32_t nMaxValue with ret 0x4). It converts the integer maximum into a non-negative floating-point bound and recomputes the normalized current-to-maximum ratio without risking division by zero.
 * 
 * Struct layout and parameters:
 * - m_fCurrentValue (+0x04): float numerator representing the current meter value.
 * - m_fMaxValue (+0x0c): float denominator storing the clamped maximum (>= 0.0f).
 * - m_fNormalizedRatio (+0x10): float ratio computed as `m_fCurrentValue / m_fMaxValue` when `m_fMaxValue != 0.0f`, or `0.0f` when `m_fMaxValue == 0.0f`.
 * - nMaxValue (stack arg +0x4): signed 32-bit integer loaded onto the x87 stack via `fild DWORD PTR [esp+0x4]`.
 * 
 * Execution flow & MSVC 7.1 (/O2) x87 codegen:
 * - Clamps `fMax` with `if (!(fMax > 0.0f)) fMax = 0.0f;` (matching the exact `fcom 0.0f; fnstsw ax; test ah, 0x41; je` sequence; `fMax <= 0.0f` would instead emit `jp`).
 * - Stores `m_fMaxValue` with non-popping `fst` to keep `fMax` on ST(0) for both the `fucompp` zero check (`test ah, 0x44; jnp`) and the `fdiv st, st(1)` division, popping ST(0) on both exit paths.
 */

#include "je_common.h"

class CStatMeter {
public:
    uint32_t m_nFlags;
    float m_fCurrentValue;
    float m_fMinValue;
    float m_fMaxValue;
    float m_fNormalizedRatio;

    void SetMaxValue(int32_t nMaxValue);
};

void CStatMeter::SetMaxValue(int32_t nMaxValue) {
    float fMax = (float)nMaxValue;
    if (!(fMax > 0.0f)) {
        fMax = 0.0f;
    }
    m_fMaxValue = fMax;

    if (m_fMaxValue != 0.0f) {
        m_fNormalizedRatio = m_fCurrentValue / m_fMaxValue;
    } else {
        m_fNormalizedRatio = 0.0f;
    }
}
