// Function: je_crt_004597a0
// Address:  0x004597a0 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:34:45.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004597a0
/*
 * Notes:
 * CExoArrayList<SRecord8>::Allocate resizes the backing array of an 8-byte-element dynamic list (`CExoArrayList<T>` template from `../commoninclude\exobase.h`), retaining up to `min(m_nArraySize, m_nNum)` existing records and freeing the previous heap buffer.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CExoArrayList<SRecord8>*` with layout: `int m_nNum` at `+0x00`, `int m_nArraySize` at `+0x04`, and `SRecord8* m_pElement` at `+0x08` (8-byte element stride / two 32-bit fields).
 * - `nSize` (stack arg 1): requested new capacity in elements (signed 32-bit integer).
 * - `g_pExoBase`: global engine base singleton storing `CExoDebug* m_pDebug` at offset `+0x08`.
 * 
 * Algorithm and Side Effects:
 * 1. Checks `nSize > 0`; if `nSize <= 0`, invokes `g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0)`.
 * 2. Preserves `pOldElements = m_pElement`, assigns `m_nArraySize = nSize`, and allocates `new SRecord8[nSize]` (`nSize * 8` bytes via `operator new`).
 * 3. If `m_pElement == 0`, invokes `Assert(0x747, "../commoninclude\\exobase.h", 0)`.
 * 4. Computes `nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum` and copies elements `0 .. nCopyCount - 1` into `m_pElement`.
 * 5. If `pOldElements != 0`, releases it via `delete[] pOldElements`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /G7` computes the allocation size using `lea ecx, [ebx*8+0x0]`, copies both 32-bit fields of each 8-byte struct per iteration through `ebx` with scaled `[edi+eax*8]` and `[edx+eax*8]` addressing, and increments `eax` by `add eax, 0x1`.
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

struct SRecord8 {
    uint32_t m_nFirst;
    uint32_t m_nSecond;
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

template void CExoArrayList<SRecord8>::Allocate(int nSize);
