// Function: je_render_005ceb30
// Address:  0x005ceb30 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:40.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ceb30
/*
 * Notes:
 * Purpose: Dynamic array append (CExoArrayList<T>::Add equivalent) for 24-byte renderer entries in Aurora_Renderer_D3D9.cpp. Struct layout: +0x00 m_pData (RenderEntry24* backing buffer), +0x04 m_nCount (uint32_t active element count), +0x08 m_nAllocated (uint32_t allocated element capacity). ABI & codegen: Uses MSVC __thiscall (this in ECX, 1 stack arg const RenderEntry24& cleaned via ret 0x4). When m_nCount == m_nAllocated, computes m_nAllocated ? m_nAllocated * 2 : 8 and invokes je_render_005ca320 (Allocate/Reserve). Computes destination offset m_nCount * 24 via lea eax,[eax+eax*2] and lea edx,[ecx+eax*8], performs an unrolled 6-DWORD struct copy, and increments m_nCount via add DWORD PTR [esi+0x4], 1 (Pentium 4 /G7 codegen). Edge cases: initial append on an empty container allocates 8 elements; assumes Allocate succeeds and item is a valid non-null reference.
 */

#include "je_common.h"

struct RenderEntry24 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
    uint32_t m_e;
    uint32_t m_f;
};

class RenderEntryArray {
public:
    RenderEntry24* m_pData;
    uint32_t m_nCount;
    uint32_t m_nAllocated;

    void Allocate(uint32_t nNewSize);
    void sub_005ceb30(const RenderEntry24& item);
};

void RenderEntryArray::sub_005ceb30(const RenderEntry24& item) {
    if (m_nCount == m_nAllocated) {
        Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
    }
    m_pData[m_nCount++] = item;
}
