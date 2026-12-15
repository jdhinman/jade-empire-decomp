// Function: je_render_004a5a00
// Address:  0x004a5a00 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:59:19.028Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5a00
/*
 * Notes:
 * Counts how many complete unsigned frame-duration intervals fit into a floating-point elapsed time value by repeated subtraction (CFrameTimer::ComputeFrameSteps, __thiscall, 1 stack argument, ret 0x4).
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CFrameTimer* renderer/animation timing object.
 * - m_nFrameDuration (offset 0x3c): Unsigned 32-bit integer step/interval duration converted to IEEE-754 single-precision float (signed fild followed by conditional fadd 4294967296.0f when bit 31 is set).
 * - fElapsed (arg1, [esp+0xc] after sub esp, 8): Elapsed floating-point time value to quantize into integer step counts.
 * 
 * Algorithm & Side Effects:
 * 1. Converts m_nFrameDuration from unsigned int to float and checks whether fElapsed < (float)m_nFrameDuration; if so, returns 0 immediately without entering the loop.
 * 2. Copies fElapsed into local fCur and initializes nCount = 0.
 * 3. Repeatedly subtracts (float)m_nFrameDuration from fCur and increments nCount while fCur >= (float)m_nFrameDuration.
 * 4. Returns the accumulated integer count nCount in EAX. Pure read-only query with no side effects on object state.
 * 
 * Compiler Codegen Notes:
 * Writing the repeated (float)m_nFrameDuration cast inline in the if, while, and subtraction expressions causes MSVC 7.1 (/G7) to CSE-hoist the unsigned-to-float conversion into [esp], copy it into a second stack slot [esp+0x4] via EDX for the loop comparison, keep the local fCur live on x87 ST(0) across iterations without spilling, emit add ecx, 1 for the counter, and pad the loop header with lea ebx, [ebx+0x0].
 */

#include "je_common.h"

class CFrameTimer {
public:
    unsigned char m_pad00[0x3c];
    unsigned int m_nFrameDuration;

    int ComputeFrameSteps(float fElapsed);
};

int CFrameTimer::ComputeFrameSteps(float fElapsed) {
    if (fElapsed < (float)m_nFrameDuration) {
        return 0;
    }

    float fCur = fElapsed;
    int nCount = 0;
    while (fCur >= (float)m_nFrameDuration) {
        fCur -= (float)m_nFrameDuration;
        ++nCount;
    }

    return nCount;
}
