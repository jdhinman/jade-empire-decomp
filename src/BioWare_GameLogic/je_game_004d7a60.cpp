// Function: je_game_004d7a60
// Address:  0x004d7a60 (1038 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T00:59:12.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d7a60
/*
 * Notes:
 * Loads and distributes weighted GFF encounter/waypoint entries into GameManager::m_items[60] (1,038 B, 302 instructions). Reads the target GFF ResRef from a 2DA table using m_pOwner->GetRowIndex(), opens the GFF resource (type 0xbd1), validates that it loaded and has a top-level struct, and iterates over its entry list. For each entry, reads float weight, integer type, and a sub-list of 3D Vector points into EntryData, computes count = max(1, (int)(m_nMaxCount * weight)) clamped to remaining capacity, and calls m_items[filled + k].ApplyEntry(entry) for each assigned slot. Modders customizing spawn/formation tables can edit the referenced 2DA column and GFF list weights or point arrays.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_sz2daName[];
extern const char g_sz2daCol[];
extern const char g_szGffType[];
extern const char g_szAssertFile[];
extern const char g_szAssertGffLoaded[];
extern const char g_szAssertTopStruct[];
extern const char g_szListField[];
extern const char g_szWeightField[];
extern const char g_szTypeField[];
extern const char g_szSubListField[];
extern const char g_szVecField[];

struct ResRef {
    char m_resRef[16];
    ResRef(const char *name);
};

struct ExoString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAlloc;
    ExoString();
    ExoString(const char *s);
    ~ExoString();
    const char *CStr();
};

struct ResStruct {
    int32_t m_nId;
    ResStruct() : m_nId(-1) {}
};

struct ResList {
    int32_t m_nId;
    int32_t m_nIndex;
    ResList() : m_nId(-1), m_nIndex(-1) {}
};

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct Vec3Array {
    int32_t m_nCount;
    int32_t m_nAlloc;
    Vec3 *m_pData;
    Vec3Array() : m_nCount(0), m_nAlloc(0), m_pData(0) {}
    ~Vec3Array() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
    void Add(const Vec3 &v);
};

struct EntryData {
    float m_fWeight;
    int32_t m_nType;
    Vec3Array m_points;
};

struct C2DA {
    uint8_t m_data[0x80];
    C2DA(ResRef resRef, int32_t bLoaded);
    virtual ~C2DA();
    void Load2DArray();
    void Unload2DArray();
    void GetCExoStringEntry(int32_t row, const ExoString &col, ExoString *outStr);
};

struct CResGFF {
    uint8_t m_pad04[0x90];
    int32_t m_bLoaded;
    uint8_t m_pad98[0x08];
    CResGFF(uint16_t resType, const char *fileType, const ResRef &resRef);
    virtual ~CResGFF();
    int32_t GetTopLevelStruct(ResStruct *outStruct);
    int32_t GetList(ResList *outList, ResStruct *parentStruct, const char *fieldName);
    uint32_t GetListCount(ResList *list);
    void GetListElement(ResStruct *outStruct, ResList *list, uint32_t idx);
    float ReadFieldFLOAT(ResStruct *s, const char *fieldName, int32_t *success, float defVal);
    int32_t ReadFieldINT(ResStruct *s, const char *fieldName, int32_t *success, int32_t defVal);
    Vec3 ReadFieldVECTOR(ResStruct *s, const char *fieldName, int32_t *success, const Vec3 &defVal);
};

struct OwnerInfo {
    uint8_t m_pad[0xa0];
    int32_t m_nRowIndex;
    inline int32_t GetRowIndex() const { return m_nRowIndex; }
};

struct Item74 {
    uint8_t m_data[0x74];
    void ApplyEntry(const EntryData &entry);
};

struct GameManager {
    uint8_t m_pad00[0x1c];
    OwnerInfo *m_pOwner;
    uint8_t m_pad20[0x3d4];
    Item74 m_items[0x3c];
    int32_t m_nMaxCount;

    void sub_004d7a60();
};

void GameManager::sub_004d7a60() {
    ExoString strGffName;
    int32_t filled = 0;

    C2DA *p2da = new C2DA(g_sz2daName, 0);
    p2da->Load2DArray();
    {
        ExoString sCol(g_sz2daCol);
        p2da->GetCExoStringEntry(m_pOwner->GetRowIndex(), sCol, &strGffName);
    }
    p2da->Unload2DArray();
    delete p2da;

    CResGFF *pGff = new CResGFF(0xbd1, g_szGffType, strGffName.CStr());
    if (!pGff->m_bLoaded) {
        g_pAssertSystem->logger->Report(0x670, g_szAssertFile, g_szAssertGffLoaded);
        delete pGff;
        return;
    }

    ResStruct topStruct;
    if (!pGff->GetTopLevelStruct(&topStruct)) {
        g_pAssertSystem->logger->Report(0x67a, g_szAssertFile, g_szAssertTopStruct);
        delete pGff;
        return;
    }

    ResList list;
    ResStruct itemStruct;
    if (pGff->GetList(&list, &topStruct, g_szListField)) {
        for (uint32_t i = 0; i < pGff->GetListCount(&list); ++i) {
            EntryData entry;
            pGff->GetListElement(&itemStruct, &list, i);
            int32_t bSuccess;
            entry.m_fWeight = pGff->ReadFieldFLOAT(&itemStruct, g_szWeightField, &bSuccess, 0.0f);
            entry.m_nType = pGff->ReadFieldINT(&itemStruct, g_szTypeField, &bSuccess, 0);

            ResList subList;
            ResStruct subItemStruct;
            if (pGff->GetList(&subList, &itemStruct, g_szSubListField)) {
                for (uint32_t j = 0; j < pGff->GetListCount(&subList); ++j) {
                    pGff->GetListElement(&subItemStruct, &subList, j);
                    entry.m_points.Add(pGff->ReadFieldVECTOR(&subItemStruct, g_szVecField, &bSuccess, Vec3(0.0f, 0.0f, 0.0f)));
                }
            }

            int32_t count = (int32_t)((float)m_nMaxCount * entry.m_fWeight);
            if (count == 0) {
                count = 1;
            }
            if (filled + count > m_nMaxCount) {
                count = m_nMaxCount - filled;
            }
            for (int32_t k = 0; k < count; ++k) {
                m_items[filled + k].ApplyEntry(entry);
            }
            filled += count;
        }
    }
    delete pGff;
}
