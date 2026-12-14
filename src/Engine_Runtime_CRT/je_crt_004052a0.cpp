// Function: je_crt_004052a0
// Address:  0x004052a0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:36:35.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004052a0
/*
 * Notes:
 * CCombatRuleTable::GetRequiredFlags (54 bytes, __thiscall, 2 stack parameters, ret 0x8) is a table accessor on the rules/state table embedded at offset +0x18 of the global combat rules manager.
 * 
 * Parameters and layout:
 * - `this` (ECX): `CCombatRuleTable*` with `m_pEntries` at +0x00 (array of 0x50-byte `SCombatRuleEntry` records) and `m_nEntryCount` at +0x04.
 * - `nEntryIndex` ([esp+0x4]): initial signed integer table index.
 * - `pContext` ([esp+0x8]): optional `CCreatureContext*` pointer (may be null) used to resolve context-sensitive overrides.
 * 
 * Algorithm and side effects:
 * 1. Calls `ResolveEntryIndex(nEntryIndex, pContext)` (a __thiscall member helper on the same table that recursively follows override/alternate links at entry offsets +0x14 and +0x18 when `pContext` is non-null).
 * 2. Bounds-checks the resolved index with signed comparisons: `nResolved >= 0 && nResolved < m_nEntryCount`.
 * 3. If in bounds, computes `m_pEntries[nResolved].m_nRequiredFlags` (stride 0x50 = 80 bytes, field at offset +0x34) and returns it in EAX.
 * 4. Otherwise falls back to the sentinel/default entry at index 0 (`m_pEntries[0].m_nRequiredFlags`). Callers compare the returned bitmask against available capability flags (`(flags & ~mask) == 0 && flags <= mask`).
 * 
 * Edge cases and codegen notes:
 * - Assumes `m_pEntries` is non-null and contains at least one default record at index 0 whenever the bounds check fails.
 * - Pure read-only query with no side effects. MSVC 7.1 `/O2` preserves `this` in ESI, scales the 80-byte stride with `lea edx, [eax+eax*4]; shl edx, 4`, and duplicates the `pop esi; ret 8` epilogue across both return paths.
 */

#include "je_common.h"

struct CCreatureContext;

struct SCombatRuleEntry {
    uint8_t m_pad00[0x14];
    int32_t m_nAlternateIndex;
    int32_t m_nOverrideIndex;
    uint8_t m_pad1C[0x18];
    int32_t m_nRequiredFlags;
    uint8_t m_pad38[0x18];
};

class CCombatRuleTable {
public:
    SCombatRuleEntry* m_pEntries;
    int32_t m_nEntryCount;

    int32_t ResolveEntryIndex(int32_t nEntryIndex, CCreatureContext* pContext);
    int32_t GetRequiredFlags(int32_t nEntryIndex, CCreatureContext* pContext);
};

int32_t CCombatRuleTable::GetRequiredFlags(int32_t nEntryIndex, CCreatureContext* pContext) {
    int32_t nResolved = ResolveEntryIndex(nEntryIndex, pContext);
    if (nResolved >= 0 && nResolved < m_nEntryCount) {
        return m_pEntries[nResolved].m_nRequiredFlags;
    }
    return m_pEntries[0].m_nRequiredFlags;
}
