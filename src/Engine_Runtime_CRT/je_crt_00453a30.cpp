// Function: je_crt_00453a30
// Address:  0x00453a30 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:40:07.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00453a30
/*
 * Notes:
 * CControlList::AddEntryArray appends pointers to each element of a contiguous array of 44-byte SControlEntry structures into an embedded CExoArrayList<SControlEntry*>.
 * 
 * Parameters: SControlEntry* pEntries (base pointer to contiguous 0x2C-byte entry array), int nCount (number of entries to append).
 * 
 * Key fields: CControlList::m_aEntries (+0x1C, CExoArrayList<SControlEntry*> with m_nCount at +0x1C, m_nAllocated at +0x20, and m_pElements at +0x24).
 * 
 * Algorithm: Early-returns if nCount <= 0. Loops nCount times, advancing the entry pointer by 0x2C bytes per iteration and calling inline m_aEntries.Add(&pEntries[i]). Inside Add, asserts m_nCount <= m_nAllocated at "../commoninclude\\exobase.h" line 1916 (0x77C), doubles capacity (or allocates 16 slots initially) via Allocate when full, stores the pointer at m_pElements[m_nCount], and increments m_nCount.
 * 
 * Compiler codegen details: MSVC 7.1 strength-reduces &pEntries[i] into an induction pointer incremented by 0x2C (edi), counts down ebx from nCount to 0, and shrink-wraps callee-saved pushes inside the nCount > 0 guard.
 */

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_nPad0[2];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

struct SControlEntry {
    int m_nData[11];
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);

    void Add(T elem) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pAssertHandler->Assert(1916, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nCount] = elem;
        m_nCount++;
    }
};

class CControlList {
public:
    int m_nPad0[7];
    CExoArrayList<SControlEntry*> m_aEntries;

    void AddEntryArray(SControlEntry* pEntries, int nCount);
};

void CControlList::AddEntryArray(SControlEntry* pEntries, int nCount) {
    for (int i = 0; i < nCount; ++i) {
        m_aEntries.Add(&pEntries[i]);
    }
}
