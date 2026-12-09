// Function: je_crt_00459c50
// Address:  0x00459c50 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:30:51.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459c50
/*
 * Notes:
 * CExoArrayList<uint32_t>::Allocate reallocates the heap storage of a 4-byte-element dynamic array (`CExoArrayList<T>` template from `c:\backup\bioware\jadepc\commoninclude\exobase.h`), copying up to `min(m_nArraySize, m_nNum)` existing entries and releasing the prior allocation.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CExoArrayList<uint32_t>*` with layout: `int m_nNum` at `+0x00`, `int m_nArraySize` at `+0x04`, and `uint32_t* m_pElement` at `+0x08` (4-byte scalar/pointer elements).
 * - `nSize` (stack arg 1): requested capacity in elements (signed 32-bit int).
 * - `g_pExoBase`: global engine base pointer storing `CExoDebug* m_pDebug` at `+0x08` for BioWare assertions.
 * 
 * Algorithm and Side Effects:
 * 1. If `nSize <= 0`, invokes `g_pExoBase->m_pDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)`.
 * 2. Saves `pOldElements = m_pElement`, updates `m_nArraySize = nSize`, and allocates `new uint32_t[nSize]` (`nSize * 4` bytes via `operator new`).
 * 3. If `m_pElement == 0`, invokes `Assert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)`.
 * 4. Computes `nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum` and copies elements `0 .. nCopyCount - 1` into `m_pElement`.
 * 5. Frees `pOldElements` via `delete[] pOldElements` when non-null.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /G7` computes the allocation byte count with `lea ecx, [edi*4+0x0]`, reloads `m_pElement` inside the scalar copy loop (`mov edx, [esi+0x8]; mov [edx+eax*4], edi`) due to pointer aliasing across stores, and advances the loop index via `add eax, 0x1`.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void Allocate(int nSize);
};

template <class T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    T* pOldElements = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopyCount; i++) {
        m_pElement[i] = pOldElements[i];
    }

    if (pOldElements != 0) {
        delete[] pOldElements;
    }
}

template void CExoArrayList<uint32_t>::Allocate(int nSize);
