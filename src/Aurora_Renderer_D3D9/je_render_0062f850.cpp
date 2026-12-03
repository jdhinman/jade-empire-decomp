// Function: je_render_0062f850
// Address:  0x0062f850 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:11.657Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f850
/*
 * Notes:
 * Purpose: Releases a reference to a D3D9 renderer resource (CAuroraD3D9Resource) tracked in a CExoArrayList-style pointer array (Aurora_Renderer_D3D9.cpp). When the resource's reference count drops to zero, all matching entries are removed from the list via left-shift compaction, the resource is destroyed and freed, and the backing array buffer is freed if the list becomes empty.
 * 
 * Struct Offsets:
 * - CAuroraD3D9Resource: +0x10 int32_t m_nRefCount (intrusive reference counter; non-virtual destructor at je_render_0062f590).
 * - CAuroraD3D9ResourceList (CExoArrayList<CAuroraD3D9Resource*>): +0x00 CAuroraD3D9Resource** m_pData, +0x04 int32_t m_nCount, +0x08 int32_t m_nCapacity.
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR-):
 * - __thiscall member function taking ecx = this and 1 stack argument (pResource at [esp+0xc] after saving esi/edi), returning with ret 0x4.
 * - The reverse traversal uses for (int32_t i = m_nCount; i > 0; ) { --i; ... } rather than i = m_nCount - 1; i >= 0, producing test edx,edx / jle at entry, sub edx,1 at loop top, and test edx,edx / jg at the latch.
 * - Initializing int32_t j = i before if (i < --m_nCount) with a do-while shift loop avoids MSVC's loop-bound preload (mov ecx,[esi+4]) while scheduling mov eax,edx between cmp edx,[esi+4] and jge.
 * - Both delete pResource (invoking je_render_0062f590 then je_crt_006b2306) and delete[] pOld (je_crt_006b2306) run without SEH frames; the empty-list cleanup saves m_pData, clears m_nCapacity and m_pData before freeing, and writes m_nCount = 0 afterward (reflecting an inlined Clear/FreeBuffer helper).
 * 
 * Edge Cases:
 * - Passing NULL returns immediately.
 * - If --m_nRefCount != 0, the resource remains tracked and alive.
 * - Iterating backward safely removes duplicate pointers in a single pass without skipping shifted elements.
 * - If m_nCount <= 0 before removal, the loop is skipped, the resource is still deleted, and m_nCount == 0 triggers buffer reclamation only when m_pData is non-NULL.
 */

#include "je_common.h"

struct CAuroraD3D9Resource {
    uint8_t m_pad00[0x10];
    int32_t m_nRefCount;
    ~CAuroraD3D9Resource();
};

struct CAuroraD3D9ResourceList {
    CAuroraD3D9Resource** m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void sub_0062f850(CAuroraD3D9Resource* pResource);
};

void CAuroraD3D9ResourceList::sub_0062f850(CAuroraD3D9Resource* pResource) {
    if (pResource == 0) {
        return;
    }
    if (--pResource->m_nRefCount != 0) {
        return;
    }
    for (int32_t i = m_nCount; i > 0; ) {
        --i;
        if (pResource == m_pData[i]) {
            int32_t j = i;
            if (i < --m_nCount) {
                do {
                    m_pData[j] = m_pData[j + 1];
                    ++j;
                } while (j < m_nCount);
            }
        }
    }
    delete pResource;
    if (m_nCount == 0) {
        CAuroraD3D9Resource** pOld = m_pData;
        m_nCapacity = 0;
        m_pData = 0;
        if (pOld != 0) {
            delete[] pOld;
        }
        m_nCount = 0;
    }
}
