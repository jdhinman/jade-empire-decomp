// Function: je_crt_004f9f00
// Address:  0x004f9f00 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:44:21.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9f00
/*
 * Notes:
 * Subsystem: BioWare Aurora Engine Core Containers (`CExoArrayList<CArrayPair>`, `exobase.h`).
 * 
 * Role: `CExoArrayList<CArrayPair>::Allocate(int nSize)` (`__thiscall`, 1 stack parameter) reallocates the dynamic backing array of 8-byte POD pairs to hold `nSize` elements, copying up to `min(m_nAllocated, m_nNum)` existing entries before freeing the old buffer.
 * 
 * Parameters & Key Struct Offsets (`CExoArrayList<CArrayPair>`):
 * - `this` (`ecx`, preserved in `esi`): Target dynamic array instance.
 *   - `+0x0`: `int m_nNum` — active element count (preserved across reallocation).
 *   - `+0x4`: `int m_nAllocated` — allocated element capacity, updated to `nSize`.
 *   - `+0x8`: `CArrayPair* m_pElements` — heap-allocated backing array of 8-byte entries.
 * - `nSize` (`[esp+0x8]` after `push ebx`, cached in `ebx`): New capacity in elements.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `nSize > 0`; if `nSize <= 0`, logs an assertion via `g_pExoBase->m_pDebug->AssertFailure(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (`0x6531f0`).
 * 2. Saves the previous `m_pElements` pointer in `edi`, updates `m_nAllocated = nSize`, and allocates `new CArrayPair[nSize]` (`lea ecx, [ebx*8+0x0]`, calling `operator new` at `0x6b27aa`).
 * 3. If allocation returns null, logs an assertion at `exobase.h` line `0x747`.
 * 4. Computes `nCopy = (m_nAllocated < m_nNum) ? m_nAllocated : m_nNum` and copies `nCopy` 8-byte structs (two dword moves per element) from `pOldElements` into `m_pElements`.
 * 5. Frees `pOldElements` via `delete[]` (`0x6b2306`) when non-null.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits `lea ecx, [ebx*8+0x0]` for `sizeof(CArrayPair) == 8`, aligns the copy loop head (`0x4f9f70`) with `lea ecx, [ecx+0x0]`, and loads `m_nAllocated` before `m_nNum` via the ternary expression.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CArrayPair {
    int m_nFirst;
    int m_nSecond;
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->AssertFailure(
            0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    T* pOldElements = m_pElements;
    m_nAllocated = nSize;
    m_pElements = new T[nSize];
    if (!m_pElements) {
        g_pExoBase->m_pDebug->AssertFailure(
            0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nAllocated < m_nNum) ? m_nAllocated : m_nNum;
    for (int i = 0; i < nCopy; ++i) {
        m_pElements[i] = pOldElements[i];
    }

    if (pOldElements) {
        delete[] pOldElements;
    }
}

template void CExoArrayList<CArrayPair>::Allocate(int nSize);
