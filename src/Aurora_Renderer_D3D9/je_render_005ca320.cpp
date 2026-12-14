// Function: je_render_005ca320
// Address:  0x005ca320 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:33:46.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca320
/*
 * Notes:
 * CRenderEntryList::Allocate (0x005ca320, 155 bytes) reallocates a dynamic CExoArrayList-style array of 24-byte (0x18) POD render entries to a new capacity, preserving min(nNewSize, m_nCount) existing elements and freeing the previous backing buffer.
 * 
 * Parameters & Key Fields:
 * - this (CRenderEntryList*): 12-byte dynamic array header:
 *   - m_pElements (+0x00): Pointer to heap-allocated array of 24-byte SRenderEntry24 elements.
 *   - m_nCount (+0x04): Current number of active elements.
 *   - m_nAllocated (+0x08): Current allocated element capacity.
 * - nNewSize (int): Requested element capacity (0 frees the buffer and clears m_pElements and m_nAllocated).
 * 
 * Algorithm & Side Effects:
 * 1. Saves the existing m_pElements pointer (pOld) and computes nCopy = min(nNewSize, m_nCount).
 * 2. If nNewSize != 0, allocates nNewSize * 24 bytes via operator new[] (0x006b423f); if allocation returns NULL, restores m_pElements = pOld and returns without modifying capacity. Otherwise updates m_nAllocated = nNewSize.
 * 3. If nNewSize == 0, clears m_nAllocated and m_pElements to 0.
 * 4. Copies nCopy 24-byte elements (6 dwords per element) from pOld into m_pElements.
 * 5. If pOld is non-null, frees it via operator delete[] (0x006b423a).
 * 
 * Compiler & Codegen Notes:
 * - Computes nNewSize * 24 as ((n * 3) << 3) using lea + three add eax, eax instructions; the 24-byte struct copy is unrolled into six 32-bit mov pairs per loop iteration.
 */

#include "je_common.h"

struct SRenderEntry24 {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
};

class CRenderEntryList {
public:
    SRenderEntry24* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nNewSize);
};

void CRenderEntryList::Allocate(int nNewSize) {
    SRenderEntry24* pOld = m_pElements;
    int nCopy = (nNewSize < m_nCount) ? nNewSize : m_nCount;
    if (nNewSize != 0) {
        m_pElements = new SRenderEntry24[nNewSize];
        if (m_pElements != 0) {
            m_nAllocated = nNewSize;
        } else {
            m_pElements = pOld;
            return;
        }
    } else {
        m_nAllocated = 0;
        m_pElements = 0;
    }
    for (int i = 0; i < nCopy; i++) {
        m_pElements[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}
