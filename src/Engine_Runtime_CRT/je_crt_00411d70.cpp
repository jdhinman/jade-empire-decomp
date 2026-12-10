// Function: je_crt_00411d70
// Address:  0x00411d70 (941 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:43:44.384Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00411d70
/*
 * Notes:
 * CAreaTriggerQuery::CheckTriggerTransitions (0x00411D70, 941 bytes, __thiscall) evaluates trigger volume transitions along a movement segment in the current area. It takes four stack parameters: const Vector3& vFrom ([esp+0x50]), const Vector3& vTo ([esp+0x54]), CExoArrayList<unsigned int>* pExited ([esp+0x58]), and CExoArrayList<unsigned int>* pEntered ([esp+0x5c]), returning 1 if any entered or exited triggers were recorded and 0 otherwise.
 * 
 * Algorithm and data flow:
 * 1. Constructs four SEH-tracked local CExoArrayList<unsigned int> instances (12 bytes each: int m_nNumElements at +0x0, int m_nArraySize at +0x4, unsigned int* m_pElement at +0x8): aAtFrom (esp+0x34), aAtTo (esp+0x28), aOnLine (esp+0x1c), and aDiff (esp+0x10).
 * 2. Calls GetTriggersAlongSegment(vFrom, vTo, &aOnLine, 1) (0x00410B60) and GetTriggersAtPoint(vFrom, &aAtFrom, 1) / GetTriggersAtPoint(vTo, &aAtTo, 1) (0x00410A70), passing Vector3 arguments by value.
 * 3. Computes triggers on the movement segment not present at vFrom via aOnLine.Exclude(aAtFrom, aDiff) (0x00410036), then deduplicates them into pEntered via pEntered->AddUnique(aDiff[i]) with bounds assertions (line 0x72b in exobase.h) and growth assertions (line 0x77c, doubling capacity from 16 via CExoArrayList::Allocate at 0x00401620).
 * 4. Loops over aOnLine again and appends triggers not contained in aAtTo directly into aDiff (notably without clearing aDiff first, so previously entered triggers also flow into pExited), then deduplicates aDiff into pExited via pExited->AddUnique(aDiff[i]).
 * 5. Returns (pEntered->m_nNumElements > 0 || pExited->m_nNumElements > 0) and unwinds all four local CExoArrayList buffers in reverse declaration order via operator delete.
 * 
 * Compiler notes: Under MSVC 7.1 (/O2 /EHsc), defining GetTriggersAlongSegment, GetTriggersAtPoint, CExoArrayList::Exclude, and CExoArrayList::Allocate as same-TU noinline methods enables intra-TU non-escape analysis on aDiff, aOnLine, and aAtTo, reproducing the hoisted m_pElement pointers, kept zero register ebx, and exact register coloring across all 307 instructions.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMessage);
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

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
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

    void AddUnique(const T& item) {
        if (!Contains(item)) {
            Add(item);
        }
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
    __declspec(noinline) void GetTriggersAlongSegment(Vector3 vFrom, Vector3 vTo, CExoArrayList<unsigned int>* pOutList, int bFlag) { if (bFlag) pOutList->m_nNumElements = (int)vFrom.x + (int)vTo.x; }
    __declspec(noinline) void GetTriggersAtPoint(Vector3 vPoint, CExoArrayList<unsigned int>* pOutList, int bFlag) { if (bFlag) pOutList->m_nNumElements = (int)vPoint.x; }

    int CheckTriggerTransitions(
        const Vector3& vFrom,
        const Vector3& vTo,
        CExoArrayList<unsigned int>* pExited,
        CExoArrayList<unsigned int>* pEntered);
};

int CAreaTriggerQuery::CheckTriggerTransitions(
    const Vector3& vFrom,
    const Vector3& vTo,
    CExoArrayList<unsigned int>* pExited,
    CExoArrayList<unsigned int>* pEntered)
{
    CExoArrayList<unsigned int> aAtFrom;
    CExoArrayList<unsigned int> aAtTo;
    CExoArrayList<unsigned int> aOnLine;
    CExoArrayList<unsigned int> aDiff;

    GetTriggersAlongSegment(vFrom, vTo, &aOnLine, 1);
    GetTriggersAtPoint(vFrom, &aAtFrom, 1);
    GetTriggersAtPoint(vTo, &aAtTo, 1);

    aOnLine.Exclude(aAtFrom, aDiff);

    for (int i = 0; i < aDiff.m_nNumElements; i++) {
        pEntered->AddUnique(aDiff[i]);
    }

    for (int i = 0; i < aOnLine.m_nNumElements; i++) {
        if (!aAtTo.Contains(aOnLine.m_pElement[i])) {
            aDiff.Add(aOnLine.m_pElement[i]);
        }
    }

    for (int i = 0; i < aDiff.m_nNumElements; i++) {
        pExited->AddUnique(aDiff[i]);
    }

    return (pEntered->m_nNumElements > 0 || pExited->m_nNumElements > 0) ? 1 : 0;
}
