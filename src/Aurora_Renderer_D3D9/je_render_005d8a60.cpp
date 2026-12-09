// Function: je_render_005d8a60
// Address:  0x005d8a60 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:23:14.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8a60
/*
 * Notes:
 * Inserts a render entry pointer into a sorted render list using binary search. This method belongs to the Direct3D 9 renderer's sorted batch/queue container (`CSortedRenderList`) and maintains ascending sort order as defined by `CompareRenderEntries` (the cdecl two-pointer comparator at 0x005d7fc0).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CSortedRenderList`, which embeds a dynamic array `m_aEntries` (`CRenderArray<CRenderEntry*>`) at offset `+0x08`, where `+0x08` is `m_pData` (`CRenderEntry**`) and `+0x0c` is `m_nNum` (current element count).
 * - `pEntry`: `CRenderEntry*` to insert. Passed by `const CRenderEntry*&` to `CRenderArray::InsertAt` (at 0x00617d90) along with the target insertion index.
 * 
 * Algorithm and edge cases:
 * - Initializes `nLow = 0` and `nHigh = m_aEntries.m_nNum - 1`.
 * - Loops while `nLow < nHigh`, computing `nMid = (nLow + nHigh) >> 1` (arithmetic right shift via `sar esi, 1`) and comparing `pEntry` against `m_aEntries[nMid]`. If `CompareRenderEntries < 0`, narrows the upper bound to `nMid - 1`; otherwise advances `nLow = nMid + 1`.
 * - When the loop terminates, either `nLow == nHigh` (one remaining candidate slot) or `nLow > nHigh` (empty list where `nHigh == -1`, or the search crossed past the insertion boundary). If `nLow == nHigh`, a final comparison against `m_aEntries[nLow]` selects either `nLow` (before) or `nLow + 1` (after); otherwise it inserts directly at `nLow`. Equal entries are placed after existing ones (upper-bound behavior).
 * 
 * Compiler codegen notes:
 * - Returning `T` by value from `CRenderArray::operator[]` shifts the temporary evaluation order and matches MSVC 7.1's exact `eax`/`ecx`/`edx` scratch register phase across the comparator pushes and the three `lea reg, [esp+0x18]` address loads for `InsertAt`. Zero local stack frame is allocated beyond the 4 saved callee-saved registers (`ebx`, `ebp`, `esi`, `edi`).
 */

struct CRenderEntry;

extern int CompareRenderEntries(CRenderEntry* pA, CRenderEntry* pB);

template <typename T>
struct CRenderArray {
    T* m_pData;
    int m_nNum;

    T operator[](int nIndex) const { return m_pData[nIndex]; }
    void InsertAt(const T& elem, int nIndex);
};

class CSortedRenderList {
public:
    unsigned char m_pad00[0x8];
    CRenderArray<CRenderEntry*> m_aEntries;

    void InsertSorted(CRenderEntry* pEntry);
};

void CSortedRenderList::InsertSorted(CRenderEntry* pEntry) {
    int nLow = 0;
    int nHigh = m_aEntries.m_nNum - 1;

    while (nLow < nHigh) {
        int nMid = (nLow + nHigh) >> 1;
        if (CompareRenderEntries(pEntry, m_aEntries[nMid]) < 0) {
            nHigh = nMid - 1;
        } else {
            nLow = nMid + 1;
        }
    }

    if (nLow == nHigh) {
        if (CompareRenderEntries(pEntry, m_aEntries[nLow]) < 0) {
            m_aEntries.InsertAt(pEntry, nLow);
        } else {
            m_aEntries.InsertAt(pEntry, nLow + 1);
        }
    } else {
        m_aEntries.InsertAt(pEntry, nLow);
    }
}
