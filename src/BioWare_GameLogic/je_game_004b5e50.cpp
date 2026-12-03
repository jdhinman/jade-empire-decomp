// Function: je_game_004b5e50
// Address:  0x004b5e50 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:59.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b5e50
/*
 * Notes:
 * Purpose: Member serialization routine (BioWare_GameLogic.cpp, 135 bytes) that saves a derived game object's state into a GFF structure. It first calls the base-class save method je_game_004d8840(pGff, pStruct); if the base save returns 0 (failure), it immediately aborts and returns 0. Otherwise, it performs sparse GFF serialization for two 32-bit IEEE-754 float fields, omitting default-zero values to keep save files compact.
 * 
 * Struct Layout & Offsets:
 * - this+0x00..+0x3F: Base class state serialized by je_game_004d8840.
 * - this+0x40 (float m_fField40): First optional float field; written via pGff->WriteFieldFLOAT(pStruct, fFirst, fieldName1) (je_res_00652710) when non-zero. Its return status is intentionally ignored.
 * - this+0x44 (float m_fField44): Second optional float field; if equal to 0.0f, returns 1 (success), otherwise tail-returns pGff->WriteFieldFLOAT(pStruct, fSecond, fieldName2).
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale:
 * - Uses __thiscall (ecx = this, callee cleans 8 bytes via ret 0x8) taking (CResGFF* pGff, CResStruct* pStruct). Saved callee registers are ebx (pGff), esi (this), and edi (pStruct).
 * - Comparing against 0.0f prevents MSVC 2003 from folding equality into an integer cmp (because IEEE-754 +0.0f == -0.0f), forcing x87 fld DWORD PTR ds:<addr> + fucompp + fnstsw ax + test ah, 0x44.
 * - Copying each member float into a local float variable causes MSVC to reuse the dead incoming stack parameter slot [esp+0x14] via mov reg, [esi+0x40/0x44]; mov [esp+0x14], reg before fld and push.
 * 
 * Edge Cases:
 * - Negative zero (-0.0f) compares equal to 0.0f under fucompp (C3=1, C2=0 -> odd parity) and is skipped like +0.0f.
 * - NaN sets C3=1, C2=1 (even parity), so NaN is treated as non-zero and serialized.
 * - Failure of the first WriteFieldFLOAT call does not short-circuit saving m_fField44, whereas the second call's return value becomes the overall return code.
 */

#include "je_common.h"

struct CResStruct;
struct CResGFF {
    int WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szField);
};

struct CGameObjectBase {
    uint8_t m_pad[0x40];
    int SaveBase(CResGFF* pGff, CResStruct* pStruct);
};

struct CGameObjectDerived : public CGameObjectBase {
    float m_fField40;
    float m_fField44;

    int sub_004b5e50(CResGFF* pGff, CResStruct* pStruct);
};

int CGameObjectDerived::sub_004b5e50(CResGFF* pGff, CResStruct* pStruct) {
    if (!SaveBase(pGff, pStruct)) {
        return 0;
    }
    float fFirst = m_fField40;
    if (fFirst != 0.0f) {
        pGff->WriteFieldFLOAT(pStruct, fFirst, "Field1");
    }
    float fSecond = m_fField44;
    if (fSecond == 0.0f) {
        return 1;
    }
    return pGff->WriteFieldFLOAT(pStruct, fSecond, "Field2");
}
