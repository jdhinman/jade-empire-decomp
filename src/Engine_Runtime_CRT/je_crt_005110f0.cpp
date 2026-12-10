// Function: je_crt_005110f0
// Address:  0x005110f0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:47:20.413Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005110f0
/*
 * Notes:
 * CSubscriptionManager::RemoveByHandle locates and removes the first 16-byte SSubscriptionEntry matching nHandle from the embedded CExoArrayList at offset 0xc. Parameters: implicit this pointer in ecx (CSubscriptionManager*) and integer nHandle. The function iterates i from 0 while i < m_aSubscriptions.m_nNum, accessing each entry through the bounds-checked operator[] (logging exobase.h line 0x72b via g_pExoGlobals->m_pAssertHandler on out-of-range indices) and comparing its leading integer m_nHandle field at offset 0x0 against nHandle. Upon finding the first match, it calls m_aSubscriptions.RemoveAt(i) and immediately returns 1; if no matching handle exists or the list is empty, it returns 0 without modifying the list. MSVC 7.1 /O2 caches &m_aSubscriptions in esi, maintains a parallel 16-byte stride offset in ebx, and tests ebx < 0 alongside i < m_nNum for the bounds assertion.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct SSubscriptionEntry {
    int m_nHandle;
    unsigned int m_pad04[3];
};

struct CExoArrayListSubscription {
    int m_nNum;
    int m_nArraySize;
    SSubscriptionEntry* m_pElement;

    void RemoveAt(int nIndex);
    __forceinline SSubscriptionEntry& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CSubscriptionManager {
    unsigned int m_pad00[3];
    CExoArrayListSubscription m_aSubscriptions;

    int RemoveByHandle(int nHandle);
};

int CSubscriptionManager::RemoveByHandle(int nHandle) {
    for (int i = 0; i < m_aSubscriptions.m_nNum; ++i) {
        SSubscriptionEntry* pEntry = &m_aSubscriptions[i];
        if (pEntry->m_nHandle == nHandle) {
            m_aSubscriptions.RemoveAt(i);
            return 1;
        }
    }
    return 0;
}
