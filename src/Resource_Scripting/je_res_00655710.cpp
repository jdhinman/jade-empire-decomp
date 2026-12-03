// Function: je_res_00655710
// Address:  0x00655710 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:59.515Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655710
/*
 * Notes:
 * Purpose: Releases a cached resource buffer managed by CExoResMan (Resource_Scripting.cpp) and returns its byte size to the manager's available memory pool. Struct offsets: On this (CExoResMan), +0x08 is the free/available memory counter incremented by the freed resource size. On pRes (CRes), +0x08 holds resource flags (bits 30-31 checked against 0x40000000 via mask 0xC0000000), +0x10 is the resource data pointer (char*), +0x18 is the resource byte size (uint32_t), and +0x20 is a header/prefix indicator (non-zero when the allocation starts 6 bytes before m_pResource). ABI/codegen: Non-static member function uses __thiscall (this in ECX, callee cleans the single 4-byte stack argument via ret 0x4) and invokes __cdecl CRT free (je_crt_006b2306). Passing the conditional expression pRes->m_nHeader ? (pData - 6) : pData directly to free() makes MSVC 2003 /O2 emit add eax, 0xfffffffa rather than sub eax, 0x6. Edge cases: Returns immediately if pRes or pRes->m_pResource is NULL; when (m_nFlags & 0xC0000000) == 0x40000000, skips free() and memory counter update while still clearing m_nSize and m_pResource to 0.
 */

#include "je_common.h"

extern "C" void __cdecl free(void* ptr);

struct CRes {
    uint32_t pad0[2];
    uint32_t m_nFlags;
    uint32_t padC;
    char* m_pResource;
    uint32_t pad14;
    uint32_t m_nSize;
    uint32_t pad1C;
    uint32_t m_nHeader;
};

class CExoResMan {
public:
    uint32_t pad0[2];
    uint32_t m_nFreeMemory;
    void sub_00655710(CRes* pRes);
};

void CExoResMan::sub_00655710(CRes* pRes) {
    if (!pRes) {
        return;
    }
    char* pData = pRes->m_pResource;
    if (!pData) {
        return;
    }
    if ((pRes->m_nFlags & 0xC0000000) != 0x40000000) {
        free(pRes->m_nHeader ? (pData - 6) : pData);
        m_nFreeMemory += pRes->m_nSize;
    }
    pRes->m_nSize = 0;
    pRes->m_pResource = 0;
}
