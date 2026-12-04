// Function: je_render_005d8a00
// Address:  0x005d8a00 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:36:23.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8a00
/*
 * Notes:
 * Purpose: Removes and destroys the top entry from a dynamic pointer array at offsets +0x38 (element pointer) and +0x3c (count) inside a renderer/UI state stack object in Aurora_Renderer_D3D9.cpp.
 * Inputs & ABI: __thiscall method taking this in ecx (no stack arguments, plain ret). Saves ebx, esi, and edi.
 * Behavior: Snapshots the current entry count nOldCount = m_nCount (+0x3c) into ebx, invokes the member pre-pop hook OnBeforePop() (sub_005d8900), and fetches pEntry = m_pEntries[nOldCount - 1]. If pEntry is non-null, frees pEntry->m_pData (+0x00) if non-null via operator delete (sub_006b2306) and then frees pEntry itself via operator delete. Initializes loop index i = nOldCount - 1 before decrementing m_nCount (add DWORD PTR [esi+0x3c], -1), and compacts any entries that may have been appended during OnBeforePop() by shifting m_pEntries[i] = m_pEntries[i + 1] while i < m_nCount.
 * Modding Relevance: Explains why the count is cached before calling sub_005d8900 and why a shift-left compaction loop runs even when popping the last element: if sub_005d8900 pushes additional entries during teardown, the removed slot is still cleanly excised without corrupting newly pushed entries.
 */

#include "je_common.h"
struct ListEntry {
    void* m_pData;
};
struct RenderStack {
    uint8_t m_pad00[0x38];
    ListEntry** m_pEntries;
    int32_t m_nCount;
    void OnBeforePop();
    void PopTopEntry();
};
void RenderStack::PopTopEntry() {
    int32_t nOldCount = m_nCount;
    OnBeforePop();
    ListEntry* pEntry = m_pEntries[nOldCount - 1];
    if (pEntry) {
        if (pEntry->m_pData) {
            operator delete(pEntry->m_pData);
        }
        operator delete(pEntry);
    }
    int32_t i = nOldCount - 1;
    m_nCount--;
    for (; i < m_nCount; i++) {
        m_pEntries[i] = m_pEntries[i + 1];
    }
}
