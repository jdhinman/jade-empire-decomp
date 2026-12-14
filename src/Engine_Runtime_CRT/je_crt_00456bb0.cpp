// Function: je_crt_00456bb0
// Address:  0x00456bb0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:35:09.036Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456bb0
/*
 * Notes:
 * Role & Subsystem: Default constructor for a 28-byte Aurora AI/gameplay navigation query state struct (modeled as CNavigationQueryState in Engine_Runtime_CRT.cpp), invoked by AI and gameplay initialization routines at 0x00401e70 and 0x004d2390.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, returns this in EAX, 0 stack arguments).
 * - +0x00 (4 B): m_nFlags (uint32_t) — initialized to 0.
 * - +0x04 (2 B): m_nSubState (uint16_t) — initialized to 0 (2-byte padding at +0x06 untouched).
 * - +0x08 (4 B): m_nCurrentIndex (int) — initialized to -1 (invalid sentinel).
 * - +0x0C..+0x17 (12 B): m_aNodes (CPathNodeList: m_pElements, m_nCount, m_nCapacity) — zero-initialized by embedded member constructor.
 * - +0x18 (4 B): m_nTargetIndex (int) — initialized to -1 (invalid sentinel).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs the embedded 12-byte dynamic list member at +0x0C..+0x14 by zeroing all three DWORD fields.
 * 2. Zeroes m_nFlags (+0x00) and m_nSubState (+0x04).
 * 3. Sets m_nCurrentIndex (+0x08) and m_nTargetIndex (+0x18) to -1 (0xFFFFFFFF), then returns this in EAX.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Leaf constructor with zero stack frame and zero callee-saved registers.
 * - MSVC 7.1 (/O2) reuses ECX=0 across all five zero stores (using 16-bit cx for +0x04), then flips ECX to -1 via or ecx, 0xffffffff for both sentinel stores.
 */

#include "je_common.h"

struct CPathNodeList {
    void* m_pElements;
    int m_nCount;
    int m_nCapacity;

    CPathNodeList() : m_pElements(0), m_nCount(0), m_nCapacity(0) {}
};

class CNavigationQueryState {
public:
    uint32_t m_nFlags;
    uint16_t m_nSubState;
    uint16_t m_pad06;
    int m_nCurrentIndex;
    CPathNodeList m_aNodes;
    int m_nTargetIndex;

    CNavigationQueryState();
};

CNavigationQueryState::CNavigationQueryState() {
    m_nFlags = 0;
    m_nSubState = 0;
    m_nCurrentIndex = -1;
    m_nTargetIndex = -1;
}
