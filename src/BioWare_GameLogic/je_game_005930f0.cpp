// Function: je_game_005930f0
// Address:  0x005930f0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:37:34.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005930f0
/*
 * Notes:
 * Role & Subsystem:
 * Lexicographical three-way comparator method CEffectSortKey::Compare in BioWare_GameLogic.cpp. Compares another object's four unsigned 32-bit key fields against `this` to establish a strict weak ordering (returning -1, 0, or +1) suitable for sorting or binary tree insertion.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): const CEffectSortKey*
 * - pOther ([ESP+0x04], const CEffectSortKey*): object to compare against `this`.
 * - Key unsigned 32-bit fields compared in descending precedence:
 *   - +0x10: unsigned int m_nPriority
 *   - +0x14: unsigned int m_nCategory
 *   - +0x1C: unsigned int m_nSubtype
 *   - +0x24: unsigned int m_nInstanceId
 * 
 * Algorithm & Side Effects:
 * 1. Compares `pOther->m_nPriority` against `this->m_nPriority` (unsigned); returns -1 if `pOther < this`, +1 if `pOther > this`.
 * 2. Repeats the exact unsigned `<` / `>` checks in order for `+0x14` (`m_nCategory`), `+0x1C` (`m_nSubtype`), and `+0x24` (`m_nInstanceId`).
 * 3. If all four fields are equal, returns 0. Pure const method with no side effects.
 * 
 * Edge Cases & Codegen Details:
 * - Assumes `pOther` and `this` are non-NULL; comparisons are strictly unsigned (`jb`/`ja`/`jae`/`jbe`), so values >= 0x80000000 sort greater than smaller positive values.
 * - Compiled with MSVC 7.1 (/O2): uses __thiscall (`ret 0x4`), preserves ESI, shares the `-1` (`or eax, -1; pop esi; ret 4`) and `+1` (`mov eax, 1; pop esi; ret 4`) epilogues across fields, and folds the final `+0x24` comparison into `cmp ecx, eax; ja return_neg1; sbb eax, eax; neg eax` to produce +1 when `this < pOther` and 0 when equal.
 */

#include "je_common.h"

class CEffectSortKey {
public:
    unsigned char m_pad00[0x10];
    unsigned int m_nPriority;
    unsigned int m_nCategory;
    unsigned int m_nPad18;
    unsigned int m_nSubtype;
    unsigned int m_nPad20;
    unsigned int m_nInstanceId;

    int Compare(const CEffectSortKey* pOther) const;
};

int CEffectSortKey::Compare(const CEffectSortKey* pOther) const {
    if (pOther->m_nPriority < m_nPriority) return -1;
    if (pOther->m_nPriority > m_nPriority) return 1;
    if (pOther->m_nCategory < m_nCategory) return -1;
    if (pOther->m_nCategory > m_nCategory) return 1;
    if (pOther->m_nSubtype < m_nSubtype) return -1;
    if (pOther->m_nSubtype > m_nSubtype) return 1;
    if (pOther->m_nInstanceId < m_nInstanceId) return -1;
    if (pOther->m_nInstanceId > m_nInstanceId) return 1;
    return 0;
}
