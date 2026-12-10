// Function: je_crt_00466a70
// Address:  0x00466a70 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:04:36.613Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00466a70
/*
 * Notes:
 * CEffectEntryTable::ClearAndFreeEntries releases all heap-allocated SItemEntry pointers held by the table's embedded CExoArrayList<SItemEntry*> (offset +0x04: m_nCount at +0x04, m_nAlloc at +0x08, m_pElements at +0x0C), frees the backing pointer array, and resets the list counts to zero.
 * 
 * Algorithm: loops i from 0 while i < m_aEntries.m_nCount, calling operator delete on each m_aEntries[i] element through the bounds-checked CExoArrayList::operator[] (exobase.h line 1835 assertion). Afterward, if m_aEntries.m_pElements is non-null, it frees the array buffer via delete[], zeroes m_pElements and m_nAlloc, and unconditionally resets m_nCount to 0.
 * 
 * Under MSVC 7.1 /O2, zeroing ebx once at entry lets the compiler reuse ebx as the zero constant for loop comparisons, assertion message null push, pointer/capacity clears, and m_nCount reset, matching all 40 instructions including loop alignment with zero stack delta.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct SItemEntry {
    int m_nValue;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CEffectEntryTable {
public:
    int m_nPad0;
    CExoArrayList<SItemEntry*> m_aEntries;

    void ClearAndFreeEntries();
};

void CEffectEntryTable::ClearAndFreeEntries() {
    for (int i = 0; i < m_aEntries.m_nCount; ++i) {
        delete m_aEntries[i];
    }
    if (m_aEntries.m_pElements != 0) {
        delete[] m_aEntries.m_pElements;
        m_aEntries.m_pElements = 0;
        m_aEntries.m_nAlloc = 0;
    }
    m_aEntries.m_nCount = 0;
}
