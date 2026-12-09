// Function: je_crt_00478520
// Address:  0x00478520 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:15:34.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478520
/*
 * Notes:
 * CScriptLocation::LoadLocation(CResGFF* pRes, CResStruct* pStruct) (0x00478520, 240 bytes) deserializes a NWScript location value (position vector, orientation vector, and area object ID) from a GFF resource structure.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> ebx): CScriptLocation instance.
 *   - +0x00..+0x0b (CVector3 m_vPosition): world-space position (PositionX, PositionY, PositionZ).
 *   - +0x0c..+0x17 (CVector3 m_vOrientation): facing direction vector (OrientationX, OrientationY, OrientationZ).
 *   - +0x18 (uint32_t m_oArea): area object identifier (Area).
 * - pRes (stack +0x4 -> edi): CResGFF reader providing ReadFieldDWORD (0x00651b70) and ReadFieldFLOAT (0x00651c70).
 * - pStruct (stack +0x8 -> esi): CResStruct handle containing the serialized location fields.
 * 
 * Algorithm & Side Effects:
 * 1. Reads "Area" as a DWORD (default 0) into m_oArea.
 * 2. Reads "OrientationX", "OrientationY", and "OrientationZ" as floats (default 0.0f) into a temporary stack CVector3 and copies it into m_vOrientation.
 * 3. Reads "PositionX", "PositionY", and "PositionZ" as floats (default 0.0f) into the same temporary CVector3 and copies it into m_vPosition.
 * 4. Returns 1 (TRUE).
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) reuses the dead stack slot of pStruct ([esp+0x20]) for the uninitialized bSuccess out-reference passed to all seven GFF reads, while the single 12-byte local CVector3 at [esp+0xc..0x14] produces the exact 3-dword block copies into m_vOrientation and m_vPosition.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CResStruct;

class CResGFF {
public:
    uint32_t ReadFieldDWORD(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, uint32_t nDefault);
    float    ReadFieldFLOAT(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, float fDefault);
};

class CScriptLocation {
public:
    CVector3 m_vPosition;
    CVector3 m_vOrientation;
    uint32_t m_oArea;

    int32_t LoadLocation(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CScriptLocation::LoadLocation(CResGFF* pRes, CResStruct* pStruct) {
    int32_t bSuccess;
    CVector3 vTemp;

    m_oArea = pRes->ReadFieldDWORD(pStruct, "Area", bSuccess, 0);

    vTemp.x = pRes->ReadFieldFLOAT(pStruct, "OrientationX", bSuccess, 0.0f);
    vTemp.y = pRes->ReadFieldFLOAT(pStruct, "OrientationY", bSuccess, 0.0f);
    vTemp.z = pRes->ReadFieldFLOAT(pStruct, "OrientationZ", bSuccess, 0.0f);
    m_vOrientation = vTemp;

    vTemp.x = pRes->ReadFieldFLOAT(pStruct, "PositionX", bSuccess, 0.0f);
    vTemp.y = pRes->ReadFieldFLOAT(pStruct, "PositionY", bSuccess, 0.0f);
    vTemp.z = pRes->ReadFieldFLOAT(pStruct, "PositionZ", bSuccess, 0.0f);
    m_vPosition = vTemp;

    return 1;
}
