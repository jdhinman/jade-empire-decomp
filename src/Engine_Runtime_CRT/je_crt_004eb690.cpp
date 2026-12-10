// Function: je_crt_004eb690
// Address:  0x004eb690 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:06:35.324Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eb690
/*
 * Notes:
 * CRecordTable::FindRecordById searches an embedded CExoArrayList<SRecordEntry*> member linearly for an entry whose leading 32-bit identifier matches nRecordId, returning its index or -1.
 * 
 * Parameters: int nRecordId (32-bit identifier to match against SRecordEntry::m_nId at +0x00). Returns the 0-based slot index on match, or -1 if absent.
 * 
 * Key fields: CRecordTable::m_aRecords (+0x464, CExoArrayList<SRecordEntry*> with m_nCount at +0x464, m_nAllocated at +0x468, and m_pElements at +0x46C).
 * 
 * Algorithm: Initializes nResult = -1 and caches nCount = m_aRecords.m_nCount. Loops i from 0 while i < nCount, indexing m_aRecords[i] through the bounds-checked operator[] (asserting at exobase.h line 1835 / 0x72B on out-of-range access), dereferencing the entry pointer, and comparing m_nId == nRecordId. On match, assigns nResult = i and breaks; returns nResult.
 * 
 * Compiler codegen details: Initializing nResult = -1 before the loop causes MSVC 7.1 to emit or eax, 0xffffffff before the entry jle check and shrink-wrap push/pop ebp inside the non-empty loop path.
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

struct SRecordEntry {
    int m_nId;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssertHandler->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CRecordTable {
public:
    int m_nPad0[281];
    CExoArrayList<SRecordEntry*> m_aRecords;

    int FindRecordById(int nRecordId);
};

int CRecordTable::FindRecordById(int nRecordId) {
    int nResult = -1;
    int nCount = m_aRecords.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        if (m_aRecords[i]->m_nId == nRecordId) {
            nResult = i;
            break;
        }
    }
    return nResult;
}
