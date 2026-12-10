// Function: je_crt_00479160
// Address:  0x00479160 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:43:00.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479160
/*
 * Notes:
 * CActionParamTable::SetValueAt assigns an integer value into an embedded dynamic integer array at offset 0x28 (CExoArrayList<int>), growing the array capacity on demand when the requested index exceeds or equals the current element count. Parameters: implicit this pointer in ecx (CActionParamTable*), integer nIndex, and integer nValue. If nIndex >= m_aValues.m_nNum, the function calls CExoArrayListInt::Allocate(nIndex + 1) to ensure storage covers the target slot. It then indexes m_aValues[nIndex] using the bounds-checked CExoArrayList::operator[] from exobase.h line 0x72b, which invokes g_pExoGlobals->m_pAssertHandler->LogAssert on out-of-range indices (negative or >= m_nNum) before writing nValue into m_pElement[nIndex]. Side effects include potential heap reallocation via Allocate and diagnostic logging if nIndex is negative. MSVC 7.1 /O2 tail-duplicates the final array store and epilogue across the assertion branch so both the normal and assertion-logged paths finish inline without an extra jump.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct CExoArrayListInt {
    int m_nNum;
    int m_nArraySize;
    int* m_pElement;

    void Allocate(int nSize);
    int& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CActionParamTable {
    unsigned int m_pad00[10];
    CExoArrayListInt m_aValues;

    void SetValueAt(int nIndex, int nValue);
};

void CActionParamTable::SetValueAt(int nIndex, int nValue) {
    if (nIndex >= m_aValues.m_nNum) {
        m_aValues.Allocate(nIndex + 1);
    }
    m_aValues[nIndex] = nValue;
}
