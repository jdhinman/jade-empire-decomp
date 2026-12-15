// Function: je_crt_004e1be0
// Address:  0x004e1be0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:11:51.920Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1be0
/*
 * Notes:
 * Role & Subsystem:
 * CExoPairListIterator::GetNext (VA 0x004e1be0, 67 bytes) is a __thiscall sequential iterator method in Engine_Runtime_CRT.cpp that advances an iteration index at offset +0x10 over an embedded CExoArrayList of 8-byte entries at +0x4, returning a pointer to the current entry or NULL once exhausted. Callers include 0x00458420, 0x004eccb0, 0x00554ea0, 0x005849f0, and 0x00584c20.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, no stack arguments, plain `ret`): pointer to CExoPairListIterator:
 *   - `+0x04`: `int m_aEntries.m_nNumElements` (element count)
 *   - `+0x08`: `int m_aEntries.m_nArraySize` (capacity)
 *   - `+0x0C`: `SExoPairEntry* m_aEntries.m_pElements` (8-byte entry array)
 *   - `+0x10`: `int m_nCurrentIndex` (current iteration index)
 * 
 * Algorithm & Side Effects:
 * - Checks `m_nCurrentIndex >= m_aEntries.m_nNumElements`; if true, immediately returns NULL without modifying `m_nCurrentIndex`.
 * - Otherwise post-increments `m_nCurrentIndex` and indexes `m_aEntries[oldIndex]` via `CExoArrayListPair::operator[]`, which checks `oldIndex < 0 || oldIndex >= m_nNumElements` and calls `g_pExoBase->m_pExoDebug->Assert(0x72b, "...exobase.h", 0)` (VA 0x006531f0) before returning `&m_pElements[oldIndex]` (`lea eax, [edx+esi*8]`).
 * 
 * Compiler Codegen:
 * Inlining `CExoArrayListPair::operator[]` into `GetNext` causes MSVC 7.1 `/O2` to interleave `lea eax, [esi+1]; mov [edi+0x10], eax` between `test esi, esi` and `jl`, while retaining the redundant `cmp esi, [edi+0x4]` guard.
 */

#include "je_common.h"

struct SExoPairEntry
{
    int m_nFirst;
    int m_nSecond;
};

class CExoDebug
{
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase
{
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoArrayListPair
{
    int m_nNumElements;
    int m_nArraySize;
    SExoPairEntry* m_pElements;

    inline SExoPairEntry& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNumElements)
        {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CExoPairListIterator
{
public:
    unsigned char m_pad00[0x4];
    CExoArrayListPair m_aEntries;
    int m_nCurrentIndex;

    SExoPairEntry* GetNext();
};

SExoPairEntry* CExoPairListIterator::GetNext()
{
    if (m_nCurrentIndex >= m_aEntries.m_nNumElements)
    {
        return 0;
    }

    return &m_aEntries[m_nCurrentIndex++];
}
