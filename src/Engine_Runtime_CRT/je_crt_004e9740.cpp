// Function: je_crt_004e9740
// Address:  0x004e9740 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:56:38.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9740
/*
 * Notes:
 * CExoIndexedValueTable::GetValueAt (Engine_Runtime_CRT.cpp) reads a 16-bit integer from an embedded `CExoArrayList<uint16_t>` at `this+0x8` using its bounds-asserting `operator[]` and writes the retrieved value plus a `1` validity flag into caller-supplied output references.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 3 stack args, callee cleans 12 bytes via `ret 0xc`).
 * - `int nIndex`: zero-based element index into `m_aValues`.
 * - `uint16_t& nOutValue`: output reference receiving `m_aValues[nIndex]`.
 * - `int& bFound`: output reference unconditionally set to `1`.
 * - `this+0x8` (`CExoUInt16Array m_aValues`): `{ int m_nCount; int m_nAllocated; uint16_t* m_pElements; }` (`m_nCount` at `+0x8`, `m_pElements` at `+0x10`).
 * - Global `g_pExoBase`: `CExoBase*` with `CExoDebug* m_pDebug` at `+0x8`.
 * 
 * Algorithm and side effects:
 * 1. Checks `0 <= nIndex < m_aValues.m_nCount`; if out of range, invokes `g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` before continuing.
 * 2. Reads `m_aValues.m_pElements[nIndex]` into `nOutValue` and sets `bFound = 1`.
 * 
 * Codegen:
 * - MSVC 7.1 (`/O2`) preserves `this` in `esi` and `nIndex` in `edi` across the conditional `CExoDebug::Assert` call, loads `m_pElements` into `ecx`, reads `WORD PTR [ecx+edi*2]` into `dx`, and writes both outputs before `ret 0xc`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoUInt16Array {
public:
    int m_nCount;
    int m_nAllocated;
    uint16_t* m_pElements;

    uint16_t& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CExoIndexedValueTable {
public:
    unsigned char m_pad00[0x8];
    CExoUInt16Array m_aValues;

    void GetValueAt(int nIndex, uint16_t& nOutValue, int& bFound);
};

void CExoIndexedValueTable::GetValueAt(int nIndex, uint16_t& nOutValue, int& bFound) {
    nOutValue = m_aValues[nIndex];
    bFound = 1;
}
