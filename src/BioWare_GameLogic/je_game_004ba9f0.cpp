// Function: je_game_004ba9f0
// Address:  0x004ba9f0 (1872 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T20:54:54.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ba9f0
/*
 * Notes:
 * CNWSCreature::LoadEquipData clears any existing equipment/attachment data via ClearEquipData() and looks up the nested GFF struct on the creature record. If absent, it returns immediately without allocating m_pEquipData (+0x54C). Otherwise, it allocates a 0x6C-byte CEquipData container composed of three 0x24-byte groups: group 0 (+0x00..+0x23), group 2 (+0x24..+0x47), and group 1 (+0x48..+0x6B). For each present GFF list (loaded in order group 0, group 1, group 2), it reads a 3D position vector (defaulting to (0,0,0)), a quaternion orientation (defaulting to identity (1,0,0,0)), and the list element count, then allocates a CEquipItem array (0x1C bytes per element). For each list element it reads a 16-byte CResRef (+0x00), two float parameters (+0x10, +0x14), and a 32-bit integer parameter (+0x18). Modders editing creature GFF templates can omit any of the three lists to leave that group empty and zero-initialized, or add entries with custom ResRefs and float/int parameters.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    ~CExoString();
};

struct CResRef {
    uint32_t m_resRef[4];
    CResRef();
    CResRef(const char* sz);
    CResRef operator=(const CResRef& other);
};

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuat {
    float w, x, y, z;
    CQuat() {}
    CQuat(float fw, float fx, float fy, float fz) { z = fz; y = fy; x = fx; w = fw; }
};

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int32_t m_nId;
    int32_t m_nExtra;
    CResList() : m_nId(-1), m_nExtra(-1) {}
};

struct CResGFF {
    int32_t GetStruct(CResStruct* pOut, CResStruct* pParent, const char* szField);
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szField);
    int32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pOut, CResList* pList, int32_t nIdx);
    CVector ReadFieldVECTOR(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CVector& vDef);
    CQuat ReadFieldORIENTATION(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CQuat& qDef);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CResRef& rDef);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, float fDef);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
};

struct CEquipItem {
    CResRef m_res;
    float m_f1;
    float m_f2;
    int32_t m_n3;
    CEquipItem();
};

struct CEquipData {
    int32_t m_nCount0;
    CEquipItem* m_pItems0;
    CVector m_vPos0;
    CQuat m_qOrient0;
    int32_t m_nCount2;
    CEquipItem* m_pItems2;
    CVector m_vPos2;
    CQuat m_qOrient2;
    int32_t m_nCount1;
    CEquipItem* m_pItems1;
    CVector m_vPos1;
    CQuat m_qOrient1;
    CEquipData() throw();
};

struct CNWSCreature {
    uint32_t m_pad[0x54c / 4];
    CEquipData* m_pEquipData;

    void ClearEquipData();
    void LoadEquipData(CResGFF* pGFF, CResStruct* pStruct);
};

void CNWSCreature::LoadEquipData(CResGFF* pGFF, CResStruct* pStruct) {
    CExoString sTemp;
    CResStruct subStruct;
    CResStruct elemStruct;
    CResList list;
    int32_t bSuccess;

    ClearEquipData();

    if (!pGFF->GetStruct(&subStruct, pStruct, "EquipData")) {
        return;
    }

    m_pEquipData = new CEquipData();

    if (pGFF->GetList(&list, &subStruct, "List0")) {
        m_pEquipData->m_vPos0 = pGFF->ReadFieldVECTOR(&subStruct, "Pos0", bSuccess, CVector(0.0f, 0.0f, 0.0f));
        m_pEquipData->m_qOrient0 = pGFF->ReadFieldORIENTATION(&subStruct, "Orient0", bSuccess, CQuat(1.0f, 0.0f, 0.0f, 0.0f));
        m_pEquipData->m_nCount0 = pGFF->GetListCount(&list);
        m_pEquipData->m_pItems0 = new CEquipItem[m_pEquipData->m_nCount0];
        for (int32_t i = 0; i < m_pEquipData->m_nCount0; ++i) {
            if (pGFF->GetListElement(&elemStruct, &list, i)) {
                m_pEquipData->m_pItems0[i].m_res = pGFF->ReadFieldCResRef(&elemStruct, "Res", bSuccess, "");
                m_pEquipData->m_pItems0[i].m_f1 = pGFF->ReadFieldFLOAT(&elemStruct, "F1", bSuccess, 0.0f);
                m_pEquipData->m_pItems0[i].m_f2 = pGFF->ReadFieldFLOAT(&elemStruct, "F2", bSuccess, 0.0f);
                m_pEquipData->m_pItems0[i].m_n3 = pGFF->ReadFieldINT(&elemStruct, "N3", bSuccess, 0);
            }
        }
    }

    if (pGFF->GetList(&list, &subStruct, "List1")) {
        m_pEquipData->m_vPos1 = pGFF->ReadFieldVECTOR(&subStruct, "Pos1", bSuccess, CVector(0.0f, 0.0f, 0.0f));
        m_pEquipData->m_qOrient1 = pGFF->ReadFieldORIENTATION(&subStruct, "Orient1", bSuccess, CQuat(1.0f, 0.0f, 0.0f, 0.0f));
        m_pEquipData->m_nCount1 = pGFF->GetListCount(&list);
        m_pEquipData->m_pItems1 = new CEquipItem[m_pEquipData->m_nCount1];
        for (int32_t i = 0; i < m_pEquipData->m_nCount1; ++i) {
            if (pGFF->GetListElement(&elemStruct, &list, i)) {
                m_pEquipData->m_pItems1[i].m_res = pGFF->ReadFieldCResRef(&elemStruct, "Res", bSuccess, "");
                m_pEquipData->m_pItems1[i].m_f1 = pGFF->ReadFieldFLOAT(&elemStruct, "F1", bSuccess, 0.0f);
                m_pEquipData->m_pItems1[i].m_f2 = pGFF->ReadFieldFLOAT(&elemStruct, "F2", bSuccess, 0.0f);
                m_pEquipData->m_pItems1[i].m_n3 = pGFF->ReadFieldINT(&elemStruct, "N3", bSuccess, 0);
            }
        }
    }

    if (pGFF->GetList(&list, &subStruct, "List2")) {
        m_pEquipData->m_vPos2 = pGFF->ReadFieldVECTOR(&subStruct, "Pos2", bSuccess, CVector(0.0f, 0.0f, 0.0f));
        m_pEquipData->m_qOrient2 = pGFF->ReadFieldORIENTATION(&subStruct, "Orient2", bSuccess, CQuat(1.0f, 0.0f, 0.0f, 0.0f));
        m_pEquipData->m_nCount2 = pGFF->GetListCount(&list);
        m_pEquipData->m_pItems2 = new CEquipItem[m_pEquipData->m_nCount2];
        for (int32_t i = 0; i < m_pEquipData->m_nCount2; ++i) {
            if (pGFF->GetListElement(&elemStruct, &list, i)) {
                m_pEquipData->m_pItems2[i].m_res = pGFF->ReadFieldCResRef(&elemStruct, "Res", bSuccess, "");
                m_pEquipData->m_pItems2[i].m_f1 = pGFF->ReadFieldFLOAT(&elemStruct, "F1", bSuccess, 0.0f);
                m_pEquipData->m_pItems2[i].m_f2 = pGFF->ReadFieldFLOAT(&elemStruct, "F2", bSuccess, 0.0f);
                m_pEquipData->m_pItems2[i].m_n3 = pGFF->ReadFieldINT(&elemStruct, "N3", bSuccess, 0);
            }
        }
    }
}
