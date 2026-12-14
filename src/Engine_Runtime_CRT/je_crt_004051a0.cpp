// Function: je_crt_004051a0
// Address:  0x004051a0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:35:17.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004051a0
/*
 * Notes:
 * CCombatStyleTable::GetStyleProperty (Engine_Runtime_CRT.cpp) looks up a 32-bit combat/style property from Jade Empire's combat style rules table, first resolving any creature-specific style variant overrides before indexing into the 0x50-byte entry array. It is called by gameplay and AI combat controllers when querying style-dependent parameters for a creature.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CCombatStyleTable instance.
 * - `nStyleId` (stack +0x4, int32_t): base style table row index.
 * - `pCreature` (stack +0x8, CCreature*): optional creature context used by `ResolveStyleIndex` to follow state-dependent style override links (+0x14 and +0x18 in each entry).
 * - `m_pEntries` (+0x0, CStyleEntry*): contiguous array of `CStyleEntry` records (each `0x50` / 80 bytes).
 * - `m_nEntryCount` (+0x4, int32_t): total number of valid rows in `m_pEntries`.
 * - `CStyleEntry::m_nStyleProperty` (+0x20, int32_t): 32-bit property field retrieved by this accessor.
 * 
 * Algorithm & Edge Cases:
 * - Calls `ResolveStyleIndex(nStyleId, pCreature)` to compute the effective row index.
 * - If the resolved index lies within `[0, m_nEntryCount)`, returns `m_pEntries[nIndex].m_nStyleProperty`.
 * - Otherwise falls back to the default row `m_pEntries[0].m_nStyleProperty` (assuming the table has at least one row loaded).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) saves `this` in `esi`, forwards both arguments to `ResolveStyleIndex`, bounds-checks the return value with `test eax, eax; jl` and `cmp eax, [esi+4]; jge`, and strength-reduces the 80-byte stride into `lea edx, [eax+eax*4]; shl edx, 4` before loading `[edx+eax+0x20]`.
 */

#include "je_common.h"

class CCreature;

struct CStyleEntry {
    unsigned char m_pad00[0x20];
    int32_t m_nStyleProperty;
    unsigned char m_pad24[0x2c];
};

class CCombatStyleTable {
public:
    CStyleEntry* m_pEntries;
    int32_t m_nEntryCount;

    int32_t ResolveStyleIndex(int32_t nStyleId, CCreature* pCreature);
    int32_t GetStyleProperty(int32_t nStyleId, CCreature* pCreature);
};

int32_t CCombatStyleTable::GetStyleProperty(int32_t nStyleId, CCreature* pCreature) {
    int32_t nIndex = ResolveStyleIndex(nStyleId, pCreature);
    if (nIndex >= 0 && nIndex < m_nEntryCount) {
        return m_pEntries[nIndex].m_nStyleProperty;
    }
    return m_pEntries[0].m_nStyleProperty;
}
