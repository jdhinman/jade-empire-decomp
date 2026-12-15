// Function: je_game_004c6450
// Address:  0x004c6450 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:56:52.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6450
/*
 * Notes:
 * Role & Subsystem:
 * `CCreature::GetFocusBase` (`BioWare_GameLogic.cpp`, originally defined inline in `CCreature.h` line 1046) retrieves a creature's base Focus stat in Jade Empire's combat and character attribute system.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CCreature`:
 *   - `+0x01C`: `m_pStaticResObject` (`CResCreature*`), pointer to the creature's immutable blueprint resource template.
 *   - `+0x7C0`: `m_bOverrideFocusBase` (`int` boolean flag), non-zero when this creature instance overrides its template base Focus value.
 *   - `+0x7C4`: `m_nFocusBase` (`int`), instance-specific base Focus override value.
 * - `CResCreature`:
 *   - `+0x0E0`: `m_nFocusBase` (`int`), default base Focus attribute from the creature template.
 * 
 * Algorithm & Side Effects:
 * Checks `m_bOverrideFocusBase` at `+0x7C0`; if non-zero, immediately returns the instance override `m_nFocusBase` at `+0x7C4`. Otherwise checks `m_pStaticResObject` at `+0x1C` and, if `NULL`, logs an assertion failure via `g_pExoBase->m_pcExoDebug->Assert(1046, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetFocusBase() Static CResObject NULL")`, then dereferences `m_pStaticResObject->m_nFocusBase` at `+0xE0`.
 * 
 * Edge Cases & Codegen Notes:
 * The assertion does not abort execution; a `NULL` `m_pStaticResObject` will still be dereferenced at `+0xE0` after `Assert` returns. MSVC 7.1 `/O2 /Oy` preserves `this` in `ESI` across the `Assert` call and reloads `m_pStaticResObject` into `ECX` afterwards, yielding an exact 19-instruction match.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    uint32_t m_nReserved0;
    uint32_t m_nReserved4;
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

struct CResCreature {
    uint8_t m_pad00[0xE0];
    int m_nFocusBase;
};

struct CCreature {
    uint8_t m_pad00[0x1C];
    CResCreature* m_pStaticResObject;
    uint8_t m_pad20[0x7A0];
    int m_bOverrideFocusBase;
    int m_nFocusBase;

    int GetFocusBase();
};

int CCreature::GetFocusBase() {
    if (m_bOverrideFocusBase) {
        return m_nFocusBase;
    }
    if (!m_pStaticResObject) {
        g_pExoBase->m_pcExoDebug->Assert(
            1046,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetFocusBase() Static CResObject NULL");
    }
    return m_pStaticResObject->m_nFocusBase;
}
