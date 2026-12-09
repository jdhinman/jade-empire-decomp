// Function: je_crt_00472cf0
// Address:  0x00472cf0 (696 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:00:14.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472cf0
/*
 * Notes:
 * Function Role & Subsystem:
 * `CNWSScriptVarTable::LoadVarTable(CResGFF* pRes, CResStruct* pStruct)` (0x00472cf0, 696 B) deserializes a persisted NWScript local variable table from a BioWare GFF `"VarTable"` list field into a `CNWSScriptVarTable` instance during save/area/object loading.
 * 
 * Parameters & Key Data Structures:
 * - `this` (`CNWSScriptVarTable*`): Script variable table providing `MatchIndex(uint32_t nId, uint16_t nNumber, uint32_t nType, int bCreate)` returning `CNWSScriptVar*` (value payload union at offset `+0x08`) and `SetLocation(uint32_t nId, uint16_t nNumber, CScriptLocation cLocation)`.
 * - `pRes` (`CResGFF*`): GFF reader interface providing `GetList`, `GetListCount`, `GetListElement`, `GetStructFromStruct`, and typed `ReadField*` accessors.
 * - `pStruct` (`CResStruct*`): Parent GFF struct containing the optional `"VarTable"` list.
 * - `CScriptLocation` (28 bytes / 7 dwords) with non-trivial constructor/destructor and bitwise copy semantics, and 12-byte `CExoString` (`m_sString`, `m_nBufferLength`, `m_nPoolId`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `CResStruct`/`CResList` handles (`-1`), `CScriptLocation cLocation`, and `CExoString sValue`.
 * 2. Looks up `"VarTable"` via `pRes->GetList(&cVarList, pStruct, "VarTable")`. If present, iterates `i` from `0` while `i < pRes->GetListCount(&cVarList)`.
 * 3. For each entry struct, reads `"ID"` (`DWORD`), `"Number"` (`WORD`), and `"Type"` (`WORD`), then dispatches via a 5-entry jump table (`1..5`):
 *    - Case 1 (Int): reads `"Value"` (`INT`), calls `MatchIndex(nId, nNumber, 1, 1)`, stores `m_nValue` at `+0x08`.
 *    - Case 2 (Float): reads `"Value"` (`FLOAT`, default `0.0f`), calls `MatchIndex(nId, nNumber, 2, 1)`, stores `m_fValue` at `+0x08`.
 *    - Case 3 (String): constructs named `CExoString sDefault("")` and reads `"Type"` (`CExoString`) into `sValue` (note: original engine quirk reads `"Type"` rather than `"Value"` and does not call a string setter).
 *    - Case 4 (Object): reads `"Value"` (`DWORD`), calls `MatchIndex(nId, nNumber, 4, 1)`, stores `m_oidValue` at `+0x08`.
 *    - Case 5 (Location): fetches nested `"Value"` struct, calls `cLocation.LoadLocation(pRes, &cLocStruct)`, and calls `SetLocation(nId, nNumber, cLocation)` passing `cLocation` by value (`rep movsd` of 7 dwords).
 * 
 * Compiler Codegen Details:
 * - MSVC 7.1 `/O2 /EHsc` emits a 4-state C++ EH unwind table (`cLocation` state 0, `sValue` state 1, named `sDefault` state 2, `ReadFieldCExoString` sret temporary state 3) with a `0x58`-byte local frame and dense 5-entry switch table (`add eax, -1; cmp eax, 4; ja`).
 * - Keeping `nNumber` as `uint16_t` avoids zero-extension (`movzx`) before `MatchIndex`/`SetLocation`, and declaring `CExoString sDefault("")` as a named local in case 3 aligns the three `CExoString` stack slots (`0x28`, `0x34`, `0x40`) and emits `lea ecx, [esp+0x28]; push ecx`.
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* pSource);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
};

class CResStruct {
public:
    uint32_t m_nId;
    CResStruct() : m_nId(0xffffffff) {}
};

class CResList {
public:
    uint32_t m_nId;
    uint32_t m_nCount;
    CResList() : m_nId(0xffffffff), m_nCount(0xffffffff) {}
};

class CResGFF {
public:
    int GetList(CResList* pList, CResStruct* pStruct, char* szFieldID);
    uint32_t GetListCount(CResList* pList);
    int GetListElement(CResStruct* pStruct, CResList* pList, uint32_t nIndex);
    int GetStructFromStruct(CResStruct* pDest, CResStruct* pSource, char* szFieldID);

    uint16_t ReadFieldWORD(CResStruct* pStruct, char* szFieldID, int* pbSuccess, uint16_t nDefault);
    uint32_t ReadFieldDWORD(CResStruct* pStruct, char* szFieldID, int* pbSuccess, uint32_t nDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, char* szFieldID, int* pbSuccess, int32_t nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, char* szFieldID, int* pbSuccess, float fDefault);
    CExoString ReadFieldCExoString(CResStruct* pStruct, char* szFieldID, int* pbSuccess, const CExoString& sDefault);
};

class CScriptLocation {
public:
    uint32_t m_aData[7];

    CScriptLocation();
    ~CScriptLocation();

    int LoadLocation(CResGFF* pRes, CResStruct* pStruct);
};

struct CNWSScriptVar {
    uint32_t m_nId;
    uint32_t m_nType;
    union {
        int32_t m_nValue;
        float m_fValue;
        uint32_t m_oidValue;
    };
};

class CNWSScriptVarTable {
public:
    CNWSScriptVar* MatchIndex(uint32_t nId, uint16_t nNumber, uint32_t nType, int bCreate);
    void SetLocation(uint32_t nId, uint16_t nNumber, CScriptLocation cLocation);

    void LoadVarTable(CResGFF* pRes, CResStruct* pStruct);
};

void CNWSScriptVarTable::LoadVarTable(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct cEntryStruct;
    CResStruct cLocStruct;
    CResList cVarList;
    CScriptLocation cLocation;
    CExoString sValue;
    int bSuccess;

    if (pRes->GetList(&cVarList, pStruct, "VarTable")) {
        for (uint32_t i = 0; i < pRes->GetListCount(&cVarList); i++) {
            pRes->GetListElement(&cEntryStruct, &cVarList, i);
            uint32_t nId = pRes->ReadFieldDWORD(&cEntryStruct, "ID", &bSuccess, 0);
            uint16_t nNumber = pRes->ReadFieldWORD(&cEntryStruct, "Number", &bSuccess, 0);
            uint16_t nType = pRes->ReadFieldWORD(&cEntryStruct, "Type", &bSuccess, 0);

            switch (nType) {
            case 2: {
                float fVal = pRes->ReadFieldFLOAT(&cEntryStruct, "Value", &bSuccess, 0.0f);
                CNWSScriptVar* pVar = MatchIndex(nId, nNumber, 2, 1);
                pVar->m_fValue = fVal;
                break;
            }
            case 1: {
                int32_t nVal = pRes->ReadFieldINT(&cEntryStruct, "Value", &bSuccess, 0);
                CNWSScriptVar* pVar = MatchIndex(nId, nNumber, 1, 1);
                pVar->m_nValue = nVal;
                break;
            }
            case 5: {
                pRes->GetStructFromStruct(&cLocStruct, &cEntryStruct, "Value");
                cLocation.LoadLocation(pRes, &cLocStruct);
                SetLocation(nId, nNumber, cLocation);
                break;
            }
            case 4: {
                uint32_t oidVal = pRes->ReadFieldDWORD(&cEntryStruct, "Value", &bSuccess, 0);
                CNWSScriptVar* pVar = MatchIndex(nId, nNumber, 4, 1);
                pVar->m_oidValue = oidVal;
                break;
            }
            case 3: {
                CExoString sDefault("");
                sValue = pRes->ReadFieldCExoString(&cEntryStruct, "Type", &bSuccess, sDefault);
                break;
            }
            }
        }
    }
}
