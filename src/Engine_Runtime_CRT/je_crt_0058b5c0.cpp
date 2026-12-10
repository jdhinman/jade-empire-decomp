// Function: je_crt_0058b5c0
// Address:  0x0058b5c0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:45:24.232Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b5c0
/*
 * Notes:
 * CTaggedRecordList::FindIndexByTagId searches a CExoArrayList of record pointers for the first element whose leading 16-bit tag identifier matches the requested key. Parameters: implicit this pointer in ecx (CTaggedRecordList*, with m_nNum at offset 0x0 and m_pElement at offset 0x8) and unsigned short nTagId. Initializing the fallback result to -1, the function scans i from 0 while i < m_nNum, dereferencing (*this)[i] via the bounds-checked operator[] from exobase.h line 0x72b and comparing the 16-bit m_nTagId at offset 0 of the pointed-to record against nTagId. On the first match it immediately returns the zero-based index i; if no record matches or the list is empty, it returns -1. The search is read-only and has O(n) complexity. MSVC 7.1 /O2 keeps -1 in ebp via or ebp, -1, caches the 16-bit search key in bx inside the non-empty guard, and emits separate matched and not-found epilogues.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct CTaggedRecord {
    unsigned short m_nTagId;
};

struct CTaggedRecordList {
    int m_nNum;
    int m_nArraySize;
    CTaggedRecord** m_pElement;

    __forceinline CTaggedRecord* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    int FindIndexByTagId(unsigned short nTagId);
};

int CTaggedRecordList::FindIndexByTagId(unsigned short nTagId) {
    int nResult = -1;
    for (int i = 0; i < m_nNum; ++i) {
        if ((*this)[i]->m_nTagId == nTagId) {
            nResult = i;
            break;
        }
    }
    return nResult;
}
