// Function: je_crt_0045abe0
// Address:  0x0045abe0 (293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:23:56.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045abe0
/*
 * Notes:
 * CSortedEntryList::RebuildSortedList (0x0045ABE0, 293 bytes, Engine_Runtime_CRT.cpp) clears the sorted pointer array, copies all entries from the source array via bounds-checked Add(), and sorts the resulting buffer with qsort using either the primary or secondary comparator.
 * 
 * Parameters & Key Offsets:
 * - this (CSortedEntryList*, ecx -> ebx): list container holding two embedded CExoArrayList<void*> arrays:
 *   - +0x04 m_aSorted (esi): +0x00 m_nLength, +0x04 m_nCapacity, +0x08 m_pElements (Allocate at 0x00459C50).
 *   - +0x10 m_aSource: +0x00 m_nLength, +0x04 m_nCapacity, +0x08 m_pElements.
 * - nSortMode (int32_t, [esp+4]): 0 selects CompareEntriesPrimary (0x0045A1D0), 1 selects CompareEntriesSecondary (0x00459B80); any other value leaves the list unsorted.
 * - g_pExoBase (0x0076C588, +0x08 CExoDebug* with Assert at 0x006531F0), free (0x006B2306), qsort (0x006B3AF0).
 * 
 * Algorithm & Side Effects:
 * 1. Frees m_aSorted.m_pElements if non-null, resetting its pointer, capacity, and length to zero.
 * 2. Iterates i from 0 to m_aSource.m_nLength - 1, bounds-checking m_aSource[i] (exobase.h line 0x72B) and appending each element to m_aSorted via Add() (asserting m_nLength <= m_nCapacity at line 0x77C and growing via Allocate(m_nCapacity ? m_nCapacity*2 : 16)).
 * 3. For nSortMode == 0 or 1, asserts m_aSorted.m_nLength > 0 via &m_aSorted[0] and calls qsort(&m_aSorted[0], m_aSource.m_nLength, 4, comparator).
 * 
 * Codegen Details:
 * - MSVC 7.1 shrink-wraps ebp inside the copy loop to hold the element address &m_aSource[i] across Add()'s potential reallocation call, and duplicates the epilogue after the nSortMode == 0 qsort call.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

extern "C" void free(void* pBlock);
extern "C" void qsort(void* pBase, uint32_t nNum, uint32_t nWidth, int32_t (__cdecl *pCompare)(const void*, const void*));

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, int32_t nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CSortEntryArray {
public:
    int32_t m_nLength;
    int32_t m_nCapacity;
    void** m_pElements;

    void Allocate(int32_t nNewCapacity);

    void Clear() {
        if (m_pElements) {
            free(m_pElements);
            m_pElements = 0;
            m_nCapacity = 0;
        }
        m_nLength = 0;
    }

    void*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(void* const& rItem) {
        if (m_nLength > m_nCapacity) {
            g_pExoBase->m_pDebug->Assert(0x77C, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nLength == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 16);
        }
        m_pElements[m_nLength++] = rItem;
    }
};

int32_t __cdecl CompareEntriesPrimary(const void* pA, const void* pB);
int32_t __cdecl CompareEntriesSecondary(const void* pA, const void* pB);

class CSortedEntryList {
public:
    unsigned char m_pad00[0x04];
    CSortEntryArray m_aSorted;
    CSortEntryArray m_aSource;

    void RebuildSortedList(int32_t nSortMode);
};

void CSortedEntryList::RebuildSortedList(int32_t nSortMode) {
    m_aSorted.Clear();

    for (int32_t i = 0; i < m_aSource.m_nLength; i++) {
        m_aSorted.Add(m_aSource[i]);
    }

    if (nSortMode == 0) {
        int32_t nCount = m_aSource.m_nLength;
        qsort(&m_aSorted[0], nCount, 4, CompareEntriesPrimary);
    } else if (nSortMode == 1) {
        int32_t nCount = m_aSource.m_nLength;
        qsort(&m_aSorted[0], nCount, 4, CompareEntriesSecondary);
    }
}
