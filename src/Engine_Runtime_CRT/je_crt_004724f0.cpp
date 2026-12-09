// Function: je_crt_004724f0
// Address:  0x004724f0 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:49:31.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004724f0
/*
 * Notes:
 * CTrackedEventList::RemoveMatchingEvent searches an Aurora bounds-checked dynamic array of 12-byte STrackedEvent records for the first entry matching (nObjectId, nSubType, nEventType) and removes it via RemoveAt(i). On CTrackedEventList, m_nCount is at +0x00, m_nAllocated is at +0x04, and m_pElements is at +0x08; each STrackedEvent stores m_nObjectId (+0x00, 32-bit int), m_nSubType (+0x04, 16-bit short), m_nEventType (+0x06, 16-bit short), and m_nExtra (+0x08, 32-bit int).
 * 
 * If m_nCount <= 0, the method returns immediately without pushing ebp or edi. Otherwise, for each i in [0, m_nCount), it evaluates (*this)[i].m_nEventType == nEventType && (*this)[i].m_nObjectId == nObjectId && (*this)[i].m_nSubType == nSubType. Because each subscript goes through the inlined bounds-checked operator[] (asserting "../commoninclude\\exobase.h" line 0x72b when i < 0 || i >= m_nCount), MSVC 7.1 emits three inline assertion blocks while strength-reducing i * 12 into edi (+0xc per iteration) and checking test edi, edi for i < 0. On the first full match, it calls RemoveAt(i) and returns immediately.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct STrackedEvent {
    int m_nObjectId;
    short m_nSubType;
    short m_nEventType;
    int m_nExtra;
};

class CTrackedEventList {
public:
    int m_nCount;
    int m_nAllocated;
    STrackedEvent* m_pElements;

    STrackedEvent& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int nIndex);
    void RemoveMatchingEvent(int nObjectId, short nSubType, short nEventType);
};

void CTrackedEventList::RemoveMatchingEvent(int nObjectId, short nSubType, short nEventType) {
    for (int i = 0; i < m_nCount; ++i) {
        if ((*this)[i].m_nEventType == nEventType &&
            (*this)[i].m_nObjectId == nObjectId &&
            (*this)[i].m_nSubType == nSubType) {
            RemoveAt(i);
            return;
        }
    }
}
