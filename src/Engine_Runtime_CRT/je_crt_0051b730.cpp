// Function: je_crt_0051b730
// Address:  0x0051b730 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:23:39.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b730
/*
 * Notes:
 * CGuiExtent::ContainsPoint (0x0051b730) performs an inclusive 2D integer hit-test checking whether a screen-space point (nX, nY) lies inside a GUI element's bounding rectangle.
 * 
 * Subsystem & Layout:
 * Part of the Aurora/Odyssey GUI layout system (adjacent to GFF EXTENT deserialization reading LEFT/TOP/WIDTH/HEIGHT at 0x0051b680 and rectangle intersection at 0x0051b6b0). CGuiExtent is a 16-byte struct with four signed 32-bit fields:
 * - +0x00 m_nLeft: horizontal origin in pixels
 * - +0x04 m_nTop: vertical origin in pixels
 * - +0x08 m_nWidth: horizontal span in pixels
 * - +0x0C m_nHeight: vertical span in pixels
 * 
 * Parameters & Return:
 * - this (ECX): const CGuiExtent* bounding box
 * - nX, nY (stack args, __thiscall, ret 0x8): signed 32-bit query coordinates
 * - Returns int32_t: 1 if inside or on any boundary edge, 0 otherwise.
 * 
 * Algorithm & Edge Cases:
 * Short-circuits in order: nX >= m_nLeft, nY >= m_nTop, nX <= m_nLeft + m_nWidth, nY <= m_nTop + m_nHeight. Boundaries are inclusive on all four sides (a zero-width/zero-height extent matches only its origin point; negative width/height extents always return 0). Signed 32-bit addition does not guard against integer overflow.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) caches m_nLeft in EDX and m_nTop in EAX across the lower- and upper-bound checks, shrink-wrapping EBX with a local push/pop around the m_nLeft + m_nWidth comparison and reusing ECX for m_nTop + m_nHeight. All four failure branches jump to a shared zero-return epilogue.
 */

#include "je_common.h"

struct CGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;

    int32_t ContainsPoint(int32_t nX, int32_t nY) const;
};

int32_t CGuiExtent::ContainsPoint(int32_t nX, int32_t nY) const {
    if (nX >= m_nLeft && nY >= m_nTop &&
        nX <= m_nLeft + m_nWidth && nY <= m_nTop + m_nHeight) {
        return 1;
    }
    return 0;
}
