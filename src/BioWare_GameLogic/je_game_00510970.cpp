// Function: je_game_00510970
// Address:  0x00510970 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:36:13.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00510970
/*
 * Notes:
 * Purpose: Reinitializes or clears a 12-byte paired parallel-array container (CExoDualArray) in BioWare_GameLogic.cpp. When invoked with nCount <= 1, it sets the stored element count to 0 and releases both dynamically allocated 32-bit buffers via operator delete[] (je_crt_006b2306), nulling each pointer only if it was non-null. When nCount > 1, it stores nCount, allocates two fresh uint32_t arrays of size m_nCount via operator new[] (je_crt_006b27aa), and zero-fills every entry in both arrays.
 * 
 * Struct Layout & Offsets:
 * - +0x00 (uint32_t* m_pFirst): First parallel array of 32-bit values/handles/pointers.
 * - +0x04 (uint32_t* m_pSecond): Second parallel array of 32-bit values/handles/pointers.
 * - +0x08 (int32_t m_nCount): Signed element count shared by both arrays.
 * 
 * ABI & Codegen Rationale: Standard MSVC .NET 2003 __thiscall member function (this in ecx, single int32_t stack argument cleaned with ret 0x4). Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, the compiler schedules m_nCount = 0 between the null test and branch for m_pFirst, computes byte sizes with paired add instructions (count * 4), batches stack cleanup (add esp, 0x8) across the two __cdecl operator new[] calls, and reloads m_nCount and both buffer pointers across the external calls and loop writes due to potential memory aliasing.
 * 
 * Edge Cases & Modding Notes: Passing any nCount <= 1 (including 1, 0, or negative values) triggers cleanup rather than a 1-element allocation. Calling with nCount > 1 while m_pFirst or m_pSecond is already allocated overwrites the existing pointers without freeing them, so callers or mods resizing an active instance must clear it first with a value <= 1 to avoid leaking memory. Allocation failure is not checked for null prior to the zero-initialization loop.
 */

#include "je_common.h"

struct CExoDualArray {
    uint32_t* m_pFirst;
    uint32_t* m_pSecond;
    int32_t m_nCount;

    void sub_00510970(int32_t nCount);
};

void CExoDualArray::sub_00510970(int32_t nCount) {
    if (nCount <= 1) {
        m_nCount = 0;
        if (m_pFirst != 0) {
            delete[] m_pFirst;
            m_pFirst = 0;
        }
        if (m_pSecond != 0) {
            delete[] m_pSecond;
            m_pSecond = 0;
        }
        return;
    }
    m_nCount = nCount;
    m_pFirst = new uint32_t[m_nCount];
    m_pSecond = new uint32_t[m_nCount];
    for (int32_t i = 0; i < m_nCount; ++i) {
        m_pFirst[i] = 0;
        m_pSecond[i] = 0;
    }
}
