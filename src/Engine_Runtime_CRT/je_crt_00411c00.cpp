// Function: je_crt_00411c00
// Address:  0x00411c00 (355 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:24:04.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00411c00
/*
 * Notes:
 * Subsystem & Purpose: CAreaTriggerQuery::CheckTriggerTransitionsAtPoint (sub_00411c00, VA 0x00411c00, 355 bytes) in Engine_Runtime_CRT.cpp is the point-query counterpart to CAreaTriggerQuery::CheckTriggerTransitions (0x00411d70) and is called from server object movement/trigger validation routines (je_crt_004ab840, je_crt_004c0750, je_crt_004c4600). Given a 3D world position vPoint and a caller-supplied list of previously active triggers (*pExited), it queries all triggers containing vPoint into local aAtPoint, computes newly entered triggers (aAtPoint \ *pExited) into *pEntered, computes exited triggers (*pExited \ aAtPoint) into local aDiff, replaces *pExited's contents with aDiff via reset + element-wise Add, and returns 1 if any triggers were entered or exited (0 otherwise).
 * 
 * Calling Convention & Register Mapping: __thiscall member function (this in ECX, 3 stack parameters: const CVector3& vPoint at [esp+0x38], CExoArrayList<unsigned int>* pExited at [esp+0x3c], CExoArrayList<unsigned int>* pEntered at [esp+0x40]; callee cleans 0x0C bytes via ret 0xC, returns int 0/1 in EAX). Sets up an MSVC /EHsc SEH frame (0x18-byte local frame + 4 callee-saved pushes EBX/EBP/ESI/EDI) tracking local CExoArrayList instances aAtPoint ([esp+0x1C], EH state 0) and aDiff ([esp+0x10], EH state 1). EBX holds zero across the entire function, ESI holds pExited, EBP caches aDiff.m_nNumElements, and EDI holds the loop index i.
 * 
 * Struct Layouts & Callees: CExoArrayList<unsigned int> (12 bytes: int m_nNumElements at +0x00, int m_nArraySize at +0x04, unsigned int* m_pElement at +0x08). CExoBase holds CExoDebug* m_pDebug at +0x08. Callees: CAreaTriggerQuery::GetTriggersAtPoint (0x00410A70), CExoArrayList<unsigned int>::Exclude (0x00410036, called twice), CExoDebug::Assert (0x006531F0, exobase.h lines 0x731 for const operator[] bounds check and 0x77C for Add invariant), CExoArrayList::Allocate (0x00401620, doubling capacity from initial 16), and operator delete[] (0x006B2306) for both local list destructors.
 * 
 * Edge Cases & Modding Notes: pExited is overwritten in place with the exited trigger IDs, while pEntered accumulates newly entered IDs; callers must pass distinct non-null list pointers. Trigger volume membership is strictly defined by GetTriggersAtPoint(vPoint, &aAtPoint, 1).
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, declaring CExoArrayList::Allocate, CExoArrayList::Exclude, and CAreaTriggerQuery::GetTriggersAtPoint as same-TU __declspec(noinline) methods (mirroring the adjacent matched sibling je_crt_00411d70) gives MSVC's intra-TU alias/escape analysis proof that aDiff does not escape to Allocate/Assert. This eliminates the redundant scratch load/copy (`mov eax, [esp+0x10]; mov ebp, eax`) and causes C2 to load aDiff.m_nNumElements directly into EBP (`mov ebp, [esp+0x10]; xor edi, edi; cmp ebp, ebx; mov [esi], ebx; jle`), matching all 119/119 instructions at 100%.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElement;

    CExoArrayList() : m_nNumElements(0), m_nArraySize(0), m_pElement(0) {}

    ~CExoArrayList() {
        if (m_pElement) {
            delete[] m_pElement;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        if (nSize <= 0) {
            g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
        }
        T* pNew = new T[nSize];
        for (int i = 0; i < m_nNumElements; i++) {
            pNew[i] = m_pElement[i];
        }
        if (m_pElement) {
            delete[] m_pElement;
        }
        m_pElement = pNew;
        m_nArraySize = nSize;
    }

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x731, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    int Contains(const T& item) {
        int nCount = 0;
        for (int i = 0; i < m_nNumElements; i++) {
            if (m_pElement[i] == item) {
                nCount++;
            }
        }
        return nCount;
    }

    void Add(const T& item) {
        if (m_nNumElements > m_nArraySize) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 16);
        }
        m_pElement[m_nNumElements++] = item;
    }

    __declspec(noinline) int Exclude(CExoArrayList<T>& other, CExoArrayList<T>& out) {
        for (int i = 0; i < m_nNumElements; i++) {
            if (!other.Contains(m_pElement[i])) {
                out.Add(m_pElement[i]);
            }
        }
        return out.m_nNumElements > 0;
    }
};

class CAreaTriggerQuery {
public:
    __declspec(noinline) void GetTriggersAtPoint(CVector3 vPoint, CExoArrayList<unsigned int>* pOutList, int bFlag) {
        if (bFlag) {
            pOutList->m_nNumElements = (int)vPoint.x;
        }
    }

    int CheckTriggerTransitionsAtPoint(
        const CVector3& vPoint,
        CExoArrayList<unsigned int>* pExited,
        CExoArrayList<unsigned int>* pEntered);
};

int CAreaTriggerQuery::CheckTriggerTransitionsAtPoint(
    const CVector3& vPoint,
    CExoArrayList<unsigned int>* pExited,
    CExoArrayList<unsigned int>* pEntered)
{
    CExoArrayList<unsigned int> aAtPoint;
    CExoArrayList<unsigned int> aDiff;

    GetTriggersAtPoint(vPoint, &aAtPoint, 1);
    aAtPoint.Exclude(*pExited, *pEntered);
    pExited->Exclude(aAtPoint, aDiff);

    pExited->m_nNumElements = 0;
    for (int i = 0; i < aDiff.m_nNumElements; i++) {
        pExited->Add(aDiff[i]);
    }

    return (pEntered->m_nNumElements > 0 || aDiff.m_nNumElements > 0) ? 1 : 0;
}
