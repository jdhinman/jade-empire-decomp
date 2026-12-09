// Function: je_crt_00466140
// Address:  0x00466140 (825 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:59:12.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00466140
/*
 * Notes:
 * CPlayerStatistics::SaveToGFF (0x00466140, 825 bytes) serializes player combat, minigame, and gameplay statistics into a BioWare Aurora GFF structure (`CResGFF` / `CResStruct`).
 * 
 * Parameters and key CPlayerStatistics fields (`this` in `esi`, `__thiscall`, `ret 8`):
 * - `CResGFF* pRes`, `CResStruct* pStruct`: target GFF resource writer and parent struct handle.
 * - Scalar counters (written only when non-zero): `m_nKills` (+0x00, `"Kills"`), `m_nHits` (+0x1C, `"Hits"`), `m_nHitChances` (+0x20, `"HitChances"`), `m_nSuccess` (+0x24, `"Success"`), `m_nSuccessChances` (+0x28, `"SuccessChances"`), `m_nHighScore` (+0x2C, `"HighScore"`), `m_nRomance` (+0x3C, `"Romance"`).
 * - `CStatArrayList<CStatEntry*>` arrays (`m_nNum`, `m_nAllocated`, `m_pElement`): `m_aKillList` (+0x04), `m_aSynergyList` (+0x10), `m_aScriptList` (+0x30). Each `CStatEntry` holds `int m_nKey` (+0x00) and `int m_nData` (+0x04).
 * 
 * Algorithm, side effects, and original bug:
 * 1. Initializes three `CResList` and three `CResStruct` stack handles to `-1` (`sub esp, 0x24`).
 * 2. Writes the seven scalar fields via `WriteFieldINT` whenever non-zero.
 * 3. Appends GFF lists `"KillList"` (`"App"`/`"Data"`), `"SynergyList"` (`"Syn"`/`"Data"`), and `"ScriptList"`. Bounds-checked array accesses assert at `../commoninclude\exobase.h:0x72b`.
 * 4. Preserves the original copy-paste bug in the `"ScriptList"` loop: it iterates `i < m_aScriptList.m_nNum` (+0x30), but indexes `m_aSynergyList[i]` (+0x10/+0x18) and writes `"Syn"`/`"Data"`. Returns the last `bResult` (`AddList` or final `"Data"` write).
 * 
 * Compiler details: Using an inlined `WriteFieldINTDefault` with an explicit `int bRet; if (nValue == 0) bRet = 1; else bRet = WriteFieldINT(...); return bRet;` produces the exact `jne` / `mov eax, 1` / `jmp` / `mov ebx, eax` sequence at L257-L266.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct {
    int m_nIndex;
    __forceinline CResStruct() : m_nIndex(-1) {}
};

struct CResList {
    int m_nField0;
    int m_nField4;
    __forceinline CResList() : m_nField0(-1), m_nField4(-1) {}
};

class CResGFF {
public:
    int AddStruct(CResStruct* pStruct, CResList* pList, int nType);
    int AddList(CResList* pList, CResStruct* pStruct, const char* sLabel);
    int WriteFieldINT(CResStruct* pStruct, int nValue, const char* sLabel);

    __forceinline int WriteFieldINTDefault(CResStruct* pStruct, int nValue, const char* sLabel) {
        int bRet;
        if (nValue == 0) {
            bRet = 1;
        } else {
            bRet = WriteFieldINT(pStruct, nValue, sLabel);
        }
        return bRet;
    }
};

struct CStatEntry {
    int m_nKey;
    int m_nData;
};

template <class T>
class CStatArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElement;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CPlayerStatistics {
public:
    int m_nKills;                              // +0x00
    CStatArrayList<CStatEntry*> m_aKillList;   // +0x04
    CStatArrayList<CStatEntry*> m_aSynergyList;// +0x10
    int m_nHits;                               // +0x1C
    int m_nHitChances;                         // +0x20
    int m_nSuccess;                            // +0x24
    int m_nSuccessChances;                     // +0x28
    int m_nHighScore;                          // +0x2C
    CStatArrayList<CStatEntry*> m_aScriptList; // +0x30
    int m_nRomance;                            // +0x3C

    int SaveToGFF(CResGFF* pRes, CResStruct* pStruct);
};

int CPlayerStatistics::SaveToGFF(CResGFF* pRes, CResStruct* pStruct) {
    CResList killList;
    CResList synergyList;
    CResList scriptList;
    CResStruct killStruct;
    CResStruct synergyStruct;
    CResStruct scriptStruct;

    int bResult = pRes->WriteFieldINTDefault(pStruct, m_nKills, "Kills");
    bResult = pRes->WriteFieldINTDefault(pStruct, m_nRomance, "Romance");
    bResult = pRes->WriteFieldINTDefault(pStruct, m_nHits, "Hits");
    bResult = pRes->WriteFieldINTDefault(pStruct, m_nHitChances, "HitChances");
    bResult = pRes->WriteFieldINTDefault(pStruct, m_nSuccess, "Success");
    bResult = pRes->WriteFieldINTDefault(pStruct, m_nSuccessChances, "SuccessChances");
    bResult = pRes->WriteFieldINTDefault(pStruct, m_nHighScore, "HighScore");

    bResult = pRes->AddList(&killList, pStruct, "KillList");
    for (int i = 0; i < m_aKillList.m_nNum; i++) {
        if (m_aKillList[i] != 0) {
            bResult = pRes->AddStruct(&killStruct, &killList, 0);
            CStatEntry* pEntry = m_aKillList[i];
            bResult = pRes->WriteFieldINTDefault(&killStruct, pEntry->m_nKey, "App");
            bResult = pRes->WriteFieldINTDefault(&killStruct, pEntry->m_nData, "Data");
        }
    }

    bResult = pRes->AddList(&synergyList, pStruct, "SynergyList");
    for (int i = 0; i < m_aSynergyList.m_nNum; i++) {
        if (m_aSynergyList[i] != 0) {
            bResult = pRes->AddStruct(&synergyStruct, &synergyList, 0);
            CStatEntry* pEntry = m_aSynergyList[i];
            bResult = pRes->WriteFieldINTDefault(&synergyStruct, pEntry->m_nKey, "Syn");
            bResult = pRes->WriteFieldINTDefault(&synergyStruct, pEntry->m_nData, "Data");
        }
    }

    bResult = pRes->AddList(&scriptList, pStruct, "ScriptList");
    for (int i = 0; i < m_aScriptList.m_nNum; i++) {
        if (m_aSynergyList[i] != 0) {
            bResult = pRes->AddStruct(&scriptStruct, &scriptList, 0);
            CStatEntry* pEntry = m_aSynergyList[i];
            bResult = pRes->WriteFieldINTDefault(&scriptStruct, pEntry->m_nKey, "Syn");
            bResult = pRes->WriteFieldINTDefault(&scriptStruct, pEntry->m_nData, "Data");
        }
    }

    return bResult;
}
