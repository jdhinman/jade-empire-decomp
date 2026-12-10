// Function: je_crt_00589d90
// Address:  0x00589d90 (371 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:39:54.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589d90
/*
 * Notes:
 * CStringListPanel::SortEntries sorts an Aurora CExoArrayList of CExoString pointers located at object offset +0x1a58 (m_nNum at +0x1a58, m_pElement at +0x1a60) in-place using an O(n^2) exchange sort. Caching nCount = m_aEntries.m_nNum, it iterates i from 0 to nCount - 1 and j from i + 1 to nCount - 1, comparing m_aEntries[i] against m_aEntries[j] via CExoString::CompareGreater. Whenever the predicate returns non-zero, it swaps m_aEntries[i] and m_aEntries[j] through a temporary pointer. Because every element read and write goes through the bounds-checked CExoArrayList::operator[], MSVC 7.1 inlines six assertion checks against line 0x72b of ../commoninclude\exobase.h across the comparison and three-step pointer swap while spilling nCount and i + 1 to the 8-byte stack frame.
 */

struct CAssertHandler {
    void ReportAssertionFailure(int nLine, const char* pFile, const char* pMessage);
};

struct CEngineGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CEngineGlobals* g_pEngineGlobals;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    int CompareGreater(const CExoString* pOther);
};

struct CStringListPanel {
    unsigned int m_pad00[1686];
    CExoArrayList<CExoString*> m_aEntries;

    void SortEntries();
};

void CStringListPanel::SortEntries() {
    int nCount = m_aEntries.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        for (int j = i + 1; j < nCount; ++j) {
            if (m_aEntries[i]->CompareGreater(m_aEntries[j]) != 0) {
                CExoString* pTemp = m_aEntries[i];
                m_aEntries[i] = m_aEntries[j];
                m_aEntries[j] = pTemp;
            }
        }
    }
}
