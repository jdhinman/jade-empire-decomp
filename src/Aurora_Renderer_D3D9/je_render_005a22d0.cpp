// Function: je_render_005a22d0
// Address:  0x005a22d0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:50:51.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a22d0
/*
 * Notes:
 * Resizes a dynamic array of 32-byte renderer entry structures in CRenderEntryArray::Allocate, preserving up to min(nSize, m_nCount) existing elements and freeing the previous backing buffer.
 * 
 * Parameters & Struct Layout:
 * - this (CRenderEntryArray* in ECX): SRenderEntry32* m_pElements (+0x0), int m_nCount (+0x4), int m_nAllocated (+0x8).
 * - SRenderEntry32: 32-byte (8 dword) plain structure copied via rep movsd.
 * - nSize (int): requested element capacity (callee-clean ret 0x4).
 * 
 * Algorithm & Side Effects:
 * - Saves pOld = m_pElements and computes nCopyCount = (nSize < m_nCount) ? nSize : m_nCount.
 * - If nSize != 0, allocates new SRenderEntry32[nSize]; on allocation failure, restores m_pElements = pOld and returns immediately without modifying m_nAllocated or freeing pOld. On success, updates m_nAllocated = nSize.
 * - If nSize == 0, clears m_nAllocated = 0 and m_pElements = NULL.
 * - Copies nCopyCount elements from pOld to m_pElements and frees pOld via delete[] if non-null.
 * 
 * Compiler Codegen:
 * - Checking if (m_pElements != NULL) before the failure else-branch emits je to the restore-and-return block, and MSVC 7.1 (/O2 /G7) emits an inline 8-dword rep movsd loop with sub edx, 1 for the element copy.
 */

#include "je_common.h"

struct SRenderEntry32 {
    uint32_t m_aData[8];
};

class CRenderEntryArray {
public:
    SRenderEntry32* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);
};

void CRenderEntryArray::Allocate(int nSize) {
    SRenderEntry32* pOld = m_pElements;
    int nCopyCount = (nSize < m_nCount) ? nSize : m_nCount;
    if (nSize != 0) {
        m_pElements = new SRenderEntry32[nSize];
        if (m_pElements != NULL) {
            m_nAllocated = nSize;
        } else {
            m_pElements = pOld;
            return;
        }
    } else {
        m_nAllocated = 0;
        m_pElements = NULL;
    }

    for (int i = 0; i < nCopyCount; i++) {
        m_pElements[i] = pOld[i];
    }

    if (pOld != NULL) {
        delete[] pOld;
    }
}
