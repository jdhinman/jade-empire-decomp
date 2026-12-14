// Function: je_crt_00405320
// Address:  0x00405320 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:36:44.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405320
/*
 * Notes:
 * Subsystem & Role:
 * `CStyleTable::GetModifierFactor` is a `__thiscall` table-lookup accessor in the Aurora engine's runtime data-table layer (`Engine_Runtime_CRT.cpp`) that retrieves a floating-point parameter stored at offset `+0x40` of an 80-byte (`0x50`) table record after resolving creature-conditional override indices.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CStyleTable`, containing a contiguous array pointer `m_pEntries` at `+0x00` and a signed 32-bit element count `m_nEntryCount` at `+0x04`.
 * - `nEntryIndex` (`[esp+0x4]`): requested signed 32-bit row index into `m_pEntries`.
 * - `pCreature` (`[esp+0x8]`): optional `CGameCreature*` context forwarded to `ResolveEntryIndex`.
 * - `CStyleTableEntry` (`0x50` bytes): includes chained override indices (`int32_t` at `+0x14` and `+0x18`) used by `ResolveEntryIndex` and the target `float m_fModifierFactor` field at `+0x40`.
 * 
 * Algorithm & Side Effects:
 * The method calls `ResolveEntryIndex(nEntryIndex, pCreature)` to follow any creature-dependent redirections. If the resolved index satisfies `0 <= nResolvedIndex < m_nEntryCount`, it returns `m_pEntries[nResolvedIndex].m_fModifierFactor` on the x87 FPU stack (`ST(0)`). Otherwise, it falls back to `m_pEntries[0].m_fModifierFactor` (`+0x40` of row 0). The function is read-only and has no side effects.
 * 
 * Edge Cases & Codegen:
 * Callers must ensure `m_pEntries` is non-null with at least one default entry at index 0 when out-of-range indices are queried. Under MSVC 7.1 `/O2`, indexing the 80-byte stride compiles to `lea edx, [eax+eax*4]; shl edx, 4` followed by `fld DWORD PTR [edx+eax+0x40]`, while the fallback emits `fld DWORD PTR [ecx+0x40]` with `ret 8`.
 */

#include "je_common.h"

class CGameCreature;

struct CStyleTableEntry {
    uint8_t m_aHeader[0x14];
    int32_t m_nOverrideIndexA;
    int32_t m_nOverrideIndexB;
    uint8_t m_aMiddle[0x24];
    float m_fModifierFactor;
    uint8_t m_aTrailer[0x0C];
};

class CStyleTable {
public:
    CStyleTableEntry* m_pEntries;
    int32_t m_nEntryCount;

    int32_t ResolveEntryIndex(int32_t nEntryIndex, CGameCreature* pCreature);
    float GetModifierFactor(int32_t nEntryIndex, CGameCreature* pCreature);
};

float CStyleTable::GetModifierFactor(int32_t nEntryIndex, CGameCreature* pCreature) {
    int32_t nResolvedIndex = ResolveEntryIndex(nEntryIndex, pCreature);
    if (nResolvedIndex >= 0 && nResolvedIndex < m_nEntryCount) {
        return m_pEntries[nResolvedIndex].m_fModifierFactor;
    }
    return m_pEntries[0].m_fModifierFactor;
}
