// Function: je_crt_00478610
// Address:  0x00478610 (300 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:51:20.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478610
/*
 * Notes:
 * CScriptLocation::SaveLocation (0x00478610, 300 bytes, Engine_Runtime_CRT.cpp) serializes a script location's area object ID, orientation vector, and world position vector into a GFF struct, omitting any field whose value equals zero (the GFF default).
 * 
 * Parameters & Key Offsets:
 * - this (CScriptLocation*, ecx -> ebx): script location value object (28 bytes).
 *   - +0x0000 m_vPosition (SVector3: float x, y, z).
 *   - +0x000C m_vOrientation (SVector3: float x, y, z).
 *   - +0x0018 m_oidArea (uint32_t: area object ID).
 * - pGff (CResGFF*, [esp+0x10] -> edi): destination GFF writer (WriteFieldDWORDRaw at 0x00652600, WriteFieldFLOATRaw at 0x00652710).
 * - pStruct (CResStruct*, [esp+0x10] -> esi): target GFF struct handle.
 * 
 * Algorithm & Side Effects:
 * 1. Writes DWORD field "Area" when m_oidArea != 0.
 * 2. Writes FLOAT fields "OrientationX", "OrientationY", "OrientationZ" when each orientation component != 0.0f.
 * 3. Writes FLOAT fields "PositionX", "PositionY", "PositionZ" when each position component != 0.0f.
 * 4. Returns 1 unconditionally.
 * 
 * Codegen Details:
 * - Inlining default-eliding CResGFF::WriteFieldDWORD and WriteFieldFLOAT wrappers causes MSVC 7.1 to copy each float argument via an integer register (eax/edx/ecx) into the reused stack parameter slot [esp+0x14] before loading it for fucompp against 0.0f, matching all 103 instructions exactly.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

struct SVector3 {
    float x;
    float y;
    float z;
};

class CResStruct;

class CResGFF {
public:
    void WriteFieldDWORDRaw(CResStruct* pStruct, uint32_t nValue, const char* szLabel);
    void WriteFieldFLOATRaw(CResStruct* pStruct, float fValue, const char* szLabel);
    void WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szLabel, uint32_t nDefault) {
        if (nValue != nDefault) {
            WriteFieldDWORDRaw(pStruct, nValue, szLabel);
        }
    }
    void WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szLabel, float fDefault) {
        if (fValue != fDefault) {
            WriteFieldFLOATRaw(pStruct, fValue, szLabel);
        }
    }
};

class CScriptLocation {
public:
    SVector3 m_vPosition;
    SVector3 m_vOrientation;
    uint32_t m_oidArea;

    int32_t SaveLocation(CResGFF* pGff, CResStruct* pStruct);
};

int32_t CScriptLocation::SaveLocation(CResGFF* pGff, CResStruct* pStruct) {
    pGff->WriteFieldDWORD(pStruct, m_oidArea, "Area", 0);
    pGff->WriteFieldFLOAT(pStruct, m_vOrientation.x, "OrientationX", 0.0f);
    pGff->WriteFieldFLOAT(pStruct, m_vOrientation.y, "OrientationY", 0.0f);
    pGff->WriteFieldFLOAT(pStruct, m_vOrientation.z, "OrientationZ", 0.0f);
    pGff->WriteFieldFLOAT(pStruct, m_vPosition.x, "PositionX", 0.0f);
    pGff->WriteFieldFLOAT(pStruct, m_vPosition.y, "PositionY", 0.0f);
    pGff->WriteFieldFLOAT(pStruct, m_vPosition.z, "PositionZ", 0.0f);
    return 1;
}
