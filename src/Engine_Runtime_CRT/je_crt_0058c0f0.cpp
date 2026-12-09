// Function: je_crt_0058c0f0
// Address:  0x0058c0f0 (728 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:25:21.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c0f0
/*
 * Notes:
 * CGuiScrollControl::OnScrollInput (0x0058c0f0, 728 bytes) handles continuous directional scrolling with accumulator-based step pacing and hold-to-accelerate speed ramping for a Jade Empire UI scroll/slider control.
 * 
 * Parameters & Data Layout:
 * - __thiscall on CGuiScrollControl (2 stack args, ret 0x8): arg1 (nUnused) is ignored, arg2 (nDir) encodes the scroll direction/command in {-3, -2, -1, 0, +1, +2, +3}.
 * - Control field: uint8_t m_bScrolling at this+0x16e4 (set to 1 during active scroll steps, cleared to 0 on stop/reset commands -2 and +2).
 * - Function-local static state: s_fScrollRate (0x76cca0, dynamically initialized once from g_fBaseScrollRate at 0x75b90c=2.25f via bit 0 of guard 0x76cca4), s_fScrollAccum (0x76cc9c, initialized to 0.0f), and s_nScrollSteps (0x76cc98, initialized to 0).
 * - Tuning globals: g_fBaseScrollRate (0x75b90c, 2.25f), g_fScrollAccelThreshold (0x75b910, 15.0f), g_fMaxScrollRate (0x75b914, 2.25f), and g_fScrollRateStep (0x76cc94).
 * 
 * Algorithm & Side Effects:
 * 1. Adds s_fScrollRate to s_fScrollAccum. Once s_fScrollAccum >= 1.0f, dispatches on nDir via a 7-entry jump table at 0x58c23c (add eax, 3; cmp eax, 6):
 *    - Cases +1, +3: sets m_bScrolling = 1, calls ScrollBy((int)s_fScrollAccum * 2, 0, 0) (0x58bfd0), and increments s_nScrollSteps.
 *    - Cases -3, -1: sets m_bScrolling = 1, calls ScrollBy(-(int)s_fScrollAccum * 2, 0, 0), and increments s_nScrollSteps.
 *    - Cases -2, +2: resets s_nScrollSteps = 0, s_fScrollRate = g_fBaseScrollRate, and m_bScrolling = 0.
 *    - Case 0 / out-of-range: no action.
 *    - Clears s_fScrollAccum = 0.0f.
 * 2. If (float)s_nScrollSteps >= g_fScrollAccelThreshold, resets s_nScrollSteps = 0 and, if s_fScrollRate < g_fMaxScrollRate, increments s_fScrollRate by g_fScrollRateStep.
 * 
 * Compiler & ABI Details:
 * - MSVC 7.1 /O2 emits a 0-frame function (push ecx for x87 control word / fistp temp, push ebx holding 1 for guard bit, m_bScrolling, and step increment), inline x87 float-to-int truncation (fnstcw/or ah,0xc/fldcw/fistp), and exact store ordering with s_nScrollSteps = 0 before s_fScrollRate = g_fBaseScrollRate.
 */

#include "je_common.h"

extern float g_fBaseScrollRate;
extern float g_fScrollAccelThreshold;
extern float g_fMaxScrollRate;
extern float g_fScrollRateStep;

class CGuiScrollControl {
public:
    uint8_t m_pad00[0x16e4];
    uint8_t m_bScrolling;

    void ScrollBy(int nDelta, int nParam2, int nParam3);
    void OnScrollInput(int nUnused, int nDir);
};

void CGuiScrollControl::OnScrollInput(int nUnused, int nDir) {
    static float s_fScrollRate = g_fBaseScrollRate;
    static float s_fScrollAccum = 0.0f;
    static int s_nScrollSteps = 0;

    s_fScrollAccum += s_fScrollRate;
    if (s_fScrollAccum >= 1.0f) {
        switch (nDir) {
        case 1:
        case 3:
            m_bScrolling = 1;
            ScrollBy((int)s_fScrollAccum * 2, 0, 0);
            s_nScrollSteps += 1;
            break;
        case -3:
        case -1:
            m_bScrolling = 1;
            ScrollBy(-(int)s_fScrollAccum * 2, 0, 0);
            s_nScrollSteps += 1;
            break;
        case -2:
        case 2:
            s_nScrollSteps = 0;
            s_fScrollRate = g_fBaseScrollRate;
            m_bScrolling = 0;
            break;
        }
        s_fScrollAccum = 0.0f;
    }

    if (s_nScrollSteps >= g_fScrollAccelThreshold) {
        s_nScrollSteps = 0;
        if (s_fScrollRate < g_fMaxScrollRate) {
            s_fScrollRate += g_fScrollRateStep;
        }
    }
}
