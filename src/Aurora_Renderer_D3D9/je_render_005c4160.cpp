// Function: je_render_005c4160
// Address:  0x005c4160 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:55:20.285Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c4160
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Generic Byte Dynamic Array Allocation (Aurora_Renderer_D3D9.cpp).
 * Role: CByteArrayList::Allocate(int nNewSize) reallocates the backing byte buffer of a CExoArrayList<unsigned char> container to nNewSize bytes, preserving existing elements up to min(m_nNum, nNewSize) and releasing the previous buffer.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CByteArrayList* (CExoArrayList<unsigned char> layout):
 *   - +0x00: unsigned char* m_pData (heap-allocated byte buffer).
 *   - +0x04: int m_nNum (current active element count).
 *   - +0x08: int m_nArraySize (current allocated byte capacity).
 * - nNewSize (int): requested new capacity in bytes (0 frees the buffer).
 * 
 * Algorithm & Side Effects:
 * 1. Saves pOldData = m_pData and computes nCopyCount = (nNewSize < m_nNum) ? nNewSize : m_nNum.
 * 2. If nNewSize != 0, allocates nNewSize bytes via malloc (0x6b27aa). If allocation fails (returns NULL), restores m_pData = pOldData and returns immediately without modifying m_nArraySize or freeing the old buffer.
 * 3. If nNewSize == 0, clears m_nArraySize = 0 and m_pData = NULL.
 * 4. Copies nCopyCount bytes one-by-one from pOldData into m_pData, then frees pOldData via free (0x6b2306) if non-NULL.
 * 
 * Edge Cases & Modding Notes:
 * - OOM-safe: preserves the old array intact on allocation failure.
 * - Note that shrinking below m_nNum does not clamp m_nNum itself (callers must update m_nNum if shrinking).
 * - Compiler codegen: computing nCopyCount via the ternary `(nNewSize < m_nNum) ? nNewSize : m_nNum` allocates nCopyCount to EBX and nNewSize to EDI, matching all 49 instructions verbatim.
 */

extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* ptr);

class CByteArrayList {
public:
    unsigned char* m_pData;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);
};

void CByteArrayList::Allocate(int nNewSize) {
    unsigned char* pOldData = m_pData;
    int nCopyCount = (nNewSize < m_nNum) ? nNewSize : m_nNum;

    if (nNewSize != 0) {
        m_pData = (unsigned char*)malloc(nNewSize);
        if (m_pData != 0) {
            m_nArraySize = nNewSize;
        } else {
            m_pData = pOldData;
            return;
        }
    } else {
        m_nArraySize = 0;
        m_pData = 0;
    }

    for (int i = 0; i < nCopyCount; ++i) {
        m_pData[i] = pOldData[i];
    }

    if (pOldData != 0) {
        free(pOldData);
    }
}
