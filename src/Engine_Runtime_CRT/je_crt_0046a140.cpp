// Function: je_crt_0046a140
// Address:  0x0046a140 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:31:31.372Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046a140
/*
 * Notes:
 * CExoArrayList<SRecord8>::Insert inserts an 8-byte element at index `nIndex` in a `CExoArrayList<T>` instance (defined in `c:\backup\bioware\jadepc\commoninclude\exobase.h`), growing the array via `Add`, shifting trailing elements upward by one slot, and writing the new element into `m_pElement[nIndex]`.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CExoArrayList<SRecord8>*` with layout: `int m_nNum` at `+0x00`, `int m_nArraySize` at `+0x04`, and `SRecord8* m_pElement` at `+0x08` (element stride 8 bytes / two 32-bit fields).
 * - `tElement` (stack arg 1): `const SRecord8&`, element value to insert.
 * - `nIndex` (stack arg 2): signed 32-bit insertion index (`0 <= nIndex <= m_nNum`).
 * - `g_pExoBase`: global engine base pointer holding `CExoDebug* m_pDebug` at `+0x08`.
 * 
 * Algorithm and Side Effects:
 * 1. Bounds-checks `nIndex < 0 || nIndex >= m_nNum + 1`; if invalid, invokes `g_pExoBase->m_pDebug->Assert(0x838, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)`.
 * 2. Captures `int i = m_nNum` prior to calling `Add(tElement)` (which ensures capacity and increments `m_nNum`).
 * 3. Shifts elements `[nIndex .. i - 1]` up by one slot via `for (; i > nIndex; i--) m_pElement[i] = m_pElement[i - 1]`.
 * 4. Verifies `i == nIndex`; if unequal (for example, `nIndex > old m_nNum`), triggers `Assert(0x840, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)`.
 * 5. Copies both 32-bit words of `tElement` into `m_pElement[nIndex]`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /G7` lazily pushes `esi` right before capturing `m_nNum`, uses `sub esi, 0x1` in the backward shift loop, and pops `esi` before the `i != nIndex` `je` branch since `pop` preserves `ZF` from `cmp esi, edi`.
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

    void Add(const T& tElement);
    void Insert(const T& tElement, int nIndex);
};

template <class T>
void CExoArrayList<T>::Insert(const T& tElement, int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum + 1) {
        g_pExoBase->m_pDebug->Assert(0x838, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int i = m_nNum;
    Add(tElement);
    for (; i > nIndex; i--) {
        m_pElement[i] = m_pElement[i - 1];
    }

    if (i != nIndex) {
        g_pExoBase->m_pDebug->Assert(0x840, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    m_pElement[nIndex] = tElement;
}

template void CExoArrayList<SRecord8>::Insert(const SRecord8& tElement, int nIndex);
