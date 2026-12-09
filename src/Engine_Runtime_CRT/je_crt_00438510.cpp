// Function: je_crt_00438510
// Address:  0x00438510 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:27:10.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438510
/*
 * Notes:
 * CExoArrayList<SRecord24>::DelIndex removes the 24-byte element at `nIndex` from a `CExoArrayList<T>` instance (defined in `c:\backup\bioware\jadepc\commoninclude\exobase.h`), shifting all subsequent entries down by one slot and decrementing the active element count.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CExoArrayList<SRecord24>*` with layout: `int m_nNum` at `+0x00`, `int m_nArraySize` at `+0x04`, and `SRecord24* m_pElement` at `+0x08` (element stride `0x18` = 24 bytes / 6 dwords).
 * - `nIndex` (stack arg 1): signed 32-bit index of the element to delete.
 * - `g_pExoBase`: global engine base singleton holding `CExoDebug* m_pDebug` at `+0x08` for assertion reporting.
 * 
 * Algorithm and Side Effects:
 * 1. Bounds-checks `nIndex < 0 || nIndex >= m_nNum`; if out of range, invokes `g_pExoBase->m_pDebug->Assert(0x7EE, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)`.
 * 2. Decrements `m_nNum` by 1 (`add DWORD PTR [esi], 0xffffffff`).
 * 3. Iterates `for (; nIndex < m_nNum; nIndex++)`, shifting `m_pElement[nIndex] = m_pElement[nIndex + 1]` by copying all six 32-bit fields inline.
 * 4. Post-checks `m_nNum < 0`; if negative, invokes `Assert(0x7F5, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)`.
 * 
 * Compiler Notes:
 * Mutating `nIndex` directly as the loop induction variable keeps `edi` live across the entire shift loop without spilling or allocating a secondary counter, allowing MSVC 7.1 `/O2 /G7` to compute `nIndex * 24` via `lea ecx, [edi+edi*2]` plus three `add ecx, ecx` shifts and unroll the 24-byte struct copy using `ebx` and `edx`.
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

struct SRecord24 {
    uint32_t m_nWords[6];
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void DelIndex(int nIndex);
};

template <class T>
void CExoArrayList<T>::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pDebug->Assert(0x7EE, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    m_nNum--;
    for (; nIndex < m_nNum; nIndex++) {
        m_pElement[nIndex] = m_pElement[nIndex + 1];
    }

    if (m_nNum < 0) {
        g_pExoBase->m_pDebug->Assert(0x7F5, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
}

template void CExoArrayList<SRecord24>::DelIndex(int nIndex);
