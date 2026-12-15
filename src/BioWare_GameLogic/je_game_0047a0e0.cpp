// Function: je_game_0047a0e0
// Address:  0x0047a0e0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:14:22.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a0e0
/*
 * Notes:
 * Subsystem: Creature / RPG gameplay logic (BioWare_GameLogic.cpp, inline getter originating from c:\backup\bioware\jadepc\warriors\CCreature.h line 1065 / 0x429).
 * 
 * Role: CCreature::GetAutoBalance retrieves the static auto-balance flag/value from the creature's backing CResCreature static resource template (m_pResObject), asserting via CExoDebug if the resource pointer is NULL.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CCreature* instance; offset +0x1c holds CResCreature* m_pResObject (static creature template resource).
 * - CResCreature+0x324: int m_nAutoBalance (auto-balance configuration value for the creature template).
 * - g_pExoBase: Global engine base singleton; offset +0x8 holds CExoDebug* for assertion reporting.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether this->m_pResObject (+0x1c) is NULL.
 * 2. If NULL, invokes g_pExoBase->m_pExoDebug->Assert(0x429, "c:\backup\bioware\jadepc\warriors\CCreature.h", "CCreature::GetAutoBalance() Static CResObject NULL") (__thiscall, 3 stack arguments).
 * 3. Loads and returns m_pResObject->m_nAutoBalance (+0x324) in EAX.
 * 
 * Edge Cases & Codegen:
 * If m_pResObject is NULL and the assertion handler returns normally, the subsequent dereference of [m_pResObject+0x324] will fault unless Assert repairs or aborts execution. MSVC 7.1 (/O2 /Oy) preserves this in esi, performs tail-duplication of the return load and epilogue (pop esi; ret) across both paths, using ecx to reload m_pResObject after the Assert call and edx on the non-null fast path.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad0[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CResCreature {
    unsigned char m_pad0[0x324];
    int m_nAutoBalance;
};

struct CCreature {
    unsigned char m_pad0[0x1c];
    CResCreature* m_pResObject;

    int GetAutoBalance();
};

int CCreature::GetAutoBalance() {
    if (m_pResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x429,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetAutoBalance() Static CResObject NULL"
        );
    }
    return m_pResObject->m_nAutoBalance;
}
