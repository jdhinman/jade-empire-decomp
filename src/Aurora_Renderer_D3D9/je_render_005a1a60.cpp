// Function: je_render_005a1a60
// Address:  0x005a1a60 (262 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:43:58.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1a60
/*
 * Notes:
 * CFloatArrayList::Allocate resizes a dynamic array of 32-bit floating-point values (CExoArrayList<float> / renderer float list) to a requested capacity, preserving existing elements up to min(nSize, m_nNumUsed) and releasing the previous backing buffer.
 * 
 * Parameters & Layout:
 * - this (ECX): CFloatArrayList* with m_pElements (float* at +0x0), m_nNumUsed (int32_t at +0x4), and m_nArraySize (int32_t at +0x8).
 * - nSize ([esp+4]): int32_t target element capacity.
 * 
 * Algorithm & Side Effects:
 * 1. Saves the old buffer pointer pOldElements = m_pElements and computes nCopyCount = min(nSize, m_nNumUsed).
 * 2. If nSize != 0, allocates a new float[nSize] buffer via operator new. If allocation fails, restores m_pElements = pOldElements and returns immediately without modifying m_nArraySize or freeing the old buffer. On success, sets m_nArraySize = nSize.
 * 3. If nSize == 0, sets both m_nArraySize and m_pElements to 0.
 * 4. Copies elements 0..nCopyCount - 1 from pOldElements into m_pElements, then deletes pOldElements if non-null.
 * 
 * Codegen Details:
 * Using float* as the element type triggers MSVC 7.1's automatic 4x loop unroller on the element copy loop (generating the cmp ebp, 4 guard, trip-count shift-and-add, 4-element unrolled core, and scalar remainder loop), while evaluating pOldElements before the ternary nCopyCount matches all 94 instructions identically.
 */

class CFloatArrayList {
public:
    float* m_pElements;
    int32_t m_nNumUsed;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);
};

void CFloatArrayList::Allocate(int32_t nSize) {
    float* pOldElements = m_pElements;
    int32_t nCopyCount = (nSize < m_nNumUsed) ? nSize : m_nNumUsed;

    if (nSize != 0) {
        m_pElements = new float[nSize];
        if (m_pElements) {
            m_nArraySize = nSize;
        } else {
            m_pElements = pOldElements;
            return;
        }
    } else {
        m_nArraySize = 0;
        m_pElements = 0;
    }

    for (int32_t i = 0; i < nCopyCount; ++i) {
        m_pElements[i] = pOldElements[i];
    }

    if (pOldElements) {
        delete[] pOldElements;
    }
}
