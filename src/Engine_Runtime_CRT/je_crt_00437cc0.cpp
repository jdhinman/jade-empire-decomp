// Function: je_crt_00437cc0
// Address:  0x00437cc0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:43:21.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437cc0
/*
 * Notes:
 * CAlignmentRules::GetAlignmentTier(int nAlignmentValue) classifies a signed integer alignment/magnitude value into three discrete tiers (0, 1, or 2) based on two threshold fields in the rules object, called by UI logic at 0x0043da60.
 * 
 * Struct layout and parameters:
 * - this (ECX): CAlignmentRules (or rules manager) instance.
 *   - +0x90 (int m_nLowThreshold): upper bound (exclusive) for tier 0 and lower bound (inclusive) for tier 1.
 *   - +0x94 (int m_nHighThreshold): upper bound (exclusive) for tier 1.
 * - nAlignmentValue ([esp+0x4]): signed integer value whose absolute magnitude is classified.
 * 
 * Algorithm and edge cases:
 * Computes nAbsValue = abs(nAlignmentValue):
 * - Returns 0 if 0 < nAbsValue < m_nLowThreshold.
 * - Returns 1 if m_nLowThreshold <= nAbsValue < m_nHighThreshold.
 * - Returns 2 otherwise (including nAbsValue >= m_nHighThreshold and the boundary case nAlignmentValue == 0 when m_nLowThreshold > 0).
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2 /Oi) lowers abs(int) to the branchless cdq; xor eax, edx; sub eax, edx idiom. It threads the jge from the first m_nLowThreshold check straight into the m_nHighThreshold check, avoiding a duplicate comparison on the nAbsValue >= m_nLowThreshold path, and loads mov eax, 1 before jl to share the final ret 4.
 */

#include "je_common.h"
#include <stdlib.h>

class CAlignmentRules {
public:
    uint8_t m_pad00[0x90];
    int m_nLowThreshold;   // +0x90
    int m_nHighThreshold;  // +0x94

    int GetAlignmentTier(int nAlignmentValue);
};

int CAlignmentRules::GetAlignmentTier(int nAlignmentValue) {
    int nAbsValue = abs(nAlignmentValue);
    if (nAbsValue > 0 && nAbsValue < m_nLowThreshold) {
        return 0;
    }
    if (nAbsValue >= m_nLowThreshold && nAbsValue < m_nHighThreshold) {
        return 1;
    }
    return 2;
}
