// Function: je_render_00614af0
// Address:  0x00614af0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:18:41.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614af0
/*
 * Notes:
 * Subsystem: Aurora container template / Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp, CExoArrayList<uint32_t>::operator= instantiation).
 * 
 * Role: CExoArrayListU32::CopyFrom (assignment operator for 32-bit element dynamic arrays) clears the destination count, ensures backing buffer capacity matches the source array's element count, updates the destination count, copies all 32-bit elements element-by-element, and returns a reference to *this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): Destination CExoArrayListU32* instance (callee cleans 4 bytes via ret 0x4).
 * - other (const CExoArrayListU32&, [esp+4]): Source array to copy from.
 * - +0x00: uint32_t* m_pElements (heap-allocated 4-byte element buffer).
 * - +0x04: int m_nNum (signed active element count).
 * - +0x08: int m_nArraySize (allocated element capacity, managed by Allocate at 0x0059a2d0).
 * 
 * Algorithm & Side Effects:
 * 1. Reads nCount = other.m_nNum (+0x04).
 * 2. Resets this->m_nNum = 0 and calls Allocate(nCount) (0x0059a2d0) to grow or ensure capacity for nCount elements.
 * 3. Sets this->m_nNum = nCount.
 * 4. Loops i from 0 to nCount - 1, copying m_pElements[i] = other.m_pElements[i].
 * 5. Returns *this in EAX.
 * 
 * Edge Cases & Codegen:
 * If nCount <= 0, the copy loop is skipped (jle) after Allocate(nCount). Does not check for self-assignment (this == &other), relying on Allocate preserving existing storage when capacity is sufficient. Compiled by MSVC 7.1 with /O2 /Oy /G7: emits add eax, 1 for loop increment and reloads both m_pElements pointers each iteration due to conservative pointer aliasing.
 */

#include "je_common.h"

struct CExoArrayListU32 {
    uint32_t* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);
    CExoArrayListU32& CopyFrom(const CExoArrayListU32& other);
};

CExoArrayListU32& CExoArrayListU32::CopyFrom(const CExoArrayListU32& other) {
    int nCount = other.m_nNum;
    m_nNum = 0;
    Allocate(nCount);
    m_nNum = nCount;
    for (int i = 0; i < nCount; i++) {
        m_pElements[i] = other.m_pElements[i];
    }
    return *this;
}
