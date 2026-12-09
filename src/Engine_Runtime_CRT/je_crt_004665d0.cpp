// Function: je_crt_004665d0
// Address:  0x004665d0 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:26:27.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004665d0
/*
 * Notes:
 * CPropertyTable::SetValue inserts or updates an integer key/value pair in an embedded CExoArrayList<SKeyValueEntry*> located at this+0x30 (m_nNum at +0x30, m_nAllocated at +0x34, m_pElements at +0x38). It takes two 32-bit integer stack arguments (nKey and nValue, ret 0x8).
 * 
 * First, it performs a linear search from i = 0 to m_aEntries.m_nNum - 1 using CExoArrayList::operator[], which bounds-checks i against [0, m_nNum) and asserts through g_pExoBase->m_pDebug->Assert at ../commoninclude\exobase.h line 0x72b on failure. If an entry whose m_nKey (+0x0) equals nKey is found, it indexes m_aEntries[i] again (emitting a second line 0x72b bounds check), writes nValue into m_nValue (+0x4), and returns immediately.
 * 
 * If no matching key exists, it allocates an 8-byte SKeyValueEntry via operator new(8), writes m_nValue (+0x4) and m_nKey (+0x0), and appends the pointer via inlined CExoArrayList::Add(). Add() first verifies m_nNum <= m_nAllocated (asserting at ../commoninclude\exobase.h line 0x77c if exceeded), grows the array via Allocate(m_nAllocated ? m_nAllocated * 2 : 16) when full, stores the new pointer at m_pElements[m_nNum], and increments m_nNum. Under MSVC 7.1 (/O2), the exact ternary growth pattern, early-return epilogue, and operator[] bounds checks reproduce all 78 instructions identically.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(T item) {
        if (m_nNum > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nNum++] = item;
    }
};

struct SKeyValueEntry {
    int m_nKey;
    int m_nValue;
};

class CPropertyTable {
public:
    unsigned char m_pad00[0x30];
    CExoArrayList<SKeyValueEntry*> m_aEntries;

    void SetValue(int nKey, int nValue);
};

void CPropertyTable::SetValue(int nKey, int nValue) {
    for (int i = 0; i < m_aEntries.m_nNum; i++) {
        if (m_aEntries[i]->m_nKey == nKey) {
            m_aEntries[i]->m_nValue = nValue;
            return;
        }
    }
    SKeyValueEntry* pEntry = new SKeyValueEntry;
    pEntry->m_nValue = nValue;
    pEntry->m_nKey = nKey;
    m_aEntries.Add(pEntry);
}
