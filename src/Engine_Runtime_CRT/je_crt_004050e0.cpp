// Function: je_crt_004050e0
// Address:  0x004050e0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:35:20.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004050e0
/*
 * Notes:
 * Subsystem & Role: Animation/runtime parameter table lookup (`CAnimTable::GetEntryDuration`, in `Engine_Runtime_CRT.cpp`, called from animation subsystem `0x004ff370`). Resolves a `(nCategory, nSubType)` pair to a table entry index and returns the entry's float field at `+0x0c`, falling back to the default entry at index `0` if the lookup misses or is out of bounds.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, callee-cleaned `ret 8`):
 *   - `+0x00`: `CAnimEntry* m_pEntries` — contiguous array of 80-byte (`0x50`) `CAnimEntry` records, where `+0x0c` stores `float m_fDuration`.
 *   - `+0x04`: `int32_t m_nCount` — number of entries in `m_pEntries`.
 * - `nCategory`, `nSubType` (2 stack arguments): Lookup keys forwarded to `FindEntry` (`0x00405020`, `__thiscall`).
 * 
 * Algorithm & Return Value:
 * 1. Calls `FindEntry(nCategory, nSubType)` (`0x00405020`).
 * 2. Checks `nIndex >= 0 && nIndex < m_nCount`.
 * 3. If valid, scales `nIndex` by 80 (`lea edx, [eax+eax*4]; shl edx, 4`) and loads `m_pEntries[nIndex].m_fDuration` onto x87 `ST(0)`.
 * 4. Otherwise, loads `m_pEntries[0].m_fDuration` onto `ST(0)` as the default fallback value.
 * 
 * Edge Cases & Codegen:
 * Assumes `m_pEntries` has at least one default entry at index `0`. MSVC 7.1 (`/O2`) emits separate inline epilogues (`fld; pop esi; ret 8`) for the valid and fallback branches, matching all 22 instructions identically.
 */

#include "je_common.h"

struct CAnimEntry {
    uint8_t m_pad00[0x0c];
    float m_fDuration;
    uint8_t m_pad10[0x40];
};

class CAnimTable {
public:
    CAnimEntry* m_pEntries;
    int32_t m_nCount;

    int32_t FindEntry(int32_t nCategory, int32_t nSubType);
    float GetEntryDuration(int32_t nCategory, int32_t nSubType);
};

float CAnimTable::GetEntryDuration(int32_t nCategory, int32_t nSubType) {
    int32_t nIndex = FindEntry(nCategory, nSubType);
    if (nIndex >= 0 && nIndex < m_nCount) {
        return m_pEntries[nIndex].m_fDuration;
    }
    return m_pEntries[0].m_fDuration;
}
