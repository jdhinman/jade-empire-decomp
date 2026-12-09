// Function: je_render_005d8b00
// Address:  0x005d8b00 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:17:35.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8b00
/*
 * Notes:
 * CRenderSortList::InsertSorted (0x005d8b00, 192 bytes) inserts a renderable item pointer into the sorted CExoArrayList<CRenderSortItem*> at offset +0x14 using binary search ordered by each item's 32-bit sort key at offset +0x120.
 * 
 * Parameters:
 * - this (ecx): CRenderSortList containing m_aItems (CExoArrayList<CRenderSortItem*>: m_pElements at +0x14, m_nCount at +0x18).
 * - CRenderSortItem* pItem ([esp+0x4]): Render item to insert in ascending sort-key order.
 * 
 * Algorithm and side effects:
 * 1. Initializes binary search bounds nLow = 0 and nHigh = m_aItems.m_nCount - 1.
 * 2. While nLow < nHigh, computes nMid = (nHigh + nLow) >> 1 and compares pItem against m_aItems.m_pElements[nMid] using CompareSortItems: key == -1 sorts strictly before any non-(-1) key (returning 0 when both are -1, -1 when only pA is -1, +1 when only pB is -1, otherwise pA->m_nSortKey - pB->m_nSortKey). Moves nHigh = nMid - 1 if negative, else nLow = nMid + 1.
 * 3. After the loop, checks whether nLow == nHigh. If so and CompareSortItems(pItem, m_aItems.m_pElements[nLow]) >= 0, inserts at nLow + 1 via CExoArrayList::Insert (0x00617d90); otherwise inserts at nLow.
 * 
 * Compiler notes:
 * Caching CExoArrayList* pList = &m_aItems after the loop emits add ecx, 0x14 once without saving this in esi, and writing the nested if (CompareSortItems(...) < 0) / else matches the exact register assignment (eax vs edx) and argument-push ordering of both Insert call sites across all 73 instructions.
 */

struct CRenderSortItem {
    unsigned char m_pad00[0x120];
    int m_nSortKey;
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Insert(const T& item, int nIndex);
};

class CRenderSortList {
public:
    unsigned char m_pad00[0x14];
    CExoArrayList<CRenderSortItem*> m_aItems;

    void InsertSorted(CRenderSortItem* pItem);
};

inline int CompareSortItems(CRenderSortItem* pA, CRenderSortItem* pB) {
    if (pA->m_nSortKey == pB->m_nSortKey && pA->m_nSortKey == -1) return 0;
    if (pA->m_nSortKey == -1) return -1;
    if (pB->m_nSortKey == -1) return 1;
    return pA->m_nSortKey - pB->m_nSortKey;
}

void CRenderSortList::InsertSorted(CRenderSortItem* pItem) {
    int nLow = 0;
    int nHigh = m_aItems.m_nCount - 1;

    while (nLow < nHigh) {
        int nMid = (nHigh + nLow) >> 1;
        if (CompareSortItems(pItem, m_aItems.m_pElements[nMid]) < 0) {
            nHigh = nMid - 1;
        } else {
            nLow = nMid + 1;
        }
    }

    CExoArrayList<CRenderSortItem*>* pList = &m_aItems;
    if (nLow == nHigh) {
        if (CompareSortItems(pItem, pList->m_pElements[nLow]) < 0) {
            pList->Insert(pItem, nLow);
        } else {
            pList->Insert(pItem, nLow + 1);
        }
    } else {
        pList->Insert(pItem, nLow);
    }
}
