// Function: je_crt_00478ac0
// Address:  0x00478ac0 (710 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:45:45.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478ac0
/*
 * Notes:
 * CScriptEvent::SaveEvent (0x00478ac0, 710 bytes) serializes a BioWare Aurora scripting event object into a GFF resource structure for savegame persistence.
 * 
 * Parameters and key structures:
 * - this (ECX): CScriptEvent containing uint16_t m_nType (+0x00) and four CExoArrayList<T> parameter tables: m_aIntegers (+0x04), m_aFloats (+0x10), m_aStrings (+0x1c), and m_aObjectIds (+0x28). Each CExoArrayList<T> is 12 bytes ({ m_nCount, m_nAllocated, m_pElements }) with bounds-checked operator[] asserting at "../commoninclude\\exobase.h" line 0x72b via g_pExoBase->m_pDebug->Assert.
 * - pRes (stack +0x4): CResGFF writer instance providing AddList, AddStructToList (struct ID 0x69), and typed WriteField* helpers.
 * - pStruct (stack +0x8): destination CResStruct receiving the serialized event fields.
 * 
 * Algorithm and side effects:
 * 1. Initializes stack-local CResStruct (4 bytes, -1) and CResList (8 bytes, -1/-1) handles.
 * 2. Writes non-zero m_nType as WORD field "EventType".
 * 3. For each non-empty parameter list ("IntList", "FloatList", "StringList", "ObjectList"), adds a GFF list and iterates element-by-element, appending a struct (ID 0x69) for every slot and writing a "Parameter" field only when the value is non-default (non-zero int/float/object ID, or string unequal to empty CExoString("")). Always returns 1.
 * 
 * Compiler details:
 * Compiled with MSVC 7.1 (/O2 /EHsc /G7). Calling inline CExoArrayList::GetCount() in the four outer guards yields exact mov eax/[esi+4]; test eax, eax and assigns pStruct to EBX and pRes to EBP. Naming the local CExoString sEmpty("") before indexing m_aStrings[i] into a reference reproduces the single-state SEH unwind scope (0x18 local bytes) and avoids duplicate bounds checks.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* pText);
    ~CExoString();
    int32_t operator==(const CExoString& sOther) const;
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;     // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pElements;       // +0x08

    int32_t GetCount() const { return m_nCount; }

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int32_t m_nId;
    int32_t m_nListData;
    CResList() : m_nId(-1), m_nListData(-1) {}
};

class CResGFF {
public:
    void WriteFieldWORD(CResStruct* pStruct, uint16_t nValue, const char* szLabel);
    void WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szLabel);
    void WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szLabel);
    void WriteFieldCEXOSTRING(CResStruct* pStruct, const CExoString& sValue, const char* szLabel);
    void WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szLabel);
    void AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    void AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nStructId);
};

class CScriptEvent {
public:
    uint16_t m_nType;                         // +0x00
    uint16_t m_nPad02;                        // +0x02
    CExoArrayList<int32_t> m_aIntegers;       // +0x04
    CExoArrayList<float> m_aFloats;           // +0x10
    CExoArrayList<CExoString> m_aStrings;     // +0x1c
    CExoArrayList<uint32_t> m_aObjectIds;     // +0x28

    int32_t SaveEvent(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CScriptEvent::SaveEvent(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct paramStruct;
    CResList paramList;

    if (m_nType != 0) {
        pRes->WriteFieldWORD(pStruct, m_nType, "EventType");
    }

    if (m_aIntegers.GetCount() > 0) {
        pRes->AddList(&paramList, pStruct, "IntList");
        for (int32_t i = 0; i < m_aIntegers.m_nCount; i++) {
            pRes->AddStructToList(&paramStruct, &paramList, 0x69);
            int32_t nVal = m_aIntegers[i];
            if (nVal != 0) {
                pRes->WriteFieldINT(&paramStruct, nVal, "Parameter");
            }
        }
    }

    if (m_aFloats.GetCount() > 0) {
        pRes->AddList(&paramList, pStruct, "FloatList");
        for (int32_t i = 0; i < m_aFloats.m_nCount; i++) {
            pRes->AddStructToList(&paramStruct, &paramList, 0x69);
            float fVal = m_aFloats[i];
            if (fVal != 0.0f) {
                pRes->WriteFieldFLOAT(&paramStruct, fVal, "Parameter");
            }
        }
    }

    if (m_aStrings.GetCount() > 0) {
        pRes->AddList(&paramList, pStruct, "StringList");
        for (int32_t i = 0; i < m_aStrings.m_nCount; i++) {
            pRes->AddStructToList(&paramStruct, &paramList, 0x69);
            CExoString sEmpty("");
            CExoString& sVal = m_aStrings[i];
            if (!(sVal == sEmpty)) {
                pRes->WriteFieldCEXOSTRING(&paramStruct, sVal, "Parameter");
            }
        }
    }

    if (m_aObjectIds.GetCount() > 0) {
        pRes->AddList(&paramList, pStruct, "ObjectList");
        for (int32_t i = 0; i < m_aObjectIds.m_nCount; i++) {
            pRes->AddStructToList(&paramStruct, &paramList, 0x69);
            uint32_t nObjId = m_aObjectIds[i];
            if (nObjId != 0) {
                pRes->WriteFieldDWORD(&paramStruct, nObjId, "Parameter");
            }
        }
    }

    return 1;
}
