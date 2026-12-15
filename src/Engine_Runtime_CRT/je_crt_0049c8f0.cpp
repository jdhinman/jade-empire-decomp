// Function: je_crt_0049c8f0
// Address:  0x0049c8f0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:57:25.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c8f0
/*
 * Notes:
 * Role & Subsystem:
 * CExoPairArray::GetElement (VA 0x0049c8f0, 65 bytes) is a __thiscall bounds-checked accessor in Engine_Runtime_CRT.cpp returning a pointer to an 8-byte entry inside an embedded CExoArrayList member, or NULL when out of range. Callers include gameplay and UI functions (0x0049d870, 0x0049d950, 0x00583c30, 0x00584000, 0x00585410, 0x00585690).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): pointer to CExoPairArray with embedded `CExoArrayListPair m_aEntries` at offset +0x4:
 *   - `+0x4`: `int m_nNumElements` (active count)
 *   - `+0x8`: `int m_nArraySize` (capacity)
 *   - `+0xC`: `SExoPairEntry* m_pElements` (8-byte element array)
 * - `nIndex` ([esp+0x4], `ret 0x4`): zero-based signed element index.
 * 
 * Algorithm & Side Effects:
 * - Tests `nIndex < m_aEntries.m_nNumElements && nIndex >= 0`; returns NULL (`xor eax, eax`) if out of range.
 * - Indexes `m_aEntries[nIndex]` via `CExoArrayListPair::operator[]`, which checks `nIndex >= m_nNumElements` and invokes `g_pExoBase->m_pExoDebug->Assert(0x731, "...exobase.h", 0)` before returning `&m_pElements[nIndex]` (`lea eax, [ecx+esi*8]`).
 * 
 * Compiler Codegen:
 * Inlining `CExoArrayListPair::operator[]` causes MSVC 7.1 `/O2` to retain the redundant `cmp esi, [edi+0x4]; jl` guard and preserve `esi`/`edi` across the conditional assert call.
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
        if (nIndex >= m_nNumElements)
        {
            g_pExoBase->m_pExoDebug->Assert(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CExoPairArray
{
public:
    unsigned char m_pad00[0x4];
    CExoArrayListPair m_aEntries;

    SExoPairEntry* GetElement(int nIndex);
};

SExoPairEntry* CExoPairArray::GetElement(int nIndex)
{
    if (nIndex < m_aEntries.m_nNumElements && nIndex >= 0)
    {
        return &m_aEntries[nIndex];
    }
    return 0;
}
