// Function: je_crt_004d56e0
// Address:  0x004d56e0 (350 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:32:00.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d56e0
/*
 * Notes:
 * CAmbientVehicleArea::SaveVehicleArea (Engine_Runtime_CRT.cpp, 0x004d56e0, 350 bytes) serializes ambient vehicle/crowd zone configuration and its goal and polygon point arrays into a BioWare GFF structure.
 * 
 * Parameters (thiscall, ret 0x8):
 * - pRes (CResGFF*): Target GFF resource writer.
 * - pStruct (CResStruct*): Destination GFF struct handle for this area object.
 * 
 * Key struct layout (CAmbientVehicleArea : CGameAreaBase):
 * - m_aPolygonPoints (+0x40): Array of SVector3 (12 bytes each) vertices defining the area boundary polygon.
 * - m_nPolygonPointCount (+0x98): Number of polygon vertices to write.
 * - m_aGoals (+0xAC): Array of 0x1C-byte CVehicleGoal entries, each serialized via CVehicleGoal::SaveToGff.
 * - m_nNumVehicles (+0x1F24): uint8_t vehicle count written unconditionally to "NumVehicles".
 * - m_nGoalCount (+0x1F2C): uint8_t count of entries in m_aGoals written under "GoalList".
 * - m_nActivityLevel (+0x1F2D): uint8_t activity level written to "ActivityLevel" only when != default value 5.
 * 
 * Algorithm and side effects:
 * 1. Initializes local CResList (8 bytes, -1/-1) and CResStruct (4 bytes, -1) handles, then delegates base serialization to CGameAreaBase::SaveToGff(pRes, pStruct); returns 0 immediately on failure.
 * 2. Conditionally writes "ActivityLevel" (skipping default 5) and writes "NumVehicles".
 * 3. Creates the "GoalList" GFF list and iterates m_nGoalCount times, appending struct type 0 via AddStructToList and calling CVehicleGoal::SaveToGff.
 * 4. Creates the "AreaPolygon" GFF list and iterates m_nPolygonPointCount times, appending struct type 0 and writing "Position" via WriteFieldVector (which compares against SVector3(0,0,0) via VectorEquals and returns 1 without emitting a field when zero). Returns the final write status.
 * 
 * Compiler codegen notes:
 * Inlining WriteFieldBYTE(pStruct, val, label, defaultVal) causes MSVC 7.1 /O2 to reuse the dead parameter slot [esp+0x34] as the byte temporary. Inlining WriteFieldVector with a local SVector3(0,0,0) reproduces the exact 0x24-byte stack frame and mov eax, 1 short-circuit path.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

extern "C" int VectorEquals(const SVector3* pA, const SVector3* pB);

struct CResStruct {
    uint32_t m_nStructId;

    CResStruct() : m_nStructId(0xFFFFFFFF) {}
};

struct CResList {
    uint32_t m_nListId;
    uint32_t m_nElementCount;

    CResList() : m_nListId(0xFFFFFFFF), m_nElementCount(0xFFFFFFFF) {}
};

class CResGFF {
public:
    int AddList(CResList* pList, CResStruct* pParent, char* szLabel);
    int AddStructToList(CResStruct* pOutStruct, CResList* pList, uint32_t nStructType);
    int WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, char* szLabel);
    int WriteFieldVectorRaw(CResStruct* pStruct, SVector3* pVec, char* szLabel);

    int WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, char* szLabel, uint8_t nDefault)
    {
        if (nValue == nDefault) {
            return 1;
        }
        return WriteFieldBYTE(pStruct, nValue, szLabel);
    }

    int WriteFieldVector(CResStruct* pStruct, SVector3* pVec, char* szLabel)
    {
        SVector3 vZero(0.0f, 0.0f, 0.0f);
        if (VectorEquals(pVec, &vZero)) {
            return 1;
        }
        return WriteFieldVectorRaw(pStruct, pVec, szLabel);
    }
};

class CVehicleGoal {
public:
    uint32_t m_pad00[0x1C / 4];

    int SaveToGff(CResGFF* pRes, CResStruct* pStruct);
};

class CGameAreaBase {
public:
    int SaveToGff(CResGFF* pRes, CResStruct* pStruct);
};

class CAmbientVehicleArea : public CGameAreaBase {
public:
    uint32_t m_pad00[0x40 / 4];
    SVector3 m_aPolygonPoints[7]; // +0x40 .. +0x94
    uint32_t m_pad94;             // +0x94
    int m_nPolygonPointCount;     // +0x98
    uint32_t m_pad9C[4];          // +0x9C .. +0xAC
    CVehicleGoal m_aGoals[278];   // +0xAC .. +0x1F14 (278 * 0x1C = 0x1E68)
    uint32_t m_pad1F14[4];        // +0x1F14 .. +0x1F24
    uint8_t m_nNumVehicles;       // +0x1F24
    uint8_t m_pad1F25[7];         // +0x1F25 .. +0x1F2B
    uint8_t m_nGoalCount;         // +0x1F2C
    uint8_t m_nActivityLevel;     // +0x1F2D

    int SaveVehicleArea(CResGFF* pRes, CResStruct* pStruct);
};

int CAmbientVehicleArea::SaveVehicleArea(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cGoalList;
    CResList cPolyList;
    CResStruct cGoalStruct;
    CResStruct cPolyStruct;

    int bResult = CGameAreaBase::SaveToGff(pRes, pStruct);
    if (!bResult) {
        return bResult;
    }

    pRes->WriteFieldBYTE(pStruct, m_nActivityLevel, "ActivityLevel", 5);
    pRes->WriteFieldBYTE(pStruct, m_nNumVehicles, "NumVehicles");

    pRes->AddList(&cGoalList, pStruct, "GoalList");
    for (int i = 0; i < m_nGoalCount; ++i) {
        pRes->AddStructToList(&cGoalStruct, &cGoalList, 0);
        m_aGoals[i].SaveToGff(pRes, &cGoalStruct);
    }

    bResult = pRes->AddList(&cPolyList, pStruct, "AreaPolygon");
    for (int i = 0; i < m_nPolygonPointCount; ++i) {
        pRes->AddStructToList(&cPolyStruct, &cPolyList, 0);
        bResult = pRes->WriteFieldVector(&cPolyStruct, &m_aPolygonPoints[i], "Position");
    }

    return bResult;
}
