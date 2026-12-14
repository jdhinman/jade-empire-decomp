// Function: je_crt_00405260
// Address:  0x00405260 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:36:20.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405260
/*
 * Notes:
 * Role & Subsystem:
 * CAbilityTable::GetNextAbilityIndex is a table-accessor method on the engine's ability/style progression table (stored at offset 0x18 inside the global rules/table manager). It looks up the linked next-entry index (for example, the next tier or upgrade step in a chain) for a given table row, taking creature-specific overrides into account.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CAbilityTable* containing m_pEntries (CAbilityEntry*, offset 0x00) and m_nEntryCount (int, offset 0x04).
 * - nIndex (stack arg 1): signed 32-bit table row index to query.
 * - pCreature (stack arg 2): optional CGameCreature* pointer (may be NULL) used to resolve form- or state-dependent override rows.
 * - CAbilityEntry has a fixed stride of 0x50 (80) bytes; offset 0x38 holds the signed 32-bit m_nNextAbilityIndex field.
 * 
 * Algorithm & Side Effects:
 * 1. Calls this->ResolveEntryIndex(nIndex, pCreature) to follow any creature-dependent override links (such as alternate form or status-based substitutions) and obtain the effective row index.
 * 2. Checks whether the resolved index satisfies 0 <= nResolved && nResolved < m_nEntryCount.
 * 3. If in range, returns m_pEntries[nResolved].m_nNextAbilityIndex.
 * 4. Otherwise, falls back to the sentinel/default entry m_pEntries[0].m_nNextAbilityIndex.
 * The method is purely read-only with no heap allocations or state mutations.
 * 
 * Edge Cases & Invariants:
 * Callers assume m_pEntries is non-null with at least one default entry at index 0; negative indices (such as -1 terminators when walking a chain) or out-of-range indices safely return m_pEntries[0].m_nNextAbilityIndex.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), __thiscall preserves this in ESI, evaluates the signed range check with test eax, eax / jl and cmp eax, [esi+4] / jge, and computes the 0x50-byte element offset using lea edx, [eax+eax*4] followed by shl edx, 4 before loading [edx+eax+0x38] with callee stack cleanup (ret 8).
 */

#include "je_common.h"

class CGameCreature;

struct CAbilityEntry {
    uint8_t m_pad00[0x38];
    int m_nNextAbilityIndex;
    uint8_t m_pad3C[0x14];
};

class CAbilityTable {
public:
    CAbilityEntry* m_pEntries;
    int m_nEntryCount;

    int ResolveEntryIndex(int nIndex, CGameCreature* pCreature);
    int GetNextAbilityIndex(int nIndex, CGameCreature* pCreature);
};

int CAbilityTable::GetNextAbilityIndex(int nIndex, CGameCreature* pCreature) {
    int nResolved = ResolveEntryIndex(nIndex, pCreature);
    if (nResolved >= 0 && nResolved < m_nEntryCount) {
        return m_pEntries[nResolved].m_nNextAbilityIndex;
    }
    return m_pEntries[0].m_nNextAbilityIndex;
}
