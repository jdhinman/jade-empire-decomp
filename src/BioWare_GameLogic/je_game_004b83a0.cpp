// Function: je_game_004b83a0
// Address:  0x004b83a0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:11:41.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b83a0
/*
 * Notes:
 * CCombatStatCalculator::ComputeScaledRatio (0x004b83a0, 67 bytes, BioWare_GameLogic.cpp) computes a scaled floating-point ratio by dividing a current value by a base period and multiplying by the truncated integer part of a float multiplier.
 * 
 * Signature & ABI:
 * - __thiscall member function (this in ECX, 0 stack args, plain `ret`), returning a 32-bit float on the x87 FPU stack (`ST(0)`).
 * - Allocates an 8-byte stack frame (`sub esp, 0x8`) for the x87 control word (`[esp+0x2]`) and integer conversion spill slot (`[esp+0x4]`).
 * 
 * Key struct offsets:
 * - this+0x488 (m_fBasePeriod): 32-bit float divisor.
 * - this+0x48C (m_fCurrentValue): 32-bit float dividend.
 * - this+0x490 (m_fMultiplier): 32-bit float truncated toward zero via `(int32_t)` before being converted back to float.
 * 
 * Algorithm & codegen notes:
 * 1. Computes `fRatio = m_fCurrentValue / m_fBasePeriod` on x87 (`fld [ecx+0x48c]; fdiv [ecx+0x488]`).
 * 2. Truncates `m_fMultiplier` to `int32_t` via MSVC 7.1's inlined `/G7` x87 truncation sequence (`fnstcw / or ah, 0xc / fldcw / fistp / fldcw`).
 * 3. Binding the intermediate `float fMult = (float)nMult` prevents MSVC from folding `fild` + `fmulp` into `fimul DWORD PTR [esp+0x4]`, matching the exact `fild DWORD PTR [esp+0x4]; fmulp st(1), st` epilogue.
 */

#include "je_common.h"

class CCombatStatCalculator {
public:
    uint8_t m_pad00[0x488];
    float m_fBasePeriod;
    float m_fCurrentValue;
    float m_fMultiplier;

    float ComputeScaledRatio();
};

float CCombatStatCalculator::ComputeScaledRatio() {
    float fRatio = m_fCurrentValue / m_fBasePeriod;
    int32_t nMult = (int32_t)m_fMultiplier;
    float fMult = (float)nMult;
    return fRatio * fMult;
}
