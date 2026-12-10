// Function: je_game_004d4360
// Address:  0x004d4360 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:39:24.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d4360
/*
 * Notes:
 * CAIPatrolNode::SaveToGFF (0x004d4360, 317 bytes) serializes a patrol/waypoint node's fields and 4-entry action list into a BioWare GFF structure, omitting fields that hold default zero values.
 * 
 * Parameters:
 * - this (ecx): CAIPatrolNode* containing m_nType (uint8_t at +0x00), m_vPosition (SVector3 at +0x04..+0x0F), m_fRadius (float at +0x10), m_fLoiterTime (float at +0x14), and m_aActions[4] (uint8_t[4] at +0x18..+0x1B).
 * - pRes (CResGFF*): target GFF writer instance.
 * - pStruct (CResStruct*): destination GFF struct handle.
 * 
 * Algorithm and side effects:
 * 1. Initializes local CResList list (-1, -1) and CResStruct elemStruct (-1).
 * 2. Calls default-eliding CResGFF inline writers for "Type" (BYTE, 0x00652510), "Position" (VECTOR compared against zero vector via 0x005c2930, written via 0x00652aa0), "Radius" (FLOAT != 0.0f, 0x00652710), and "Loiter" (INT from truncated (int32_t)m_fLoiterTime != 0, 0x00652600).
 * 3. Creates the "ActionList" GFF list (0x006523f0) and loops i = 0..3, appending a struct element (0x00651140) and writing each non-zero m_aActions[i] as BYTE field "Action" (0x00652510).
 * 4. Returns the status of the last WriteFieldBYTE call (1 if skipped as zero, or the writer result).
 * 
 * Codegen notes: Inline default-eliding CResGFF::WriteField* wrappers reproduce the exact parameter stack spills for BYTE/FLOAT and the loop's mov eax, 1 skip path, while /G7 inline float-to-int emits fnstcw / or ah, 0xc / fldcw / fistp / fldcw.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int32_t m_nId0;
    int32_t m_nId1;
    CResList() : m_nId0(-1), m_nId1(-1) {}
};

int32_t __cdecl VectorEquals(const SVector3* pA, const SVector3* pB);

class CResGFF {
public:
    int32_t WriteFieldBYTE_Raw(CResStruct* pStruct, uint8_t nValue, const char* szLabel);
    int32_t WriteFieldVECTOR_Raw(CResStruct* pStruct, SVector3* pVec, const char* szLabel);
    int32_t WriteFieldFLOAT_Raw(CResStruct* pStruct, float fValue, const char* szLabel);
    int32_t WriteFieldINT_Raw(CResStruct* pStruct, int32_t nValue, const char* szLabel);
    int32_t AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    int32_t AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nType);

    int32_t WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, const char* szLabel) {
        if (nValue == 0) {
            return 1;
        }
        return WriteFieldBYTE_Raw(pStruct, nValue, szLabel);
    }

    __forceinline int32_t WriteFieldVECTOR(CResStruct* pStruct, SVector3* pVec, const char* szLabel) {
        SVector3 vZero(0.0f, 0.0f, 0.0f);
        if (VectorEquals(pVec, &vZero)) {
            return 1;
        }
        return WriteFieldVECTOR_Raw(pStruct, pVec, szLabel);
    }

    int32_t WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szLabel) {
        if (fValue == 0.0f) {
            return 1;
        }
        return WriteFieldFLOAT_Raw(pStruct, fValue, szLabel);
    }

    int32_t WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szLabel) {
        if (nValue == 0) {
            return 1;
        }
        return WriteFieldINT_Raw(pStruct, nValue, szLabel);
    }
};

class CAIPatrolNode {
public:
    uint8_t m_nType;
    uint8_t m_pad01[3];
    SVector3 m_vPosition;
    float m_fRadius;
    float m_fLoiterTime;
    uint8_t m_aActions[4];

    int32_t SaveToGFF(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CAIPatrolNode::SaveToGFF(CResGFF* pRes, CResStruct* pStruct) {
    CResList list;
    CResStruct elemStruct;
    int32_t bSuccess = 1;

    pRes->WriteFieldBYTE(pStruct, m_nType, "Type");
    pRes->WriteFieldVECTOR(pStruct, &m_vPosition, "Position");
    pRes->WriteFieldFLOAT(pStruct, m_fRadius, "Radius");
    pRes->WriteFieldINT(pStruct, (int32_t)m_fLoiterTime, "Loiter");

    pRes->AddList(&list, pStruct, "ActionList");
    for (int32_t i = 0; i < 4; ++i) {
        pRes->AddStructToList(&elemStruct, &list, 0);
        bSuccess = pRes->WriteFieldBYTE(&elemStruct, m_aActions[i], "Action");
    }

    return bSuccess;
}
