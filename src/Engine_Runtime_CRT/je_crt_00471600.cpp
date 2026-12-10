// Function: je_crt_00471600
// Address:  0x00471600 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:55:18.648Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471600
/*
 * Notes:
 * CTutorialManager::SaveTutorials (0x00471600) serializes the global tutorial tracking array into a GFF save-game resource under the "TutorialList" list field.
 * 
 * Parameters (thiscall):
 * - this (ECX): CTutorialManager* instance (unused directly because tutorial state is stored in global CTutorialArray g_aTutorials).
 * - pRes ([esp+4]): CResGFF* target GFF resource being written.
 * - pRootStruct ([esp+8]): CResStruct* parent GFF structure to which "TutorialList" is attached.
 * 
 * Key Structure Offsets & Globals:
 * - g_aTutorials (0x0076C8A4): CTutorialArray containing int32_t m_nNumElements (+0x00), int32_t m_nArraySize (+0x04), and CTutorialEntry** m_pElements (+0x08).
 * - CTutorialEntry: uint32_t m_nId (+0x00) and int32_t m_nCount (+0x04).
 * - g_pExoBase (0x0076C588): CExoBase* holding CExoDebug* m_pDebug (+0x08) for bounds-check assertions.
 * - CResList (8 bytes): two uint32_t fields initialized to 0xFFFFFFFF.
 * - CResStruct (4 bytes): uint32_t m_nId initialized to 0xFFFFFFFF.
 * 
 * Algorithm & Side Effects:
 * 1. Snapshots `int32_t nNumTutorials = g_aTutorials.m_nNumElements` and initializes local `CResList sList` and `CResStruct sStruct` to -1.
 * 2. Calls `pRes->AddList(&sList, pRootStruct, "TutorialList")`. If creation fails, returns immediately.
 * 3. Loops `i = 0 .. nNumTutorials - 1`:
 *    a. Calls `pRes->AddListElement(&sStruct, &sList, 0)` to append a struct element to the list.
 *    b. Reads `g_aTutorials[i]->m_nCount` (with inline bounds check asserting at `exobase.h` line 0x72B if out of range); if non-zero, writes it as INT field `"Count"`.
 *    c. Reads `g_aTutorials[i]->m_nId` (repeating the inline bounds check); if non-zero, writes it as DWORD field `"ID"`.
 * 
 * Compiler Codegen Notes:
 * Capturing `nNumTutorials = g_aTutorials.m_nNumElements` before constructing `sList` and `sStruct` places `nNumTutorials` into `ebx` at function entry, matching the exact prologue and loop bound comparison (`cmp esi, ebx`), while inlining `operator[]` produces both bounds-check assertion blocks cleanly.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CTutorialEntry {
    uint32_t m_nId;
    int32_t m_nCount;
};

class CTutorialArray {
public:
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    CTutorialEntry** m_pElements;

    CTutorialEntry* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern CTutorialArray g_aTutorials;

struct CResList {
    uint32_t m_nField00;
    uint32_t m_nField04;

    CResList() : m_nField00(0xFFFFFFFF), m_nField04(0xFFFFFFFF) {}
};

struct CResStruct {
    uint32_t m_nId;

    CResStruct() : m_nId(0xFFFFFFFF) {}
};

class CResGFF {
public:
    int32_t AddList(CResList* pList, CResStruct* pParent, const char* szName);
    int32_t AddListElement(CResStruct* pStruct, CResList* pList, uint32_t nStructType);
    int32_t WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szFieldName);
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szFieldName);
};

class CTutorialManager {
public:
    void SaveTutorials(CResGFF* pRes, CResStruct* pRootStruct);
};

void CTutorialManager::SaveTutorials(CResGFF* pRes, CResStruct* pRootStruct) {
    int32_t nNumTutorials = g_aTutorials.m_nNumElements;
    CResList sList;
    CResStruct sStruct;

    if (pRes->AddList(&sList, pRootStruct, "TutorialList")) {
        for (int32_t i = 0; i < nNumTutorials; ++i) {
            pRes->AddListElement(&sStruct, &sList, 0);

            int32_t nCount = g_aTutorials[i]->m_nCount;
            if (nCount) {
                pRes->WriteFieldINT(&sStruct, nCount, "Count");
            }

            uint32_t nId = g_aTutorials[i]->m_nId;
            if (nId) {
                pRes->WriteFieldDWORD(&sStruct, nId, "ID");
            }
        }
    }
}
