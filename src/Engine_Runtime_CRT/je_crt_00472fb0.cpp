// Function: je_crt_00472fb0
// Address:  0x00472fb0 (1292 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:09:02.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472fb0
/*
 * Notes:
 * Subsystem & Role:
 * `CNWSScriptVarTable::SaveVarTable` (`Engine_Runtime_CRT.cpp`) serializes a game object's local NWScript variable table (`VarTable`) into a GFF resource structure for savegames and area/module persistence.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CNWSScriptVarTable*`): owns `m_lVarList` (`CExoArrayList<CNWSScriptVar>`) at offset `+0x00` (`m_nNum` at `+0x00`, `m_nArraySize` at `+0x04`, `m_pElements` at `+0x08`).
 * - `pRes` (`CResGFF*`): target GFF writer.
 * - `pStruct` (`CResStruct*`): parent GFF struct receiving the `"VarTable"` list.
 * - `CNWSScriptVar` (12 bytes): `unsigned long m_nID` (`+0x00`), `unsigned short m_nNumber` (`+0x04`), `unsigned short m_nType` (`+0x06`), and a 4-byte value union (`m_nValue`/`m_fValue`/`m_oidValue`/`m_pValue`) at `+0x08`.
 * - `CResStruct` (4 bytes, initialized to `0xffffffff`), `CResList` (8 bytes, initialized to `0xffffffff, 0xffffffff`), and `CScriptLocation` (28 bytes / 7 dwords, SEH-managed).
 * 
 * Algorithm & Side Effects:
 * Creates the `"VarTable"` GFF list via `pRes->AddList(&cList, pStruct, "VarTable")` and iterates `i = 0 .. m_lVarList.m_nNum - 1`. For each entry, appends a list element (`AddListElement(&cVarStruct, &cList, 0)`), writes non-zero `"ID"`, `"Number"`, and `"Type"` fields via 4-argument default-skipping `CResGFF::WriteField*` helpers, and dispatches on `m_nType` (`1`=int, `2`=float, `3`=CExoString, `4`=object ID, `5`=CScriptLocation). Types 1–4 write `"Value"` when non-default (`0`, `0.0f`, `""`, `0`), while type 5 calls `GetLocation`, adds a `"Value"` child struct (`type=1`), and calls `cLoc.SaveLocation(pRes, &cLocStruct)`.
 * 
 * Codegen Notes:
 * MSVC 7.1 emits a 5-entry direct jump table in source case order (`2, 1, 5, 4, 3`), inlines `GetInt`, `GetFloat`, `GetObject` (pre-initializing `oidResult = OBJECT_INVALID` before `MatchIndex`), and inlines the 4-arg `WriteField*` default wrappers—explaining right-to-left construction of `CExoString("")` before `GetString(...)` in case 3 under SEH states 1 and 2.
 */

// CNWSScriptVarTable::SaveVarTable - BioWare Aurora Engine Script Variable Table GFF Serialization

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
};

extern CExoBase* g_pExoBase;
extern unsigned long OBJECT_INVALID;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(const char* szStr);
    ~CExoString();
    int operator==(const CExoString& rOther) const;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CResStruct {
    unsigned long m_nStructIndex;
    CResStruct() : m_nStructIndex(0xffffffff) {}
};

struct CResList {
    unsigned long m_nListIndex;
    unsigned long m_nFieldIndex;
    CResList() : m_nListIndex(0xffffffff), m_nFieldIndex(0xffffffff) {}
};

class CResGFF {
public:
    void AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    void AddListElement(CResStruct* pStruct, CResList* pList, unsigned long nType);
    void AddStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, const char* szLabel, unsigned long nType);

    void WriteFieldWORD(CResStruct* pStruct, unsigned short nVal, const char* szLabel);
    void WriteFieldDWORD(CResStruct* pStruct, unsigned long nVal, const char* szLabel);
    void WriteFieldINT(CResStruct* pStruct, int nVal, const char* szLabel);
    void WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szLabel);
    void WriteFieldCExoString(CResStruct* pStruct, const CExoString& sVal, const char* szLabel);

    void WriteFieldWORD(CResStruct* pStruct, unsigned short nVal, const char* szLabel, unsigned short nDefault) {
        if (nVal != nDefault) {
            WriteFieldWORD(pStruct, nVal, szLabel);
        }
    }
    void WriteFieldDWORD(CResStruct* pStruct, unsigned long nVal, const char* szLabel, unsigned long nDefault) {
        if (nVal != nDefault) {
            WriteFieldDWORD(pStruct, nVal, szLabel);
        }
    }
    void WriteFieldINT(CResStruct* pStruct, int nVal, const char* szLabel, int nDefault) {
        if (nVal != nDefault) {
            WriteFieldINT(pStruct, nVal, szLabel);
        }
    }
    void WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szLabel, float fDefault) {
        if (fVal != fDefault) {
            WriteFieldFLOAT(pStruct, fVal, szLabel);
        }
    }
    void WriteFieldCExoString(CResStruct* pStruct, const CExoString& sVal, const char* szLabel, const CExoString& sDefault) {
        if (!(sVal == sDefault)) {
            WriteFieldCExoString(pStruct, sVal, szLabel);
        }
    }
};

