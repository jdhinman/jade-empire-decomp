// Function: je_game_006822c0
// Address:  0x006822c0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:56:48.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006822c0
/*
 * Notes:
 * Role & Subsystem: Member function of the singleton game-logic statistics tracker in BioWare_GameLogic.cpp, invoked by the entity-resolution handler whenever a scored event yields a signed point delta.
 * 
 * Parameters & Struct Layout: Uses standard __thiscall (instance pointer in ECX, single 32-bit signed int nDelta on stack, callee cleans 4 bytes via ret 0x4). Mutates four 32-bit integer fields on the tracker object: m_nPositiveTotal (+0x20E78), m_nNegativeTotal (+0x20E7C), m_nPositiveCount (+0x2ABB8), and m_nNegativeCount (+0x2ABBC).
 * 
 * Algorithm & Side Effects: Categorizes nDelta by sign. If nDelta > 0, adds nDelta to m_nPositiveTotal and increments m_nPositiveCount. If nDelta < 0, subtracts nDelta from m_nNegativeTotal (accumulating its positive magnitude) and increments m_nNegativeCount. If nDelta == 0, leaves both totals unchanged while still incrementing m_nPositiveCount.
 * 
 * Edge Cases & Invariants: Zero deltas are explicitly counted in m_nPositiveCount rather than ignored, so m_nPositiveCount tracks all non-negative events. No clamping or overflow protection is performed; subtracting INT_MIN wraps in 32-bit two's complement.
 * 
 * Compiler Codegen: Under MSVC 7.1 (/O2 /G7), a single test eax, eax sets flags shared by both jle (to the non-positive path) and jge (jumping back on zero). Pentium 4 tuning emits add [ecx+disp32], 1 instead of inc, and the optimizer tail-merges the zero-delta count increment and ret 0x4 directly into the positive branch's epilogue.
 */

#include "je_common.h"

class CCombatStatTracker {
public:
    unsigned char m_pad00[0x20E78];
    int m_nPositiveTotal;   // +0x20E78
    int m_nNegativeTotal;   // +0x20E7C
    unsigned char m_pad20E80[0x9D38];
    int m_nPositiveCount;   // +0x2ABB8
    int m_nNegativeCount;   // +0x2ABBC

    void RecordScoreDelta(int nDelta);
};

void CCombatStatTracker::RecordScoreDelta(int nDelta) {
    if (nDelta > 0) {
        m_nPositiveTotal += nDelta;
        m_nPositiveCount++;
    } else if (nDelta < 0) {
        m_nNegativeTotal -= nDelta;
        m_nNegativeCount++;
    } else {
        m_nPositiveCount++;
    }
}
