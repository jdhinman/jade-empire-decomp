// Function: je_game_0041f830
// Address:  0x0041f830 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:17.309Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f830
/*
 * Notes:
 * CCameraMotionState::ResetCounters (0x0041f830, 18 bytes) clears three 32-bit state/counter fields on a camera motion controller instance to zero.
 * 
 * Parameters & Key Fields:
 * - this (CCameraMotionState*): Camera motion controller object with:
 *   - m_nState50 (+0x50, int): Cleared to 0.
 *   - m_nState94 (+0x94, int): Cleared to 0.
 *   - m_nState98 (+0x98, int): Cleared to 0.
 * 
 * Algorithm & Side Effects:
 * 1. Zeroes eax via xor eax, eax and writes 0 to offsets +0x50, +0x94, and +0x98.
 * 2. Returns void with no side effects outside the instance fields.
 * 
 * Compiler & Codegen Notes:
 * - Leaf __thiscall function with zero stack frame and no callee-saved registers; reuses eax=0 across all three stores for minimal code size (18 bytes).
 */

#include "je_common.h"

class CCameraMotionState {
public:
    unsigned char m_pad00[0x50];
    int m_nState50;
    unsigned char m_pad54[0x40];
    int m_nState94;
    int m_nState98;

    void ResetCounters();
};

void CCameraMotionState::ResetCounters() {
    m_nState50 = 0;
    m_nState94 = 0;
    m_nState98 = 0;
}
