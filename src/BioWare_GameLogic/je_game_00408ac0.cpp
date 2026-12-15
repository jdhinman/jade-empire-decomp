// Function: je_game_00408ac0
// Address:  0x00408ac0 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:07:45.501Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408ac0
/*
 * Notes:
 * Role & Subsystem:
 * CCreature::GetAppearanceType() (BioWare_GameLogic.cpp / CCreature.h, VA 0x00408ac0, 58 bytes) returns the creature's appearance table row ID, using its per-instance override if non-negative or falling back to its static template resource object.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CCreature*`): Creature game object.
 *   - `+0x1c` (`m_pStaticResObject`): Pointer to `CCreatureStaticResObject` (creature template/blueprint data).
 *   - `+0x4cc` (`m_nAppearanceType`): Signed 32-bit instance appearance override (`< 0` means inherit from static template).
 * - `CCreatureStaticResObject`:
 *   - `+0xe8` (`m_nAppearanceType`): Default appearance ID stored in the static creature resource.
 * - `g_pExoBase` (`0x0076c588`): Core engine singleton (`+0x08` `CExoDebug* m_pDebug`, `Assert` at `0x006531f0`).
 * 
 * Algorithm & Edge Cases:
 * Loads `m_nAppearanceType` into `EAX`. If `>= 0`, returns it directly. Otherwise checks `m_pStaticResObject`; if null, raises `CExoDebug::Assert(1037, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetAppearanceType() Static CResObject")`, then returns `m_pStaticResObject->m_nAppearanceType`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 loads `[esi+0x4cc]` into `eax` up front so the fast path (`jge`) jumps directly to `pop esi; ret` without reloading, and shares the single epilogue with the fallback path.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CCreatureStaticResObject {
    unsigned char m_pad00[0xe8];
    int32_t m_nAppearanceType;
};

class CCreature {
public:
    unsigned char m_pad00[0x1c];
    CCreatureStaticResObject* m_pStaticResObject;
    unsigned char m_pad20[0x4ac];
    int32_t m_nAppearanceType;

    int32_t GetAppearanceType();
};

int32_t CCreature::GetAppearanceType() {
    if (m_nAppearanceType < 0) {
        if (m_pStaticResObject == 0) {
            g_pExoBase->m_pDebug->Assert(
                1037,
                "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
                "CCreature::GetAppearanceType() Static CResObject");
        }
        return m_pStaticResObject->m_nAppearanceType;
    }
    return m_nAppearanceType;
}
