// Function: je_crt_004052e0
// Address:  0x004052e0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:36:46.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004052e0
/*
 * Notes:
 * Subsystem & Role:
 * Table-lookup accessor (`CCombatStyleTable::GetEntryAttributeValue`, `__thiscall`, 54 bytes) belonging to the Aurora/Odyssey rules-table subsystem. It is part of a family of parallel getters (alongside neighboring float accessors at `+0x40` and `+0x48`) that retrieve per-entry attributes after creature-dependent index indirection.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX` -> `ESI`): pointer to a `CCombatStyleTable` instance holding `CCombatStyleEntry* m_pEntries` at `+0x00` and `int32_t m_nEntryCount` at `+0x04`.
 * - `nEntryIndex` (`[esp+0x4]`): requested signed 32-bit table row index.
 * - `pCreature` (`[esp+0x8]`): optional `CCreature*` context forwarded to `ResolveEntryIndex`.
 * - Each `CCombatStyleEntry` record is exactly `0x50` (80) bytes wide (`lea edx, [eax+eax*4]; shl edx, 4`), containing conditional redirect indices at `+0x14` and `+0x18`, the returned `int32_t` attribute value at `+0x3c`, and adjacent float properties at `+0x40` and `+0x48`.
 * 
 * Algorithm & Edge Cases:
 * 1. Invokes `ResolveEntryIndex(nEntryIndex, pCreature)` to apply creature-state overrides (e.g., alternate/secondary table row redirection when `pCreature` is non-null).
 * 2. Validates the resolved index with a signed range check (`nResolved >= 0 && nResolved < m_nEntryCount`).
 * 3. Returns `m_pEntries[nResolved].m_nAttributeValue` when in bounds; otherwise falls back to the default entry `m_pEntries[0].m_nAttributeValue` (requiring `m_pEntries` to have at least one valid default row).
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy` (frame-pointer omitted), preserving only `ESI` for `this`, emitting `lea edx, [eax+eax*4]; shl edx, 4` for the 80-byte stride, and cleaning the two stack arguments via `ret 0x8` on both return paths.
 */

#include "je_common.h"

class CCreature;

struct CCombatStyleEntry {
    unsigned char m_pad00[0x14];
    int32_t m_nAlternateIndex;
    int32_t m_nSecondaryIndex;
    unsigned char m_pad1C[0x20];
    int32_t m_nAttributeValue;
    float m_fScaleFactor;
    int32_t m_nReserved44;
    float m_fModifier;
    int32_t m_nReserved4C;
};

class CCombatStyleTable {
public:
    CCombatStyleEntry* m_pEntries;
    int32_t m_nEntryCount;

    int32_t ResolveEntryIndex(int32_t nEntryIndex, CCreature* pCreature);
    int32_t GetEntryAttributeValue(int32_t nEntryIndex, CCreature* pCreature);
};

int32_t CCombatStyleTable::GetEntryAttributeValue(int32_t nEntryIndex, CCreature* pCreature) {
    int32_t nResolved = ResolveEntryIndex(nEntryIndex, pCreature);
    if (nResolved >= 0 && nResolved < m_nEntryCount) {
        return m_pEntries[nResolved].m_nAttributeValue;
    }
    return m_pEntries[0].m_nAttributeValue;
}
