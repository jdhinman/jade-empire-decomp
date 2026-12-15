// Function: je_crt_004e1ba0
// Address:  0x004e1ba0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:44:40.647Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1ba0
/*
 * Notes:
 * CExoIterableArray::GetFirst (VA 0x004E1BA0, 63 bytes) is a __thiscall container-iteration method in the Aurora engine runtime that resets the embedded iteration index to the start of an iterable array and returns a pointer to its first 8-byte entry (or NULL if empty). It pairs directly with the sibling GetNext() method at 0x004E1BE0 and is called by six engine routines across 0x00458420–0x00584C20.
 * 
 * Struct layout (this in ECX): +0x00 header/vtable pointer, +0x04 embedded CExoArrayList (m_nCount at +0x04, m_nAllocated at +0x08, m_pElements at +0x0C), and +0x10 m_nCurrentIndex.
 * 
 * Algorithm and side effects: Resets m_nCurrentIndex to 0. If m_aList.m_nCount > 0, advances m_nCurrentIndex to 1 and returns &m_aList[0]. The inlined CExoArrayList::operator[] validates (0 >= m_nCount) and invokes g_pExoBase->m_pExoDebug->Assert(1835, "exobase.h", NULL) on out-of-range access before returning m_pElements. If the array is empty (m_nCount <= 0), m_nCurrentIndex remains 0 and NULL is returned.
 * 
 * Compiler codegen: Because m_aList is a nested member struct rather than flat fields, MSVC .NET 2003 (/O2 /Oy) preserves the inlined operator[] bounds check against [esi+0x4] after the m_nCurrentIndex = 1 store instead of folding it away, matching all 20 instructions with zero stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct SListEntry {
    int m_nKey;
    void* m_pValue;
};

struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    SListEntry* m_pElements;

    SListEntry& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(
                1835,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElements[nIndex];
    }
};

class CExoIterableArray {
public:
    void* m_pHeader;
    CExoArrayList m_aList;
    int m_nCurrentIndex;

    SListEntry* GetFirst();
};

SListEntry* CExoIterableArray::GetFirst()
{
    m_nCurrentIndex = 0;
    if (m_nCurrentIndex < m_aList.m_nCount) {
        int nIndex = m_nCurrentIndex++;
        return &m_aList[nIndex];
    }
    return 0;
}
