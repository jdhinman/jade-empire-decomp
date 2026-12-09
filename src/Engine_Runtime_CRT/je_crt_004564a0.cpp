// Function: je_crt_004564a0
// Address:  0x004564a0 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:45:29.928Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004564a0
/*
 * Notes:
 * CCombatModifierState::LoadFromGFF (0x004564a0, 169 bytes, __thiscall, 2 stack args, ret 0x8) deserializes combat-modifier state attributes from an Aurora GFF struct after delegating base-class deserialization to CCombatStateBase::LoadFromGFF (0x004562d0).
 * 
 * Parameters & object layout:
 * - pRes (CResGFF*, [esp+4]): GFF reader instance providing ReadFieldFLOAT (0x00651c70) and ReadFieldINT (0x00651bf0).
 * - pStruct (CResStruct*, [esp+8]): source GFF struct handle.
 * - CCombatModifierState (inherits 0x18-byte CCombatStateBase):
 *   - +0x18: float m_fTimeFactor ("TIMEFACTOR", default 0.0f)
 *   - +0x1C: float m_fDamage ("DAMAGE", default 0.0f)
 *   - +0x20: float m_fSwing ("SWING", default 0.0f)
 *   - +0x24: float m_fDazed ("DAZED", default 0.0f)
 *   - +0x28: int m_nInvul ("INVUL", default 0)
 *   - +0x2C: int m_nVul ("VUL", default 0)
 * 
 * Algorithm & side effects:
 * 1. Calls CCombatStateBase::LoadFromGFF(pRes, pStruct) to populate the base state fields.
 * 2. Sequentially reads TIMEFACTOR, DAMAGE, SWING, and DAZED via ReadFieldFLOAT (storing x87 ST(0) results via fstp) and INVUL and VUL via ReadFieldINT.
 * 3. Always returns 1 regardless of individual field presence (the out-param bSuccess is ignored).
 * 
 * Compiler codegen:
 * - Because pStruct is loaded into EDI at prologue and never reloaded from the stack, MSVC 7.1 reuses the dead pStruct argument slot ([esp+0x14], addressed as [esp+0x18] after pushing the default argument 0) for `&bSuccess`, achieving a zero-byte local stack frame.
 */

#include "je_common.h"

struct CResStruct;

struct CResGFF {
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szFieldID, int* pbSuccess, float fDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* szFieldID, int* pbSuccess, int nDefault);
};

struct CCombatStateBase {
    uint8_t m_pad00[0x18];

    int LoadFromGFF(CResGFF* pRes, CResStruct* pStruct);
};

struct CCombatModifierState : CCombatStateBase {
    float m_fTimeFactor; // +0x18
    float m_fDamage;     // +0x1C
    float m_fSwing;      // +0x20
    float m_fDazed;      // +0x24
    int m_nInvul;        // +0x28
    int m_nVul;          // +0x2C

    int LoadFromGFF(CResGFF* pRes, CResStruct* pStruct);
};

int CCombatModifierState::LoadFromGFF(CResGFF* pRes, CResStruct* pStruct) {
    CCombatStateBase::LoadFromGFF(pRes, pStruct);

    int bSuccess;
    m_fTimeFactor = pRes->ReadFieldFLOAT(pStruct, "TIMEFACTOR", &bSuccess, 0.0f);
    m_fDamage = pRes->ReadFieldFLOAT(pStruct, "DAMAGE", &bSuccess, 0.0f);
    m_fSwing = pRes->ReadFieldFLOAT(pStruct, "SWING", &bSuccess, 0.0f);
    m_fDazed = pRes->ReadFieldFLOAT(pStruct, "DAZED", &bSuccess, 0.0f);
    m_nInvul = pRes->ReadFieldINT(pStruct, "INVUL", &bSuccess, 0);
    m_nVul = pRes->ReadFieldINT(pStruct, "VUL", &bSuccess, 0);

    return 1;
}
