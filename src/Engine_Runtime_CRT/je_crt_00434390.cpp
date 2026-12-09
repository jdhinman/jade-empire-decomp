// Function: je_crt_00434390
// Address:  0x00434390 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:26:13.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00434390
/*
 * Notes:
 * CExoArrayList<SRecord64>::Allocate resizes the backing heap buffer of a 64-byte-element dynamic array (`CExoArrayList<T>` template from `../commoninclude\exobase.h`), preserving up to `min(m_nArraySize, m_nNum)` existing elements and freeing the prior buffer.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CExoArrayList<SRecord64>*` with layout: `int m_nNum` at `+0x00`, `int m_nArraySize` at `+0x04`, and `SRecord64* m_pElement` at `+0x08` (element stride 64 bytes / `0x40`).
 * - `nSize` (stack arg 1): requested new element capacity (signed 32-bit int).
 * - `g_pExoBase`: global engine base singleton holding `CExoDebug* m_pDebug` at offset `+0x08`, used for BioWare assertion reporting (`Assert(line, file, msg)`).
 * 
 * Algorithm and Side Effects:
 * 1. Validates `nSize > 0`; if `nSize <= 0`, triggers `g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0)`.
 * 2. Saves the existing buffer pointer `pOldElements = m_pElement`, sets `m_nArraySize = nSize`, and allocates `new SRecord64[nSize]` (`nSize << 6` bytes via `operator new`).
 * 3. If the allocation returns null, triggers `Assert(0x747, "../commoninclude\\exobase.h", 0)`.
 * 4. Computes `nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum` and copies elements `0 .. nCopyCount - 1` into `m_pElement`.
 * 5. If `pOldElements` is non-null, releases it via `delete[] pOldElements`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` lowers each 64-byte POD struct assignment inside the loop to `mov ecx, 0x10; rep movsd` while advancing a byte offset by `0x40` and counting down `edx`, lazily spilling `edi` only when `nCopyCount > 0`.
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

struct SRecord64 {
    uint32_t m_nWords[16];
};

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
        g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
    }

    T* pOldElements = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopyCount; i++) {
        m_pElement[i] = pOldElements[i];
    }

    if (pOldElements != 0) {
        delete[] pOldElements;
    }
}

template void CExoArrayList<SRecord64>::Allocate(int nSize);
