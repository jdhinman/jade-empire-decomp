// Function: je_crt_004794e0
// Address:  0x004794e0 (1012 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:01:13.758Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004794e0
/*
 * Notes:
 * CScriptEvent::LoadEvent (VA 0x004794E0, 1,012 bytes, Engine_Runtime_CRT.cpp) deserializes a saved script event's type identifier and typed parameter lists (IntList, FloatList, StringList, ObjectList) from a GFF struct into the CScriptEvent instance's four CAuroraArray containers.
 * 
 * Parameters and key structures:
 * - __thiscall on CScriptEvent (this in ECX -> EDI, saved at [esp+0x14]) taking (CResGFF* pRes, CResStruct* pStruct) (ret 0x8).
 * - CScriptEvent layout: m_nEventType (+0x00, uint16), m_arrInts (+0x04, CAuroraArray<int>), m_arrFloats (+0x10, CAuroraArray<float>), m_arrStrings (+0x1C, CAuroraArray<CExoStringLocal>), and m_arrObjects (+0x28, CAuroraArray<uint32>).
 * - Stack locals (sub esp, 0x38): int bSuccess (reusing dead pRes parameter slot), CResStruct itemStruct (initialized to -1), CResList list (8 bytes initialized to -1, -1), and inside the StringList branch a CExoStringLocal sVal protected by SEH unwind state 0.
 * 
 * Algorithm and side effects:
 * 1. Reads "EventType" via pRes->ReadFieldWORD (0x00651AE0, default 0) into m_nEventType (+0x00).
 * 2. If pRes->GetList(&list, pStruct, "IntList") (0x006518B0) succeeds, iterates i = 0..GetListCount(&list)-1 (0x00651030), fetching each element via GetListElement (0x00651090), reading "Parameter" via ReadFieldINT (0x00651BF0), and appending to m_arrInts (+0x04).
 * 3. Repeats for "FloatList" using ReadFieldFLOAT (0x00651C70, x87 fstp/fld spill) into m_arrFloats (+0x10, Allocate 0x00478880).
 * 4. Repeats for "StringList" using a scoped CExoStringLocal sVal (EH states 0..2) and ReadFieldCExoString (0x00651E90, default "") into m_arrStrings (+0x1C, Allocate 0x00478780, 12-byte stride element copy via operator= 0x00653700).
 * 5. Repeats for "ObjectList" using ReadFieldDWORD (0x00651B70) into m_arrObjects (+0x28), then returns 1.
 * 
 * Compiler codegen details:
 * - All four CAuroraArray::Add expansions inline the bounds assertion at line 0x77C of "../commoninclude\\exobase.h" and doubling growth from 16; m_arrStrings uses post-increment m_pData[m_nCount++] = elem so m_nCount increments before operator= (matching L232-L238 exactly across all 322/322 instructions).
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBaseLocal {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
};

extern CExoBaseLocal* g_pExoBase;

template <class T>
class CAuroraArray {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pData;

    void Allocate(int nNewSize);

    void Add(const T& elem) {
        if (m_nCount > m_nAlloc) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc != 0 ? m_nAlloc * 2 : 16);
        }
        m_pData[m_nCount] = elem;
        m_nCount++;
    }

    void AddObj(const T& elem) {
        if (m_nCount > m_nAlloc) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc != 0 ? m_nAlloc * 2 : 16);
        }
        m_pData[m_nCount++] = elem;
    }
};

struct CResStruct {
    int m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int m_nA;
    int m_nB;
    CResList() : m_nA(-1), m_nB(-1) {}
};

class CResGFF {
public:
    unsigned short ReadFieldWORD(CResStruct* pStruct, const char* szLabel, int* pSuccess, unsigned short nDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* szLabel, int* pSuccess, int nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStruct, const char* szLabel, int* pSuccess, unsigned int nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szLabel, int* pSuccess, float fDefault);
    CExoStringLocal ReadFieldCExoString(CResStruct* pStruct, const char* szLabel, int* pSuccess, const CExoStringLocal& sDefault);
    int GetList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    unsigned int GetListCount(CResList* pList);
    int GetListElement(CResStruct* pOutStruct, CResList* pList, unsigned int nIdx);
};

class CScriptEvent {
public:
    unsigned short m_nEventType;
    unsigned short m_pad02;
    CAuroraArray<int> m_arrInts;
    CAuroraArray<float> m_arrFloats;
    CAuroraArray<CExoStringLocal> m_arrStrings;
    CAuroraArray<unsigned int> m_arrObjects;

    int LoadEvent(CResGFF* pRes, CResStruct* pStruct);
};

int CScriptEvent::LoadEvent(CResGFF* pRes, CResStruct* pStruct) {
    int bSuccess;
    CResStruct itemStruct;
    CResList list;

    m_nEventType = pRes->ReadFieldWORD(pStruct, "EventType", &bSuccess, 0);

    if (pRes->GetList(&list, pStruct, "IntList")) {
        for (unsigned int i = 0; i < pRes->GetListCount(&list); i++) {
            pRes->GetListElement(&itemStruct, &list, i);
            int nVal = pRes->ReadFieldINT(&itemStruct, "Parameter", &bSuccess, 0);
            m_arrInts.Add(nVal);
        }
    }

    if (pRes->GetList(&list, pStruct, "FloatList")) {
        for (unsigned int i = 0; i < pRes->GetListCount(&list); i++) {
            pRes->GetListElement(&itemStruct, &list, i);
            float fVal = pRes->ReadFieldFLOAT(&itemStruct, "Parameter", &bSuccess, 0.0f);
            m_arrFloats.Add(fVal);
        }
    }

    if (pRes->GetList(&list, pStruct, "StringList")) {
        CExoStringLocal sVal;
        for (unsigned int i = 0; i < pRes->GetListCount(&list); i++) {
            pRes->GetListElement(&itemStruct, &list, i);
            sVal = pRes->ReadFieldCExoString(&itemStruct, "Parameter", &bSuccess, "");
            m_arrStrings.AddObj(sVal);
        }
    }

    if (pRes->GetList(&list, pStruct, "ObjectList")) {
        for (unsigned int i = 0; i < pRes->GetListCount(&list); i++) {
            pRes->GetListElement(&itemStruct, &list, i);
            unsigned int nObjId = pRes->ReadFieldDWORD(&itemStruct, "Parameter", &bSuccess, 0);
            m_arrObjects.Add(nObjId);
        }
    }

    return 1;
}
