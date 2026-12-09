// Function: je_game_004f5270
// Address:  0x004f5270 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:28:20.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5270
/*
 * Notes:
 * CSpellProjectileObject::SaveProjectileToGFF serializes a spell projectile object's base fields and optional spell ID, desired position vector, and desired target object handle into a GFF structure.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, saved in `esi`): `CSpellProjectileObject*` deriving from `CGameObjectBase` (`SaveToGFF` at `0x4d8840`), with `unsigned int m_nSpellId` at `+0x2EC`, `Vector3 m_vDesiredPos` at `+0x2F0`, and `unsigned int m_oidDesiredTarget` at `+0x2FC`.
 * - `pGFF` (`[esp+0x4]`, in `ebx`): `CResGFF*` exposing `WriteFieldDWORD` (`0x652600`) and `WriteFieldVector` (`0x652aa0`).
 * - `pStruct` (`[esp+0x8]`, in `edi`): target `CResStruct*`.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `bResult = 0` and calls `CGameObjectBase::SaveToGFF(pGFF, pStruct)`. If that fails, returns `0`.
 * 2. If `m_nSpellId != 0`, writes `"SpellId"` via `WriteFieldDWORD`.
 * 3. Compares `m_vDesiredPos` against a local zero `Vector3(0, 0, 0)` using `Vector3Equals` (`0x5c2930`); if non-zero, writes `"DesiredPos"` via `WriteFieldVector`.
 * 4. If `m_oidDesiredTarget == g_nInvalidObjectId` (`0x6e832c`), sets `bResult = 1`; otherwise writes `"DesiredTarget"` via `WriteFieldDWORD` and stores its status into `bResult`.
 * 
 * Edge Cases and Compiler Details:
 * - Assigning `bResult` on both arms of the final `if / else` keeps `bResult = 0` live in `ebp` across `SaveToGFF`, preventing MSVC 7.1 from shrink-wrapping `push ebp` while still reusing `ebp` for `&m_vDesiredPos` and tail-duplicating all three epilogues cleanly.
 */

#include "je_common.h"

struct CResStruct;

struct CResGFF {
    int WriteFieldDWORD(CResStruct* pStruct, unsigned int nValue, const char* szField);
    int WriteFieldVector(CResStruct* pStruct, const Vector3& vValue, const char* szField);
};

extern unsigned int g_nInvalidObjectId;

int __cdecl Vector3Equals(const Vector3& a, const Vector3& b);

struct CGameObjectBase {
    int SaveToGFF(CResGFF* pGFF, CResStruct* pStruct);
};

class CSpellProjectileObject : public CGameObjectBase {
public:
    unsigned char m_pad00[0x2ec];
    unsigned int m_nSpellId;
    Vector3 m_vDesiredPos;
    unsigned int m_oidDesiredTarget;

    int SaveProjectileToGFF(CResGFF* pGFF, CResStruct* pStruct);
};

int CSpellProjectileObject::SaveProjectileToGFF(CResGFF* pGFF, CResStruct* pStruct) {
    int bResult = 0;
    if (CGameObjectBase::SaveToGFF(pGFF, pStruct)) {
        if (m_nSpellId != 0) {
            pGFF->WriteFieldDWORD(pStruct, m_nSpellId, "SpellId");
        }

        Vector3 vZero;
        vZero.x = 0.0f;
        vZero.y = 0.0f;
        vZero.z = 0.0f;
        if (!Vector3Equals(m_vDesiredPos, vZero)) {
            pGFF->WriteFieldVector(pStruct, m_vDesiredPos, "DesiredPos");
        }

        if (m_oidDesiredTarget == g_nInvalidObjectId) {
            bResult = 1;
        } else {
            bResult = pGFF->WriteFieldDWORD(pStruct, m_oidDesiredTarget, "DesiredTarget");
        }
    }
    return bResult;
}
