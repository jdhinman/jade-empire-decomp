// Function: je_crt_00430900
// Address:  0x00430900 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:22:34.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430900
/*
 * Notes:
 * CExoResourceTable::AllocateEntries (VA 0x00430900, 74 bytes, Engine_Runtime_CRT.cpp) reallocates and zero-initializes a dynamically sized array of 32-bit entries stored at offset `0x70` of a table/container object.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CExoResourceTable*`): Owning object (`__thiscall`, cleans 4 bytes via `ret 0x4`):
 *   - `+0x70`: `uint32_t* m_pEntries` (pointer to a heap-allocated array of 4-byte entries/pointers).
 * - `nCount` (`[esp+0x10]` after 3 callee-saved pushes, `uint32_t`): Number of 32-bit elements to allocate.
 * 
 * Algorithm & Edge Cases:
 * 1. Checks `m_pEntries != NULL`. If non-null, frees the previous buffer via `operator delete[]` (`0x006b2306`) and clears `m_pEntries = NULL`.
 * 2. Allocates `nCount * 4` bytes via `operator new[]` (`0x006b27aa`) and stores the returned pointer into `m_pEntries`.
 * 3. Zero-initializes the full `nCount * 4` byte region via intrinsic `memset(m_pEntries, 0, nCount * sizeof(uint32_t))`.
 * 4. Note: Does not guard against `operator new[]` returning `NULL` before `memset`, and does not store `nCount` in a member field (the caller tracks or updates the count separately).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oi /Oy /G7`) computes `nCount * 4` using two `add ebx, ebx` instructions (Pentium 4 `/G7` tuning instead of `shl ebx, 2`), stores the newly allocated pointer to `[esi+0x70]` while setting up `edi`, and expands intrinsic `memset` into `shr ecx, 2; rep stosd` followed by `and ecx, 3; rep stosb`.
 */

#include "je_common.h"
#include <string.h>

class CExoResourceTable {
public:
    unsigned char m_pad00[0x70];
    uint32_t* m_pEntries;

    void AllocateEntries(uint32_t nCount);
};

void CExoResourceTable::AllocateEntries(uint32_t nCount) {
    if (m_pEntries != 0) {
        delete[] m_pEntries;
        m_pEntries = 0;
    }
    m_pEntries = new uint32_t[nCount];
    memset(m_pEntries, 0, nCount * sizeof(uint32_t));
}
