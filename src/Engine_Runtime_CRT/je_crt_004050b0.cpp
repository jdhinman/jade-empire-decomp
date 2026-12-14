// Function: je_crt_004050b0
// Address:  0x004050b0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:46:19.367Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004050b0
/*
 * Notes:
 * Role & Subsystem:
 * Indexed table lookup accessor in Engine_Runtime_CRT.cpp (VA 0x004050B0, 47 bytes; called from runtime/animation routines at VA 0x00405FF0 and VA 0x004FF350). Resolves a two-key query into a pointer to an 80-byte (`0x50`) table record, falling back to entry `0` when the lookup index is out of range.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` (`CAnimTable*`) in `ECX` and two 32-bit stack arguments `int nKeyA` (`[esp+0x4]`) and `int nKeyB` (`[esp+0x8]`, `ret 0x8`). Returns `CAnimTableEntry*` in `EAX`. Table fields:
 * - `+0x00`: `CAnimTableEntry* m_pEntries` (contiguous array of 80-byte records).
 * - `+0x04`: `int m_nEntryCount` (number of valid records).
 * 
 * Algorithm & Side Effects:
 * Read-only lookup with no state mutation. Delegates index resolution to `FindEntryIndex(nKeyA, nKeyB)` (VA `0x00405020`). Validates that `0 <= nIndex < m_nEntryCount`. When in bounds, returns `&m_pEntries[nIndex]`; otherwise returns `m_pEntries` (`&m_pEntries[0]`) as a safe default record.
 * 
 * Edge Cases & Invariants:
 * Assumes `m_pEntries` points to at least one default sentinel entry whenever an out-of-range index (e.g., `-1` for not found) is returned by `FindEntryIndex`.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) preserves `this` in `ESI`, checks `test eax, eax; jl` and `cmp eax, [esi+4]; jge`, and computes the 80-byte element stride via `lea eax, [eax+eax*4]; shl eax, 4; add eax, [esi]` (`stack_delta = 0`).
 */

#include "je_common.h"

struct CAnimTableEntry {
    unsigned char m_data[0x50];
};

class CAnimTable {
public:
    CAnimTableEntry* m_pEntries;
    int m_nEntryCount;

    int FindEntryIndex(int nKeyA, int nKeyB);
    CAnimTableEntry* GetEntry(int nKeyA, int nKeyB);
};

CAnimTableEntry* CAnimTable::GetEntry(int nKeyA, int nKeyB)
{
    int nIndex = FindEntryIndex(nKeyA, nKeyB);
    if (nIndex < 0 || nIndex >= m_nEntryCount)
    {
        return m_pEntries;
    }
    return &m_pEntries[nIndex];
}
