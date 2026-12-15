// Function: je_anim_004e6570
// Address:  0x004e6570 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:46:41.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e6570
/*
 * Notes:
 * Virtual attribute getter override on a derived creature class (`CGameCreature::GetAttributeValue`, `__thiscall`, 1 stack parameter `int nAttribute`). It first invokes the base-class implementation (`CGameCreatureBase::GetAttributeValue`), which dispatches core attributes 0 through 3 via vtable slots `+0xe0`..`+0xec` and returns 0 for out-of-range indices. It then switches on `nAttribute` to handle the three extended social/conversation attributes stored directly on the derived instance: case 4 reads `m_nCharm` at `+0x93c`, case 5 reads `m_nIntuition` at `+0x940`, and case 6 reads `m_nIntimidation` at `+0x944`. Each overridden value is clamped to a lower bound of 1 (`(val < 1) ? 1 : val`), ensuring dialogue and skill checks never observe a zero or negative social attribute even after penalties. Any other attribute index falls through and returns the unmodified base-class result. Compiler codegen: MSVC 7.1 `/O2` lowers the 3-case switch into a subtractive chain (`sub ecx, 4 / 1 / 1`), tail-merges the three per-case ternary clamps into a single shared `cmp esi, 1; mov eax, 1; jl done; mov eax, esi` epilogue block while preserving the base return value in `eax` across the `default` branch, and keeps the loaded attribute in `esi` because `eax` remains live for the default return path.
 */

#include "je_common.h"

class CGameCreatureBase {
public:
    int GetAttributeValue(int nAttribute);
};

class CGameCreature : public CGameCreatureBase {
public:
    unsigned char m_pad000[0x93C];
    int m_nCharm;
    int m_nIntuition;
    int m_nIntimidation;

    int GetAttributeValue(int nAttribute);
};

int CGameCreature::GetAttributeValue(int nAttribute) {
    int nValue = CGameCreatureBase::GetAttributeValue(nAttribute);
    switch (nAttribute) {
    case 4:
        return (m_nCharm < 1) ? 1 : m_nCharm;
    case 5:
        return (m_nIntuition < 1) ? 1 : m_nIntuition;
    case 6:
        return (m_nIntimidation < 1) ? 1 : m_nIntimidation;
    default:
        break;
    }
    return nValue;
}
