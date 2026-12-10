// Function: je_render_0060b590
// Address:  0x0060b590 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:34:09.665Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060b590
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Generic Dynamic Array Container (Aurora_Renderer_D3D9.cpp).
 * Role: CPairArrayList::Insert(const Pair8& item, int nIndex) inserts an 8-byte key/value (or index/pointer) pair into an Aurora dynamic array at position nIndex, growing the backing buffer geometrically when needed.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CPairArrayList* (CExoArrayList<Pair8> layout):
 *   - +0x00: Pair8* m_pData (8-byte element buffer).
 *   - +0x04: int m_nNum (current element count).
 *   - +0x08: int m_nArraySize (allocated element capacity).
 * - item (const Pair8&): 8-byte element copied into slot nIndex.
 * - nIndex (int): destination insertion index (0 <= nIndex <= m_nNum).
 * 
 * Algorithm & Side Effects:
 * 1. Computes nRequired = m_nNum + 1; if nRequired exceeds m_nArraySize, computes the new capacity starting from 8 (when empty) or doubling m_nArraySize repeatedly until >= nRequired, then calls Allocate(nCapacity) (0x5a2560).
 * 2. Increments m_nNum by 1 and shifts elements [nIndex .. oldNum - 1] one slot to the right in reverse order (copying 8 bytes per element as two 32-bit dwords).
 * 3. Copies the 8-byte item into m_pData[nIndex].
 * 
 * Edge Cases & Modding Notes:
 * - Does not bounds-check nIndex; callers must guarantee 0 <= nIndex <= m_nNum (if nIndex >= oldNum, the shift loop executes zero times and appends at nIndex).
 * - Reallocation via Allocate(nCapacity) invalidates existing pointers/references into m_pData.
 * - Compiler codegen: caching nRequired = m_nNum + 1 and nCapacity = m_nArraySize in locals keeps nRequired in EAX and nCapacity in ECX without reloading m_nNum inside the doubling loop, matching all 45 instructions exactly.
 */

struct Pair8 {
    int first;
    int second;
};

class CPairArrayList {
public:
    Pair8* m_pData;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);
    void Insert(const Pair8& item, int nIndex);
};

void CPairArrayList::Insert(const Pair8& item, int nIndex) {
    int nRequired = m_nNum + 1;
    int nCapacity = m_nArraySize;
    if (nRequired > nCapacity) {
        nCapacity = nCapacity ? (nCapacity * 2) : 8;
        while (nCapacity < nRequired) {
            nCapacity *= 2;
        }
        Allocate(nCapacity);
    }

    int nPos = m_nNum;
    m_nNum = nPos + 1;
    while (nPos > nIndex) {
        m_pData[nPos] = m_pData[nPos - 1];
        --nPos;
    }
    m_pData[nIndex] = item;
}
