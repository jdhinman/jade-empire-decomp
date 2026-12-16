// Function: je_crt_004e45e0
// Address:  0x004e45e0 (462 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:56:29.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e45e0
/*
 * Notes:
 * CExoArrayList<CIndexedVectorRecord>::Allocate (VA 0x004e45e0, 462 bytes, Engine_Runtime_CRT.cpp) is a template instantiation of BioWare Aurora Engine's dynamic array reallocation method from `commoninclude/exobase.h` (lines 0x742 / 1858 and 0x747 / 1863) specialized for a 16-byte record containing a 32-bit index/ID and three 32-bit floats.
 * 
 * Calling Convention & Stack Frame:
 * - __thiscall with `this` (CExoArrayList<CIndexedVectorRecord>*) in ECX (saved into ESI), 1 stack argument `int nSize` at [esp+0x24] (after frame + 4 saved regs), returning `void` via `ret 0x4`.
 * - Local frame is 0x10 bytes (`sub esp, 0x10`) plus 4 callee-saved registers (ebx, ebp, esi, edi); stack slots spill `pOldElement`, relative pointer deltas `(0x18 - pOldElement)` / `(-0x18 - pOldElement)`, and the 4x-unrolled iteration count across the unrolled copy loop.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CExoArrayList<T>: +0x00 `int m_nNum`, +0x04 `int m_nArraySize`, +0x08 `T* m_pElement`.
 * - CIndexedVectorRecord (16 bytes): +0x00 `int m_nIndex` (default -1), +0x04 `float m_fX` (0.0f), +0x08 `float m_fY` (0.0f), +0x0c `float m_fZ` (0.0f); non-trivial default constructor, trivial destructor, and explicit field-by-field `operator=`.
 * - g_pExoBase (+0x08 `CExoDebug* m_pDebug`): `CExoDebug::Assert(int, const char*, const char*)` (0x006531f0).
 * - Heap helpers: `operator new[]` (0x006b27aa, called with `nSize << 4` and no array cookie because destructor is trivial) and `operator delete[]` (0x006b2306).
 * 
 * Edge Cases & Invariants:
 * - Asserts `nSize > 0` (exobase.h:0x742) and `m_pElement != NULL` after allocation (exobase.h:0x747).
 * - Copies `min(m_nArraySize, m_nNum)` elements without modifying `m_nNum` when shrinking, matching Aurora CExoArrayList semantics; guards `delete[] pOldElement` against null.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) Codegen Notes:
 * - The key breakthrough is that the 16-byte element contains `float` fields copied via an explicit `operator=`: under `/G7` (Pentium 4 tuning), MSVC 7.1's automatic loop unroller triggers specifically on scalar float copy loops (unlike pure integer/struct-block copies), automatically emitting the `cmp edi, 4; jl` guard, `add edi, -4; shr edi, 2; add edi, 1` trip-count calculation, 4x-unrolled integer-register copy body with exact `add ecx, edx` addressing, and scalar remainder tail loop directly from a plain `for (int i = 0; i < nCopyCount; ++i)` loop, achieving a 100% byte-exact match (159/159 instructions, 462/462 bytes).
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CIndexedVectorRecord {
    int m_nIndex;
    float m_fX;
    float m_fY;
    float m_fZ;

    CIndexedVectorRecord() : m_nIndex(-1), m_fX(0.0f), m_fY(0.0f), m_fZ(0.0f) {}

    CIndexedVectorRecord& operator=(const CIndexedVectorRecord& cOther) {
        m_nIndex = cOther.m_nIndex;
        m_fX = cOther.m_fX;
        m_fY = cOther.m_fY;
        m_fZ = cOther.m_fZ;
        return *this;
    }
};

template <typename T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void Allocate(int nSize);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    T* pOldElement = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopyCount; ++i) {
        m_pElement[i] = pOldElement[i];
    }

    if (pOldElement != 0) {
        delete[] pOldElement;
    }
}

template void CExoArrayList<CIndexedVectorRecord>::Allocate(int nSize);
