// Function: je_game_00456290
// Address:  0x00456290 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:13:21.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00456290
/*
 * Notes:
 * CStatPool::SetClampedValue is a BioWare game-logic setter in BioWare_GameLogic.cpp that clamps a floating-point pool value (such as health, chi, focus, or gauge progress) into the closed interval `[0.0f, m_fMaxValue]` and stores it in `m_fCurrentValue`.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 1 stack parameter `float fValue`, callee cleans 4 bytes via `ret 0x4`).
 * - `CStatPool`: stores upper bound `m_fMaxValue` at offset `+0x04` and current value `m_fCurrentValue` at offset `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Evaluates `(fValue > 0.0f) ? fValue : 0.0f` on the x87 FPU (`fcomp 0.0f; fnstsw ax; test ah, 0x41; jne`) and stores the lower-clamped result into `m_fCurrentValue` while retaining it on `ST(0)` (`fst`).
 * 2. Compares `ST(0)` against `m_fMaxValue` (`fcom [ecx+0x4]; fnstsw ax; test ah, 0x5; jp`).
 * 3. If `m_fCurrentValue < m_fMaxValue`, stores and pops `ST(0)` via `fstp [ecx+0x8]` and returns; otherwise discards `ST(0)` (`fstp st(0)`) and copies the 32-bit bits of `m_fMaxValue` directly into `m_fCurrentValue` via `eax`.
 * 
 * Edge Cases & Codegen:
 * - NaN inputs compare false for `fValue > 0.0f` and fall back to `0.0f`; if `m_fMaxValue < 0.0f`, `m_fCurrentValue` is clamped to `m_fMaxValue`.
 * - Writing two sequential ternary assignments to `m_fCurrentValue` makes MSVC 7.1 `/O2` emit the intermediate `fst [ecx+0x8]` alongside `fcom [ecx+0x4]`, matching both x87 stack cleanup paths (`fstp [ecx+8]` vs `fstp st(0)` + integer register copy).
 */

#include "je_common.h"

struct CStatPool {
    uint32_t m_pad00;
    float m_fMaxValue;
    float m_fCurrentValue;

    void SetClampedValue(float fValue);
};

void CStatPool::SetClampedValue(float fValue) {
    m_fCurrentValue = (fValue > 0.0f) ? fValue : 0.0f;
    m_fCurrentValue = (m_fCurrentValue < m_fMaxValue) ? m_fCurrentValue : m_fMaxValue;
}
