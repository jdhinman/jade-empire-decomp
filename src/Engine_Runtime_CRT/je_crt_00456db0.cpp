// Function: je_crt_00456db0
// Address:  0x00456db0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:20.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456db0
/*
 * Notes:
 * CGuiControlBounds::SyncDimensions (0x00456db0, 19 bytes) copies two 32-bit layout dimension fields from offsets +0x24 and +0x28 into cached fields at offsets +0xb0 and +0xb8.
 * 
 * Parameters & Key Fields:
 * - this (CGuiControlBounds*): GUI control object with:
 *   - m_nWidth (+0x24, int) and m_nHeight (+0x28, int): Current control dimensions.
 *   - m_nCachedWidth (+0xb0, int) and m_nCachedHeight (+0xb8, int): Cached dimension fields updated by this method.
 * 
 * Algorithm & Side Effects:
 * 1. Reads m_nWidth into eax and m_nHeight into edx, then writes them to m_nCachedWidth (+0xb0) and m_nCachedHeight (+0xb8).
 * 2. Leaf setter with no other side effects.
 * 
 * Compiler & Codegen Notes:
 * - Schedules both loads before both stores (eax/edx) in 5 instructions with zero stack frame and no callee-saved registers.
 */

#include "je_common.h"

class CGuiControlBounds {
public:
    unsigned char m_pad00[0x24];
    int m_nWidth;
    int m_nHeight;
    unsigned char m_pad2C[0x84];
    int m_nCachedWidth;
    int m_nUnusedB4;
    int m_nCachedHeight;

    void SyncDimensions();
};

void CGuiControlBounds::SyncDimensions() {
    m_nCachedWidth = m_nWidth;
    m_nCachedHeight = m_nHeight;
}