class CScriptLocation {
public:
    unsigned long m_aData[7];

    CScriptLocation();
    ~CScriptLocation();
    void SaveLocation(CResGFF* pRes, CResStruct* pStruct);
};

struct CNWSScriptVar {
    unsigned long m_nID;      // +0x00
    unsigned short m_nNumber; // +0x04
    unsigned short m_nType;   // +0x06
    union {
        int m_nValue;
        float m_fValue;
        unsigned long m_oidValue;
        void* m_pValue;
    };                        // +0x08
};

class CNWSScriptVarTable {
public:
    CExoArrayList<CNWSScriptVar> m_lVarList; // +0x00

    CNWSScriptVar* MatchIndex(unsigned long nID, unsigned short nNumber, unsigned short nType, int bCreate);
    CExoString GetString(unsigned long nID, unsigned short nNumber);
    CScriptLocation GetLocation(unsigned long nID, unsigned short nNumber);

    int GetInt(unsigned long nID, unsigned short nNumber) {
        CNWSScriptVar* pVar = MatchIndex(nID, nNumber, 1, 0);
        if (pVar) {
            return pVar->m_nValue;
        }
        return 0;
    }

    float GetFloat(unsigned long nID, unsigned short nNumber) {
        CNWSScriptVar* pVar = MatchIndex(nID, nNumber, 2, 0);
        if (pVar) {
            return pVar->m_fValue;
        }
        return 0.0f;
    }

    unsigned long GetObject(unsigned long nID, unsigned short nNumber) {
        unsigned long oidResult = OBJECT_INVALID;
        CNWSScriptVar* pVar = MatchIndex(nID, nNumber, 4, 0);
        if (pVar) {
            oidResult = pVar->m_oidValue;
        }
        return oidResult;
    }

    void SaveVarTable(CResGFF* pRes, CResStruct* pStruct);
};

void CNWSScriptVarTable::SaveVarTable(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct cVarStruct;
    CResStruct cLocStruct;
    CResList cList;
    CScriptLocation cLoc;

    pRes->AddList(&cList, pStruct, "VarTable");

    for (int i = 0; i < m_lVarList.m_nNum; i++) {
        pRes->AddListElement(&cVarStruct, &cList, 0);
        pRes->WriteFieldDWORD(&cVarStruct, m_lVarList[i].m_nID, "ID", 0);
        pRes->WriteFieldWORD(&cVarStruct, m_lVarList[i].m_nNumber, "Number", 0);
        pRes->WriteFieldWORD(&cVarStruct, m_lVarList[i].m_nType, "Type", 0);

        switch (m_lVarList[i].m_nType) {
        case 2:
            pRes->WriteFieldFLOAT(&cVarStruct, GetFloat(m_lVarList[i].m_nID, m_lVarList[i].m_nNumber), "Value", 0.0f);
            break;
        case 1:
            pRes->WriteFieldINT(&cVarStruct, GetInt(m_lVarList[i].m_nID, m_lVarList[i].m_nNumber), "Value", 0);
            break;
        case 5:
            cLoc = GetLocation(m_lVarList[i].m_nID, m_lVarList[i].m_nNumber);
            pRes->AddStruct(&cLocStruct, &cVarStruct, "Value", 1);
            cLoc.SaveLocation(pRes, &cLocStruct);
            break;
        case 4:
            pRes->WriteFieldDWORD(&cVarStruct, GetObject(m_lVarList[i].m_nID, m_lVarList[i].m_nNumber), "Value", 0);
            break;
        case 3:
            pRes->WriteFieldCExoString(&cVarStruct, GetString(m_lVarList[i].m_nID, m_lVarList[i].m_nNumber), "Value", "");
            break;
        }
    }
}
