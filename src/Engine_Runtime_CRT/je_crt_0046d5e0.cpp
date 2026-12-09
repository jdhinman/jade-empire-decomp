// Function: je_crt_0046d5e0
// Address:  0x0046d5e0 (1103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:23:08.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046d5e0
/*
 * Notes:
 * Subsystem & Role:
 * CCombatStyleData::LoadStyleFromGFF (VA 0x0046d5e0, 1,103 bytes, __thiscall, 2 stack args `CResGFF* pRes, CResStruct* pStruct`, ret 0x8) loads combat style properties from a GFF struct, optionally populates default fields from the global combat-style 2DA table, initializes runtime visuals, and parses the "ResistList" GFF list into dynamically allocated resistance entries.
 * 
 * Struct Layouts & Key Offsets:
 * - CCombatStyleData (this in ECX):
 *   - +0x00 (uint32_t): m_nStyleId, index into the combat style table.
 *   - +0x68, +0x6c (float): m_fField68, m_fField6C populated from row +0x48 and +0x4c (default 0.0f).
 *   - +0x78, +0x7c, +0x8c, +0x90, +0xa0 (int): style integer parameters populated from row +0x04, +0x08, +0x44, +0x1c, +0x30 (default 0).
 *   - +0x80, +0x94, +0xa4 (CExoString): resource names assigned via CResRef::GetResRefStr (0x00654ea0) + CExoString::operator= (0x006537b0) from row +0x0c, +0x20, +0x34 (fallback empty CResRef at CStyleTable+0x7c).
 *   - +0xc0 (int): m_bUseTableDefaults; when non-zero, loads all 10 fields from g_pAppManager->m_pRules->m_pStyleTable.
 *   - +0x104 (CExoArrayList<CResistEntry*>, 12 bytes): list of 8-byte CResistEntry records (int m_nResistStyle, float m_fResistAmount).
 * - CAppManager (+0xac -> CRulesManager*, +0x0c -> CStyleTable*): CStyleTable holds a CStyleRowArray at +0x4c (`CStyleRow* m_pData`, `uint32_t m_nCount`) of 0xbc-byte (188-byte) rows and an empty CResRef at +0x7c.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `bSuccess = 1`, ANDs it with `LoadBaseFromGFF(pRes, pStruct)` (0x0046b970).
 * 2. If `m_bUseTableDefaults` (+0xc0) is non-zero, queries 10 style-table getters on `g_pAppManager->m_pRules->m_pStyleTable` using `m_nStyleId`.
 * 3. ANDs `bSuccess` with `InitStyleVisuals()` (0x0046c820).
 * 4. Fetches "ResistList" via `CResGFF::GetList` (0x006518b0); returns 0 immediately if missing.
 * 5. Iterates `0..GetListCount(&resistList)-1` (0x00651030): retrieves each element struct (0x00651090), allocates an 8-byte `CResistEntry`, reads "ResistStyle" (INT, 0x00651bf0) and, if `bFieldOk`, "ResistAmount" (FLOAT, 0x00651c70). Appends valid entries to `m_aResistList` (with exobase.h line 0x77c assert and growth via 0x00459c50) or frees failed allocations, then returns `bSuccess`.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2 /G7). Wrapping the row buffer in `CStyleRowArray` with an `if (nId < m_nCount)` `Get()` method prevents CSE across the double `GetRow(nId)` pattern in each getter and yields the exact 0x18-byte stack frame and register coloring across all 377 instructions.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoStringWrap {
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringWrap& operator=(const char* szStr);
};

struct CResRefWrap {
    char m_resRef[16];

    const char* GetResRefStr() const;
};

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pData;

    void Allocate(int nSize);

    void Add(T elem) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pData[m_nCount] = elem;
        m_nCount++;
    }
};

struct CStyleRow {
    unsigned char m_pad00[0x04];
    int m_nField04;         // +0x04
    int m_nField08;         // +0x08
    CResRefWrap m_resRef0C; // +0x0c (16 bytes)
    int m_nField1C;         // +0x1c
    CResRefWrap m_resRef20; // +0x20 (16 bytes)
    int m_nField30;         // +0x30
    CResRefWrap m_resRef34; // +0x34 (16 bytes)
    int m_nField44;         // +0x44
    float m_fField48;       // +0x48
    float m_fField4C;       // +0x4c
    unsigned char m_pad50[0x6c]; // total 0xbc
};

struct CStyleRowArray {
    CStyleRow* m_pData;
    uint32_t m_nCount;

    CStyleRow* Get(uint32_t nId) {
        if (nId < m_nCount) {
            return &m_pData[nId];
        }
        return 0;
    }
};

struct CStyleTable {
    unsigned char m_pad00[0x4c];
    CStyleRowArray m_aRows;     // +0x4c
    unsigned char m_pad54[0x28];
    CResRefWrap m_emptyResRef;  // +0x7c

    CStyleRow* GetRow(uint32_t nId) {
        return m_aRows.Get(nId);
    }

    int GetField04(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_nField04;
        }
        return 0;
    }

    int GetField08(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_nField08;
        }
        return 0;
    }

    const CResRefWrap& GetResRef0C(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_resRef0C;
        }
        return m_emptyResRef;
    }

    int GetField1C(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_nField1C;
        }
        return 0;
    }

    const CResRefWrap& GetResRef20(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_resRef20;
        }
        return m_emptyResRef;
    }

    int GetField30(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_nField30;
        }
        return 0;
    }

    const CResRefWrap& GetResRef34(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_resRef34;
        }
        return m_emptyResRef;
    }

    int GetField44(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_nField44;
        }
        return 0;
    }

    float GetField48(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_fField48;
        }
        return 0.0f;
    }

    float GetField4C(uint32_t nId) {
        if (GetRow(nId)) {
            return GetRow(nId)->m_fField4C;
        }
        return 0.0f;
    }
};

struct CRulesManager {
    unsigned char m_pad00[0x0c];
    CStyleTable* m_pStyleTable;
};

struct CAppManager {
    unsigned char m_pad00[0xac];
    CRulesManager* m_pRules;
};

extern CAppManager* g_pAppManager;

struct CResStruct {
    uint32_t m_nId;
    CResStruct() : m_nId(0xffffffffu) {}
};

struct CResList {
    uint32_t m_nId;
    uint32_t m_nIndex;
    CResList() : m_nId(0xffffffffu), m_nIndex(0xffffffffu) {}
};

struct CResGFF {
    int GetList(CResList* pOutList, CResStruct* pStruct, const char* szFieldName);
    int GetListCount(CResList* pList);
    int GetListElement(CResStruct* pOutStruct, CResList* pList, uint32_t nIndex);
    int ReadFieldINT(CResStruct* pStruct, const char* szFieldName, int* pSuccess, int nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szFieldName, int* pSuccess, float fDefault);
};

struct CResistEntry {
    int m_nResistStyle;
    float m_fResistAmount;
};

struct CCombatStyleData {
    uint32_t m_nStyleId;          // +0x00
    unsigned char m_pad04[0x64];
    float m_fField68;             // +0x68
    float m_fField6C;             // +0x6c
    unsigned char m_pad70[0x08];
    int m_nField78;               // +0x78
    int m_nField7C;               // +0x7c
    CExoStringWrap m_sField80;    // +0x80 (8 bytes)
    unsigned char m_pad88[0x04];
    int m_nField8C;               // +0x8c
    int m_nField90;               // +0x90
    CExoStringWrap m_sField94;    // +0x94 (8 bytes)
    unsigned char m_pad9C[0x04];
    int m_nFieldA0;               // +0xa0
    CExoStringWrap m_sFieldA4;    // +0xa4 (8 bytes)
    unsigned char m_padAC[0x14];
    int m_bUseTableDefaults;      // +0xc0
    unsigned char m_padC4[0x40];
    CExoArrayList<CResistEntry*> m_aResistList; // +0x104

    int LoadBaseFromGFF(CResGFF* pRes, CResStruct* pStruct);
    int InitStyleVisuals();
    int LoadStyleFromGFF(CResGFF* pRes, CResStruct* pStruct);
};

int CCombatStyleData::LoadStyleFromGFF(CResGFF* pRes, CResStruct* pStruct) {
    int bSuccess = 1;
    bSuccess &= LoadBaseFromGFF(pRes, pStruct);

    if (m_bUseTableDefaults) {
        m_nField78 = g_pAppManager->m_pRules->m_pStyleTable->GetField04(m_nStyleId);
        m_nField7C = g_pAppManager->m_pRules->m_pStyleTable->GetField08(m_nStyleId);
        m_sField80 = g_pAppManager->m_pRules->m_pStyleTable->GetResRef0C(m_nStyleId).GetResRefStr();
        m_nField8C = g_pAppManager->m_pRules->m_pStyleTable->GetField44(m_nStyleId);
        m_fField68 = g_pAppManager->m_pRules->m_pStyleTable->GetField48(m_nStyleId);
        m_fField6C = g_pAppManager->m_pRules->m_pStyleTable->GetField4C(m_nStyleId);
        m_nField90 = g_pAppManager->m_pRules->m_pStyleTable->GetField1C(m_nStyleId);
        m_sField94 = g_pAppManager->m_pRules->m_pStyleTable->GetResRef20(m_nStyleId).GetResRefStr();
        m_nFieldA0 = g_pAppManager->m_pRules->m_pStyleTable->GetField30(m_nStyleId);
        m_sFieldA4 = g_pAppManager->m_pRules->m_pStyleTable->GetResRef34(m_nStyleId).GetResRefStr();
    }

    bSuccess &= InitStyleVisuals();

    CResList resistList;
    CResStruct elemStruct;
    if (!pRes->GetList(&resistList, pStruct, "ResistList")) {
        return 0;
    }

    int nCount = pRes->GetListCount(&resistList);
    int bFieldOk = 1;
    for (int i = 0; i < nCount; i++) {
        pRes->GetListElement(&elemStruct, &resistList, i);
        CResistEntry* pEntry = new CResistEntry;
        pEntry->m_nResistStyle = pRes->ReadFieldINT(&elemStruct, "ResistStyle", &bFieldOk, 0);
        if (bFieldOk) {
            pEntry->m_fResistAmount = pRes->ReadFieldFLOAT(&elemStruct, "ResistAmount", &bFieldOk, 0.0f);
        }
        if (bFieldOk) {
            m_aResistList.Add(pEntry);
        } else {
            delete pEntry;
        }
    }

    return bSuccess;
}
