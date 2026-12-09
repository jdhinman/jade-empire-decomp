// Function: je_render_005d8420
// Address:  0x005d8420 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:01:32.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8420
/*
 * Notes:
 * Binary-searches a sorted renderer item list (`CSortedRenderList::FindItemIndex`) to locate an item's matching or insertion index, delegating sentinel-ID (`-1`) items to a separate fallback list.
 * 
 * Subsystem & Key Offsets:
 * - Part of the Aurora D3D9 sorted render list subsystem (`Aurora_Renderer_D3D9.cpp`), `__thiscall int CSortedRenderList::FindItemIndex(CRenderItem* pItem, bool& bFound, bool& bUseFallbackList)` (`ret 0xc`), called by `0x005d8500`, `0x005d8560`, and `0x005d8cd0`.
 * - `CRenderItem` holds `int m_nSortId` at offset `+0x120` (`-1` marks unsorted/fallback entries).
 * - `CSortedRenderList` holds `CRenderItem** m_ppSortedItems` at `+0x14` and `int m_nSortedCount` at `+0x18`.
 * - Delegates `-1` items to `FindInFallbackList` (`0x005d8390`) and compares items via `CompareRenderItems` (`0x005d8230`).
 * 
 * Algorithm & Edge Cases:
 * 1. Returns `0` immediately if `pItem == NULL`.
 * 2. If `pItem->m_nSortId == -1`, sets `bUseFallbackList = true` and returns `FindInFallbackList(pItem, bFound)`.
 * 3. Otherwise sets `bUseFallbackList = false` and runs binary search over `[0, m_nSortedCount - 1]` with `nMid = (nLow + nHigh) >> 1`. Exact matches set `bFound = true` and return `nMid`.
 * 4. After the loop terminates, if `nLow == nHigh`, performs a final `CompareRenderItems(pItem, m_ppSortedItems[nLow])`: returns `nLow` if `< 0`, `nLow + 1` if `> 0`, or sets `bFound = true` and returns `nLow` on equality.
 * 
 * Compiler Codegen Notes:
 * - Defining `CompareRenderItems` as a non-`inline` function in the same TU causes MSVC 7.1 `/O2 /Ob2` to inline it inside the hot `while` loop while preserving the direct `call` outside the loop.
 * - Accessing `a->m_nSortId` / `b->m_nSortId` directly in `CompareRenderItems` and declaring `nLow` before `nHigh` (with `bUseFallbackList = false` afterward) yields exact `edi`/`esi`/`ebx` register coloring and `lea eax, [esi+edi*1]` operand order (90/90 exact).
 */

#include "je_common.h"

struct CRenderItem {
    uint8_t m_pad000[0x120];
    int m_nSortId;
};

int CompareRenderItems(CRenderItem* a, CRenderItem* b) {
    if (a->m_nSortId == b->m_nSortId && a->m_nSortId == -1) {
        return 0;
    }
    if (a->m_nSortId == -1) {
        return -1;
    }
    if (b->m_nSortId == -1) {
        return 1;
    }
    return a->m_nSortId - b->m_nSortId;
}

struct CSortedRenderList {
    uint8_t m_pad00[0x14];
    CRenderItem** m_ppSortedItems;
    int m_nSortedCount;

    int FindInFallbackList(CRenderItem* pItem, bool& bFound);
    int FindItemIndex(CRenderItem* pItem, bool& bFound, bool& bUseFallbackList);
};

int CSortedRenderList::FindItemIndex(CRenderItem* pItem, bool& bFound, bool& bUseFallbackList) {
    if (!pItem) {
        return 0;
    }

    if (pItem->m_nSortId == -1) {
        bUseFallbackList = true;
        return FindInFallbackList(pItem, bFound);
    }

    int nLow = 0;
    int nHigh = m_nSortedCount - 1;
    bUseFallbackList = false;
    while (nLow < nHigh) {
        int nMid = (nLow + nHigh) >> 1;
        int nCmp = CompareRenderItems(pItem, m_ppSortedItems[nMid]);
        if (nCmp < 0) {
            nHigh = nMid - 1;
        } else if (nCmp > 0) {
            nLow = nMid + 1;
        } else {
            bFound = true;
            return nMid;
        }
    }

    if (nLow == nHigh) {
        int nCmp = CompareRenderItems(pItem, m_ppSortedItems[nLow]);
        if (nCmp < 0) {
            return nLow;
        }
        if (nCmp > 0) {
            return nLow + 1;
        }
        bFound = true;
    }
    return nLow;
}
