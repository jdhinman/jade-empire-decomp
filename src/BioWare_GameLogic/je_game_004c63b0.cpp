// Function: je_game_004c63b0
// Address:  0x004c63b0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:56:15.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c63b0
/*
 * Notes:
 * CCreature::GetHealthBase (0x004c63b0, 65 bytes, BioWare_GameLogic.cpp / CCreature.h:1044) returns a creature's base health value in the Aurora/Odyssey engine.
 * 
 * Signature & ABI:
 * - __thiscall member of CCreature (this in ECX, 0 stack args), returning int32_t in EAX.
 * 
 * Key struct offsets:
 * - CCreature+0x1C (m_pStaticResObject): CResCreature* pointing to the creature's static resource template.
 * - CCreature+0x7B0 (m_bOverrideHealthBase): 32-bit flag enabling a per-instance base health override.
 * - CCreature+0x7B4 (m_nHealthBaseOverride): 32-bit override health value returned when the flag is non-zero.
 * - CResCreature+0xD8 (m_nHealthBase): 32-bit default base health stored on the static resource object.
 * - g_pExoBase (0x0076c588)+0x08 (m_pExoDebug): CExoDebug* for runtime assertions.
 * 
 * Algorithm & edge cases:
 * 1. If m_bOverrideHealthBase != 0, returns m_nHealthBaseOverride immediately without dereferencing m_pStaticResObject.
 * 2. Otherwise checks m_pStaticResObject == NULL; if NULL, calls g_pExoBase->m_pExoDebug->Assert(1044, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetHealthBase() Static CResObject NULL").
 * 3. Reloads m_pStaticResObject and returns m_pStaticResObject->m_nHealthBase (dereferencing NULL if execution continues past the assert).
 * 
 * Codegen: MSVC 7.1 (/O2 /Oy) saves `this` in ESI across the Assert call and emits an inline early return for the override path.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CResCreature {
public:
    uint8_t m_pad00[0xD8];
    int32_t m_nHealthBase;
};

class CCreature {
public:
    uint8_t m_pad00[0x1C];
    CResCreature* m_pStaticResObject;
    uint8_t m_pad20[0x790];
    int32_t m_bOverrideHealthBase;
    int32_t m_nHealthBaseOverride;

    int32_t GetHealthBase();
};

int32_t CCreature::GetHealthBase() {
    if (m_bOverrideHealthBase != 0) {
        return m_nHealthBaseOverride;
    }

    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x414,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetHealthBase() Static CResObject NULL");
    }

    return m_pStaticResObject->m_nHealthBase;
}
