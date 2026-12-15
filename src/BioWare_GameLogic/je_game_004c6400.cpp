// Function: je_game_004c6400
// Address:  0x004c6400 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:56:55.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6400
/*
 * Notes:
 * CCreature::GetChiBase (VA 0x004C6400, 65 bytes) is a __thiscall gameplay attribute accessor defined in CCreature.h (line 1045) within BioWare_GameLogic.cpp. It returns a creature's base Chi stat, using either an instance-specific override or the creature template's static CResObject value.
 * 
 * Struct layout (this in ECX): +0x1C `CCreatureStaticResObject* m_pStaticResObject` (which holds `int m_nChiBase` at +0xDC), +0x7B8 `int m_bUseOverrideChiBase`, and +0x7BC `int m_nOverrideChiBase`.
 * 
 * Algorithm and side effects: Checks `m_bUseOverrideChiBase`; if non-zero, immediately returns `m_nOverrideChiBase` in EAX. Otherwise checks `m_pStaticResObject`; if NULL, triggers `g_pExoBase->m_pExoDebug->Assert(1045, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetChiBase() Static CResObject NULL")` via `g_pExoBase` (0x0076C588, `m_pExoDebug` at +0x08, `Assert` at 0x006531F0). Finally reloads `m_pStaticResObject` and returns `m_pStaticResObject->m_nChiBase` in EAX.
 * 
 * Edge cases and compiler codegen: Non-mutating accessor; assumes `m_pStaticResObject` is non-null whenever no override is active (the assert does not early-return). Under MSVC .NET 2003 (/O2 /Oy), `esi` holds `this` across the conditional assert call, reloading `[esi+0x1C]` into `ecx` afterward to read `[ecx+0xDC]`, matching all 19 instructions with zero stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CCreatureStaticResObject {
    unsigned char m_pad00[0xDC];
    int m_nChiBase;
};

class CCreature {
public:
    unsigned char m_pad00[0x1C];
    CCreatureStaticResObject* m_pStaticResObject;
    unsigned char m_pad20[0x798];
    int m_bUseOverrideChiBase;
    int m_nOverrideChiBase;

    int GetChiBase() const;
};

int CCreature::GetChiBase() const
{
    if (m_bUseOverrideChiBase) {
        return m_nOverrideChiBase;
    }
    if (!m_pStaticResObject) {
        g_pExoBase->m_pExoDebug->Assert(
            1045,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetChiBase() Static CResObject NULL");
    }
    return m_pStaticResObject->m_nChiBase;
}
