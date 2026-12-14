// Function: je_crt_00405120
// Address:  0x00405120 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:35:35.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405120
/*
 * Notes:
 * Subsystem & Role:
 * `CStyleTable::GetExtendedScale` is a `__thiscall` table-lookup accessor in the Aurora engine's runtime data-table layer (`Engine_Runtime_CRT.cpp`) that retrieves a floating-point parameter at offset `+0x10` from an 80-byte (`0x50`) table record after resolving creature-specific override indices.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CStyleTable`, which stores a contiguous array pointer `m_pEntries` at `+0x00` and a signed 32-bit element count `m_nEntryCount` at `+0x04`.
 * - `nEntryIndex` (`[esp+0x4]`): requested signed 32-bit row index into `m_pEntries`.
 * - `pCreature` (`[esp+0x8]`): optional `CGameCreature*` context forwarded to `ResolveEntryIndex`.
 * - `CStyleTableEntry` (`0x50` bytes): contains `m_fBaseScale` (`float` at `+0x0C`), `m_fExtendedScale` (`float` at `+0x10`), and two chained override indices (`int32_t` at `+0x14` and `+0x18`) used during index resolution.
 * 
 * Algorithm & Side Effects:
 * The method delegates to `ResolveEntryIndex(nEntryIndex, pCreature)` to apply creature-conditional row redirections. If the resolved index satisfies `0 <= nResolvedIndex < m_nEntryCount`, it returns `m_pEntries[nResolvedIndex].m_fExtendedScale` on the x87 FPU stack (`ST(0)`). Otherwise, it falls back to `m_pEntries[0].m_fBaseScale` (`+0x0C` of row 0). The function is read-only and has no side effects.
 * 
 * Edge Cases & Codegen:
 * Notably, the out-of-bounds fallback reads offset `+0x0C` of entry 0 rather than `+0x10`, matching sibling accessor code in this table. Callers must ensure `m_pEntries` is non-null with at least one valid default row when an invalid index is passed. Under MSVC 7.1 `/O2`, the 80-byte stride compiles to `lea edx, [eax+eax*4]; shl edx, 4` followed by an x87 `fld DWORD PTR [edx+eax+0x10]` and `ret 8`.
 */

#include "je_common.h"

class CGameCreature;

struct CStyleTableEntry {
    uint8_t m_aHeader[0x0C];
    float m_fBaseScale;
    float m_fExtendedScale;
    int32_t m_nOverrideIndexA;
    int32_t m_nOverrideIndexB;
    uint8_t m_aData[0x34];
};

class CStyleTable {
public:
    CStyleTableEntry* m_pEntries;
    int32_t m_nEntryCount;

    int32_t ResolveEntryIndex(int32_t nEntryIndex, CGameCreature* pCreature);
    float GetExtendedScale(int32_t nEntryIndex, CGameCreature* pCreature);
};

float CStyleTable::GetExtendedScale(int32_t nEntryIndex, CGameCreature* pCreature) {
    int32_t nResolvedIndex = ResolveEntryIndex(nEntryIndex, pCreature);
    if (nResolvedIndex >= 0 && nResolvedIndex < m_nEntryCount) {
        return m_pEntries[nResolvedIndex].m_fExtendedScale;
    }
    return m_pEntries[0].m_fBaseScale;
}
