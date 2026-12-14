// Function: je_game_004b61a0
// Address:  0x004b61a0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:46:53.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b61a0
/*
 * Notes:
 * CCreature::GetDecalTint returns a pointer (or reference) to the creature's decal tint color stored inside its static resource object (`CCreature.h` line 1041, BioWare_GameLogic.cpp).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CCreature*` instance holding `CCreatureStaticResObject* m_pStaticResObject` at offset `+0x1C`.
 * - `CCreatureStaticResObject`: Static creature resource block storing the decal tint color (`m_vDecalTint`) at offset `+0xF0`.
 * - `g_pExoBase` (`0x0076C588`): Global engine base singleton containing `CExoDebug* m_pExoDebug` at offset `+0x8`.
 * - Return value (`EAX`): Pointer to `m_pStaticResObject->m_vDecalTint` (`m_pStaticResObject + 0xF0`).
 * 
 * Behavior & Invariants:
 * - Checks `m_pStaticResObject == NULL`. If null, fires a BioWare debug assertion via `g_pExoBase->m_pExoDebug->Assert(1041, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetDecalTint() Static CResObject NULL")` (`0x006531F0`).
 * - Reloads `m_pStaticResObject` and returns `(char*)m_pStaticResObject + 0xF0`.
 * 
 * Codegen Notes:
 * - Straightforward `if (m_pStaticResObject == 0)` assertion followed by `&m_pStaticResObject->m_vDecalTint` emits `cmp DWORD PTR [esi+0x1c], 0`, `push 0x411`, and `mov eax, [esi+0x1c]; add eax, 0xf0` across all 14 instructions.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_pad00;
    uint32_t m_pad04;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CCreatureStaticResObject {
    unsigned char m_pad00[0xF0];
    Vector4 m_vDecalTint;
};

class CCreature {
public:
    unsigned char m_pad00[0x1C];
    CCreatureStaticResObject* m_pStaticResObject;

    Vector4* GetDecalTint();
};

Vector4* CCreature::GetDecalTint() {
    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            1041,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetDecalTint() Static CResObject NULL"
        );
    }
    return &m_pStaticResObject->m_vDecalTint;
}
