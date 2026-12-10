// Function: je_crt_00456550
// Address:  0x00456550 (245 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:52:22.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456550
/*
 * Notes:
 * CCombatModifierState::Save (VA 0x00456550, Engine_Runtime_CRT.cpp) serializes a creature's active combat modifier state block to a GFF save structure, delegating base fields first and then writing only non-zero combat modifier overrides.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CCombatModifierState instance (derived from CCombatModifierBase).
 * - pRes ([esp+4]): target CResGFF* writer (ret 0x8).
 * - pStruct ([esp+8]): destination CResStruct* node.
 * - +0x18 (float m_fTimeFactor): written as "TIMEFACTOR" via WriteFieldFLOAT (0x00652710).
 * - +0x1C (float m_fDamage): written as "DAMAGE".
 * - +0x20 (float m_fSwing): written as "SWING".
 * - +0x24 (float m_fDazed): written as "DAZED".
 * - +0x28 (int32_t m_nInvulnerable): written as "INVUL" via WriteFieldINT (0x00652650).
 * - +0x2C (int32_t m_nVulnerable): written as "VUL".
 * 
 * Algorithm & Side Effects:
 * 1. Calls CCombatModifierBase::SaveBase(pRes, pStruct) (0x00456360).
 * 2. Compares each of the four float modifiers against 0.0f via x87 fucompp and each of the two integer flags against 0, omitting fields equal to their zero default.
 * 3. Always returns 1 (success).
 * 
 * Compiler Codegen Notes:
 * Inline default-suppressing wrappers WriteFieldFLOATIfNotDefault and WriteFieldINTIfNotDefault reproduce MSVC 7.1's exact GPR float-bit spilling into the dead pStruct parameter slot [esp+0x14] and fnstsw ax clobber reloads across all 86 instructions.
 */

#include "je_common.h"

class CResStruct;

class CResGFF {
public:
    int32_t WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szFieldName);
    int32_t WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szFieldName);

    void WriteFieldINTIfNotDefault(CResStruct* pStruct, int32_t nValue, const char* szFieldName, int32_t nDefault = 0) {
        if (nValue != nDefault) {
            WriteFieldINT(pStruct, nValue, szFieldName);
        }
    }

    void WriteFieldFLOATIfNotDefault(CResStruct* pStruct, float fValue, const char* szFieldName, float fDefault = 0.0f) {
        if (fValue != fDefault) {
            WriteFieldFLOAT(pStruct, fValue, szFieldName);
        }
    }
};

class CCombatModifierBase {
public:
    void SaveBase(CResGFF* pRes, CResStruct* pStruct);
};

class CCombatModifierState : public CCombatModifierBase {
public:
    uint8_t m_pad00[0x18];
    float m_fTimeFactor;
    float m_fDamage;
    float m_fSwing;
    float m_fDazed;
    int32_t m_nInvulnerable;
    int32_t m_nVulnerable;

    int32_t Save(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CCombatModifierState::Save(CResGFF* pRes, CResStruct* pStruct) {
    SaveBase(pRes, pStruct);
    pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fTimeFactor, "TIMEFACTOR");
    pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fDamage, "DAMAGE");
    pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fSwing, "SWING");
    pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fDazed, "DAZED");
    pRes->WriteFieldINTIfNotDefault(pStruct, m_nInvulnerable, "INVUL");
    pRes->WriteFieldINTIfNotDefault(pStruct, m_nVulnerable, "VUL");
    return 1;
}
