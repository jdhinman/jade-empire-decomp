// Function: je_crt_004666b0
// Address:  0x004666b0 (957 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:52:50.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004666b0
/*
 * Notes:
 * CPlayerStats::LoadFromGff deserializes player gameplay statistics and tracking lists from a BioWare Aurora GFF struct (savegame / module state).
 * 
 * Parameters & Layout:
 * - `this` (`CPlayerStats*`, 0x40 bytes):
 *   - `+0x00` `int m_nKills` ("Kills")
 *   - `+0x04` `CExoPtrArrayList<SStatEntry*> m_aKillList` ("KillList", 12 bytes: `m_nNum`, `m_nAlloc`, `m_pElement`)
 *   - `+0x10` `CExoPtrArrayList<SStatEntry*> m_aSynergyList` ("SynergyList", 12 bytes)
 *   - `+0x1c` `int m_nHits` ("Hits")
 *   - `+0x20` `int m_nHitChances` ("HitChances")
 *   - `+0x24` `int m_nSuccess` ("Success")
 *   - `+0x28` `int m_nSuccessChances` ("SuccessChances")
 *   - `+0x2c` `int m_nHighScore` ("HighScore")
 *   - `+0x30` `CExoPtrArrayList<SStatEntry*> m_aScriptList` ("ScriptList", 12 bytes)
 *   - `+0x3c` `int m_nRomance` ("Romance")
 * - `pGff` (`CResGFF*`): GFF resource reader providing `ReadFieldINT`, `GetList`, `GetListCount`, and `GetListElement`.
 * - `pStruct` (`CResStruct*`): Parent GFF structure containing the statistics fields and nested lists.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `CResList sList` (both dwords to `0xffffffff`) and `CResStruct sEntry` (`0xffffffff`), then reads seven scalar integer fields via `ReadFieldINT(..., bSuccess, 0)` into their respective offsets.
 * 2. Reads three GFF lists in order (`KillList` with key `"App"`, `SynergyList` with key `"Syn"`, and `ScriptList` with key `"Ref"`), each storing `(id, Data)` pairs in newly heap-allocated 8-byte `SStatEntry` records appended to the corresponding `CExoPtrArrayList` via inlined `Add()`.
 * 3. Each `Add()` asserts `m_nNum <= m_nAlloc` (`../commoninclude\exobase.h` line 1916 / `0x77c`), doubles capacity (or allocates 16 on first growth) via `Allocate()`, stores the pointer, and increments `m_nNum`. Always returns 1.
 * 
 * Codegen Details:
 * Declaring `uint32_t i` and `uint32_t nCount` at function scope while keeping per-loop `int bEntrySuccess` inside each `if (GetListElement(...))` block causes MSVC 7.1 `/O2` to spill `i` into the dead `pGff` arg slot (`esp+0x2c`), place `bSuccess` at `esp+0x14`, `nCount` at `esp+0x18`, `bEntrySuccess` for loops 1–2 at `esp+0x1c`, and reuse the dead `pStruct` arg slot (`esp+0x30`) for loop 3's `bEntrySuccess`, matching all 314 instructions exactly.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct {
    uint32_t m_nIndex;

    CResStruct() : m_nIndex(0xffffffff) {}
};

struct CResList {
    uint32_t m_nId;
    uint32_t m_nIndex;

    CResList() : m_nId(0xffffffff), m_nIndex(0xffffffff) {}
};

class CResGFF {
public:
    int ReadFieldINT(CResStruct* pStruct, const char* szLabel, int& bSuccess, int nDefault);
    int GetList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    uint32_t GetListCount(CResList* pList);
    int GetListElement(CResStruct* pStruct, CResList* pList, uint32_t nIndex);
};

struct SStatEntry {
    int m_nId;
    int m_nData;
};

template <class T>
class CExoPtrArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElement;

    void Allocate(int nSize);

    void Add(T t) {
        if (m_nNum > m_nAlloc) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 16);
        }
        m_pElement[m_nNum] = t;
        m_nNum++;
    }
};

class CPlayerStats {
public:
    int m_nKills;
    CExoPtrArrayList<SStatEntry*> m_aKillList;
    CExoPtrArrayList<SStatEntry*> m_aSynergyList;
    int m_nHits;
    int m_nHitChances;
    int m_nSuccess;
    int m_nSuccessChances;
    int m_nHighScore;
    CExoPtrArrayList<SStatEntry*> m_aScriptList;
    int m_nRomance;

    int LoadFromGff(CResGFF* pGff, CResStruct* pStruct);
};

int CPlayerStats::LoadFromGff(CResGFF* pGff, CResStruct* pStruct) {
    CResList sList;
    CResStruct sEntry;
    int bSuccess;
    uint32_t i;
    uint32_t nCount;

    m_nKills = pGff->ReadFieldINT(pStruct, "Kills", bSuccess, 0);
    m_nRomance = pGff->ReadFieldINT(pStruct, "Romance", bSuccess, 0);
    m_nHits = pGff->ReadFieldINT(pStruct, "Hits", bSuccess, 0);
    m_nHitChances = pGff->ReadFieldINT(pStruct, "HitChances", bSuccess, 0);
    m_nSuccess = pGff->ReadFieldINT(pStruct, "Success", bSuccess, 0);
    m_nSuccessChances = pGff->ReadFieldINT(pStruct, "SuccessChances", bSuccess, 0);
    m_nHighScore = pGff->ReadFieldINT(pStruct, "HighScore", bSuccess, 0);

    if (pGff->GetList(&sList, pStruct, "KillList")) {
        nCount = pGff->GetListCount(&sList);
        for (i = 0; i < nCount; ++i) {
            if (pGff->GetListElement(&sEntry, &sList, i)) {
                SStatEntry* pEntry = new SStatEntry;
                int bEntrySuccess;
                pEntry->m_nId = pGff->ReadFieldINT(&sEntry, "App", bEntrySuccess, 0);
                pEntry->m_nData = pGff->ReadFieldINT(&sEntry, "Data", bEntrySuccess, 0);
                m_aKillList.Add(pEntry);
            }
        }
    }

    if (pGff->GetList(&sList, pStruct, "SynergyList")) {
        nCount = pGff->GetListCount(&sList);
        for (i = 0; i < nCount; ++i) {
            if (pGff->GetListElement(&sEntry, &sList, i)) {
                SStatEntry* pEntry = new SStatEntry;
                int bEntrySuccess;
                pEntry->m_nId = pGff->ReadFieldINT(&sEntry, "Syn", bEntrySuccess, 0);
                pEntry->m_nData = pGff->ReadFieldINT(&sEntry, "Data", bEntrySuccess, 0);
                m_aSynergyList.Add(pEntry);
            }
        }
    }

    if (pGff->GetList(&sList, pStruct, "ScriptList")) {
        nCount = pGff->GetListCount(&sList);
        for (i = 0; i < nCount; ++i) {
            if (pGff->GetListElement(&sEntry, &sList, i)) {
                SStatEntry* pEntry = new SStatEntry;
                int bEntrySuccess;
                pEntry->m_nId = pGff->ReadFieldINT(&sEntry, "Ref", bEntrySuccess, 0);
                pEntry->m_nData = pGff->ReadFieldINT(&sEntry, "Data", bEntrySuccess, 0);
                m_aScriptList.Add(pEntry);
            }
        }
    }

    return 1;
}
