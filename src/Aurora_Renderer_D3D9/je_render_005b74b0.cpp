// Function: je_render_005b74b0
// Address:  0x005b74b0 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:09:04.171Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b74b0
/*
 * Notes:
 * CFloatArray::Resize(int32_t nNewCount) (0x005b74b0, 235 bytes) is the dynamic array resizing method for a renderer float array container (adjacent to the uint16_t specialization at 0x005b7450) in Aurora_Renderer_D3D9.cpp.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CFloatArray instance.
 *   - +0x00 (float* m_pElements): heap-allocated element buffer (or null when empty).
 *   - +0x04 (int32_t m_nCount): current element count.
 * - nNewCount (stack +0x4, int32_t): requested new array length.
 * 
 * Algorithm & Side Effects:
 * 1. Saves the old buffer pointer pOldElements and computes nCopyCount = min(nNewCount, m_nCount).
 * 2. Updates m_nCount = nNewCount and allocates a new float[nNewCount] buffer via operator new (0x006b27aa) if nNewCount != 0, otherwise clears m_pElements to null.
 * 3. Copies elements 0..nCopyCount-1 from pOldElements into m_pElements.
 * 4. Releases pOldElements via operator delete (0x006b2306) if non-null.
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7 (Pentium 4 tuning). Notably, MSVC 7.1 /G7 automatically 4x-unrolls simple scalar float* copy loops (while leaving uint16_t*, uint32_t*, and int32_t* specializations unrolled at 1x), generating the cmp ebp,4 guard, ((ebp-4)>>2)+1 trip count, 16-byte loop alignment lea esp,[esp+0], integer-register copies for float elements, and scalar remainder tail loop directly from a plain for (i = 0; i < nCopyCount; ++i) loop.
 */

class CFloatArray {
public:
    float*  m_pElements;
    int32_t m_nCount;

    void Resize(int32_t nNewCount);
};

void CFloatArray::Resize(int32_t nNewCount) {
    float* pOldElements = m_pElements;
    int32_t nCopyCount = (nNewCount < m_nCount) ? nNewCount : m_nCount;

    m_nCount = nNewCount;
    if (nNewCount != 0) {
        m_pElements = new float[nNewCount];
    } else {
        m_pElements = 0;
    }

    for (int32_t i = 0; i < nCopyCount; ++i) {
        m_pElements[i] = pOldElements[i];
    }

    if (pOldElements != 0) {
        delete[] pOldElements;
    }
}
