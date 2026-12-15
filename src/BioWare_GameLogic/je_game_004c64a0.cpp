// Function: je_game_004c64a0
// Address:  0x004c64a0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:57:06.460Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c64a0
/*
 * Notes:
 * CCreature::GetDrunkBase (0x004c64a0, 65 bytes, BioWare_GameLogic.cpp / CCreature.h:1047) returns a creature's base drunkenness stat in the BioWare Aurora/Odyssey engine.
 * 
 * Signature & ABI:
 * - __thiscall member of CCreature (this in ECX, 0 stack args), returning int32_t in EAX.
 * 
 * Key struct offsets:
 * - CCreature+0x1C (m_pStaticResObject): CResCreature* pointing to the creature's static resource template.
 * - CCreature+0x7C8 (m_bOverrideDrunkBase): 32-bit flag enabling a per-instance base drunk stat override.
 * - CCreature+0x7CC (m_nDrunkBaseOverride): 32-bit override value returned when the flag is non-zero.
 * - CResCreature+0xE4 (m_nDrunkBase): 32-bit default base drunk stat stored on the static resource object.
 * - g_pExoBase (0x0076c588)+0x08 (m_pExoDebug): CExoDebug* for runtime assertions.
 * 
 * Algorithm & edge cases:
 * 1. If m_bOverrideDrunkBase != 0, returns m_nDrunkBaseOverride immediately without dereferencing m_pStaticResObject.
 * 2. Otherwise checks m_pStaticResObject == NULL; if NULL, calls g_pExoBase->m_pExoDebug->Assert(1047, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetDrunkBase() Static CResObject NULL").
 * 3. Reloads m_pStaticResObject and returns m_pStaticResObject->m_nDrunkBase (dereferencing NULL if execution continues past the assert).
 * 
 * Codegen: MSVC 7.1 (/O2 /Oy) preserves `this` in ESI across the Assert call and emits an inline early return for the override branch.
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
    uint8_t m_pad00[0xE4];
    int32_t m_nDrunkBase;
};

class CCreature {
public:
    uint8_t m_pad00[0x1C];
    CResCreature* m_pStaticResObject;
    uint8_t m_pad20[0x7A8];
    int32_t m_bOverrideDrunkBase;
    int32_t m_nDrunkBaseOverride;

    int32_t GetDrunkBase();
};

int32_t CCreature::GetDrunkBase() {
    if (m_bOverrideDrunkBase != 0) {
        return m_nDrunkBaseOverride;
    }

    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x417,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetDrunkBase() Static CResObject NULL");
    }

    return m_pStaticResObject->m_nDrunkBase;
}
