// Function: je_crt_00456bd0
// Address:  0x00456bd0 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:16:16.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456bd0
/*
 * Notes:
 * CSWSActionNode::Save (VA 0x00456bd0, Engine_Runtime_CRT.cpp) serializes a queued server-side object action node into a GFF structure, omitting any fields whose values equal their zero default to keep save-game files compact.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CSWSActionNode instance.
 * - pRes ([esp+4]): target CResGFF* writer.
 * - pStruct ([esp+8]): destination CResStruct* node within the GFF archive.
 * - +0x00 (uint32_t m_nActionId): action type identifier, written as "ActionId" via WriteFieldDWORD (0x00652600).
 * - +0x04 (uint16_t m_nGroupId): action group identifier, written as "GroupId" via WriteFieldWORD (0x006525b0).
 * - +0x08 (uint32_t m_oidTargetArea): target area object ID, written as "Target_Area".
 * - +0x0C..+0x14 (Vector3 m_vTargetLocation): target coordinates (x, y, z), written as "Target_LocX", "Target_LocY", "Target_LocZ" via WriteFieldFLOAT (0x00652710).
 * - +0x18 (uint32_t m_oidTargetObject): target object ID, written as "Target_Object".
 * 
 * Algorithm & Side Effects:
 * Checks each field against its zero default (0 for integer fields, 0.0f via x87 fucompp for float coordinates) and writes only non-default fields to pStruct in the order ActionId, GroupId, Target_Area, Target_Object, Target_LocX, Target_LocY, Target_LocZ. Always returns 1 (success).
 * 
 * Compiler Codegen Notes:
 * Inline default-suppressing wrappers WriteFieldDWORDIfNotDefault / WriteFieldWORDIfNotDefault / WriteFieldFLOATIfNotDefault cause MSVC 7.1 (/O2) to copy each float into a GPR and spill it into the dead pStruct parameter slot [esp+0x14] before loading it onto the x87 stack, matching the exact GPR spilling and fnstsw ax clobber reload behavior.
 */

#include "je_common.h"

class CResStruct;

class CResGFF {
public:
    int32_t WriteFieldWORD(CResStruct* pStruct, uint16_t nValue, const char* szFieldName);
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szFieldName);
    int32_t WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szFieldName);

    void WriteFieldDWORDIfNotDefault(CResStruct* pStruct, uint32_t nValue, const char* szFieldName, uint32_t nDefault = 0) {
        if (nValue != nDefault) {
            WriteFieldDWORD(pStruct, nValue, szFieldName);
        }
    }

    void WriteFieldWORDIfNotDefault(CResStruct* pStruct, uint16_t nValue, const char* szFieldName, uint16_t nDefault = 0) {
        if (nValue != nDefault) {
            WriteFieldWORD(pStruct, nValue, szFieldName);
        }
    }

    void WriteFieldFLOATIfNotDefault(CResStruct* pStruct, float fValue, const char* szFieldName, float fDefault = 0.0f) {
        if (fValue != fDefault) {
            WriteFieldFLOAT(pStruct, fValue, szFieldName);
        }
    }
};

class CSWSActionNode {
public:
    uint32_t m_nActionId;
    uint16_t m_nGroupId;
    uint16_t m_pad06;
    uint32_t m_oidTargetArea;
    Vector3 m_vTargetLocation;
    uint32_t m_oidTargetObject;

    int32_t Save(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CSWSActionNode::Save(CResGFF* pRes, CResStruct* pStruct) {
    pRes->WriteFieldDWORDIfNotDefault(pStruct, m_nActionId, "ActionId");
    pRes->WriteFieldWORDIfNotDefault(pStruct, m_nGroupId, "GroupId");
    pRes->WriteFieldDWORDIfNotDefault(pStruct, m_oidTargetArea, "Target_Area");
    pRes->WriteFieldDWORDIfNotDefault(pStruct, m_oidTargetObject, "Target_Object");
    pRes->WriteFieldFLOATIfNotDefault(pStruct, m_vTargetLocation.x, "Target_LocX");
    pRes->WriteFieldFLOATIfNotDefault(pStruct, m_vTargetLocation.y, "Target_LocY");
    pRes->WriteFieldFLOATIfNotDefault(pStruct, m_vTargetLocation.z, "Target_LocZ");
    return 1;
}
