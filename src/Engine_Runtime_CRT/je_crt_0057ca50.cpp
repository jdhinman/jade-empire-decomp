// Function: je_crt_0057ca50
// Address:  0x0057ca50 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:08:07.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057ca50
/*
 * Notes:
 * Role & Subsystem:
 * CGuiSortableListPanel::SortEntriesByPriority (VA 0x0057ca50, 255 bytes, Engine_Runtime_CRT.cpp) sorts the panel's `CExoArrayList<CSortedEntry*>` in descending order of each entry's 8-bit unsigned priority field using an in-place selection sort that relocates out-of-order entries via `RemoveAt` and `Insert`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CGuiSortableListPanel*`): embeds `CSortedEntryArray m_aEntries` (`CExoArrayList<CSortedEntry*>`) at offset `+0x390c`, and exposes `PrepareSort()` (`0x0057c710`).
 * - `CSortedEntryArray`: stores `int32_t m_nCount` at `+0x00`, `int32_t m_nAllocated` at `+0x04`, and `CSortedEntry** m_pElements` at `+0x08`. Provides inlined bounds-checked `operator[]` (`../commoninclude\exobase.h`, line `0x72b`), `RemoveAt(int32_t)` (`0x0057ebe0`), and `Insert(CSortedEntry* const&, int32_t)` (`0x0051d0c0`).
 * - `CSortedEntry`: holds `uint8_t m_nPriority` at offset `+0x05`.
 * - Global `g_pExoBase` (`0x0076c588`): dereferences `m_pExoDebug` at `+0x08` for assertion reporting (`0x006531f0`).
 * 
 * Algorithm & Side Effects:
 * Caches `nCount = m_aEntries.m_nCount` and returns immediately if `nCount <= 0`. Calls `PrepareSort()`, then iterates `i` from `0` to `nCount - 1`. For each `i`, initializes `nBest = i` and scans `j` from `i + 1` to `nCount - 1`, updating `nBest = j` whenever `m_aEntries[nBest]->m_nPriority < m_aEntries[j]->m_nPriority` (unsigned byte comparison `jae`). If `nBest > i`, saves `pBest = m_aEntries[nBest]`, removes index `nBest` via `RemoveAt(nBest)`, and reinserts `pBest` at position `i` via `Insert(pBest, i)`, preserving relative order of shifted elements.
 * 
 * Edge Cases & Codegen Details:
 * Caching `nCount` in a local variable (`[esp+0x10]`) causes MSVC 7.1 to short-circuit `i + 1 >= nCount` straight to the outer loop increment (skipping the `nBest > i` check on the final iteration) and spill `i + 1` (`[esp+0x18]`) and `pBest` (`[esp+0x14]`) in a `0xc`-byte local frame (`sub esp, 0xc`), while inlining all three bounds-checked `exobase.h` array subscript assertions.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t    m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CSortedEntry {
    uint8_t m_pad00[0x05];
    uint8_t m_nPriority;
};

struct CSortedEntryArray {
    int32_t        m_nCount;
    int32_t        m_nAllocated;
    CSortedEntry** m_pElements;

    CSortedEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int32_t nIndex);
    void Insert(CSortedEntry* const& pEntry, int32_t nIndex);
};

struct CGuiSortableListPanel {
    uint8_t           m_pad00[0x390c];
    CSortedEntryArray m_aEntries;

    void PrepareSort();
    void SortEntriesByPriority();
};

void CGuiSortableListPanel::SortEntriesByPriority() {
    int32_t nCount = m_aEntries.m_nCount;
    if (nCount <= 0) {
        return;
    }

    PrepareSort();

    for (int32_t i = 0; i < nCount; i++) {
        int32_t nBest = i;
        for (int32_t j = i + 1; j < nCount; j++) {
            if (m_aEntries[nBest]->m_nPriority < m_aEntries[j]->m_nPriority) {
                nBest = j;
            }
        }
        if (nBest > i) {
            CSortedEntry* pBest = m_aEntries[nBest];
            m_aEntries.RemoveAt(nBest);
            m_aEntries.Insert(pBest, i);
        }
    }
}
