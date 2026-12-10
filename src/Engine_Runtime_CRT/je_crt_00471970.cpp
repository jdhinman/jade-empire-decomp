// Function: je_crt_00471970
// Address:  0x00471970 (261 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:11:03.665Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471970
/*
 * Notes:
 * Role & Subsystem:
 * CTutorialManager::LoadFromGFF (VA 0x00471970, 261 bytes, Engine_Runtime_CRT.cpp) loads persisted tutorial completion/display counters from a saved GFF structure's `"TutorialList"` list field into the global tutorial array `g_aTutorials`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CTutorialManager*`): saved on the stack and passed to `FindOrAddTutorial(int32_t nTutorialId, int32_t bFlag)` (`0x00471790`).
 * - `pRes` (`CResGFF*`, arg0): GFF reader providing `GetList` (`0x006518b0`), `GetListCount` (`0x00651030`), `GetListElement` (`0x00651090`), `ReadFieldWORD` (`0x00651b70`), and `ReadFieldINT` (`0x00651bf0`).
 * - `pStruct` (`CResStruct*`, arg1): parent GFF struct containing `"TutorialList"`.
 * - Global `g_aTutorials` (`CExoArrayList<CTutorialEntry*>`): `m_nCount` at `0x0076c8a4` and `m_pElements` at `0x0076c8ac`. Each `CTutorialEntry` stores its display count `m_nCount` at `+0x04`.
 * - Global `g_pExoBase` (`0x0076c588`): dereferences `m_pExoDebug` at `+0x08` for assertion logging (`0x006531f0`).
 * 
 * Algorithm & Side Effects:
 * Constructs a default `CResList cList` (`m_nData1 = m_nData2 = -1`) and calls `pRes->GetList(&cList, pStruct, "TutorialList")`, returning `0` if absent. Otherwise constructs `CResStruct cEntry` (`m_nStructID = -1`), queries `nCount = pRes->GetListCount(&cList)`, and loops `i` from `0` to `nCount - 1`. For each valid element retrieved by `GetListElement(&cEntry, &cList, i)`, reads the `"ID"` field (default `0`), looks up or inserts its entry index via `FindOrAddTutorial(nTutorialId, 0)`, reads the `"Count"` field (default `0`), and writes `g_aTutorials[nIndex]->m_nCount = nPlayCount` through bounds-checked `operator[]` (`exobase.h`, line `0x72b`). Returns `1`.
 * 
 * Edge Cases & Codegen Details:
 * Constructing `CResStruct cEntry` after the `GetList` guard allows MSVC 7.1 to shrink-wrap `push ebp` and `push ebx` and reuse the dead `pStruct` parameter slot for `cEntry` and the dead `pRes` parameter slot for `bSuccess`, leaving an exact `0x10`-byte local frame (`this`, `nCount`, and 8-byte `cList`).
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t    m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct {
    int32_t m_nStructID;
    CResStruct() : m_nStructID(-1) {}
};

struct CResList {
    int32_t m_nData1;
    int32_t m_nData2;
    CResList() : m_nData1(-1), m_nData2(-1) {}
};

struct CResGFF {
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szFieldID);
    int32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pStruct, CResList* pList, int32_t nIndex);
    int32_t ReadFieldWORD(CResStruct* pStruct, const char* szFieldID, int32_t* pSuccess, int32_t nDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szFieldID, int32_t* pSuccess, int32_t nDefault);
};

struct CTutorialEntry {
    int32_t m_nID;
    int32_t m_nCount;
};

struct CTutorialEntryArray {
    int32_t          m_nCount;
    int32_t          m_nAllocated;
    CTutorialEntry** m_pElements;

    CTutorialEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern CTutorialEntryArray g_aTutorials;

struct CTutorialManager {
    int32_t FindOrAddTutorial(int32_t nTutorialId, int32_t bFlag);
    int32_t LoadFromGFF(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CTutorialManager::LoadFromGFF(CResGFF* pRes, CResStruct* pStruct) {
    CResList cList;
    if (!pRes->GetList(&cList, pStruct, "TutorialList")) {
        return 0;
    }

    CResStruct cEntry;
    int32_t nCount = pRes->GetListCount(&cList);
    for (int32_t i = 0; i < nCount; i++) {
        if (pRes->GetListElement(&cEntry, &cList, i)) {
            int32_t bSuccess;
            int32_t nTutorialId = pRes->ReadFieldWORD(&cEntry, "ID", &bSuccess, 0);
            int32_t nIndex = FindOrAddTutorial(nTutorialId, 0);
            int32_t nPlayCount = pRes->ReadFieldINT(&cEntry, "Count", &bSuccess, 0);
            g_aTutorials[nIndex]->m_nCount = nPlayCount;
        }
    }
    return 1;
}
