// Function: je_crt_00404f00
// Address:  0x00404f00 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:22:29.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00404f00
/*
 * Notes:
 * CExoArrayList<Vector3>::Allocate (0x00404f00, 164 bytes, __thiscall, 1 stack arg, ret 0x4) reallocates the backing array of a 12-byte-element Aurora dynamic array list to a requested capacity while preserving existing elements.
 * 
 * Object layout & parameters:
 * - CExoArrayList<T>: m_nNum (+0x00, active element count), m_nArraySize (+0x04, allocated capacity), m_pElement (+0x08, heap buffer of 12-byte elements).
 * - nSize: requested new capacity in elements.
 * - g_pExoBase->m_pDebug (+0x08): diagnostic assertion sink receiving line numbers 0x742 (1858) and 0x747 (1863) in "../commoninclude\\exobase.h".
 * 
 * Algorithm & side effects:
 * 1. Asserts via g_pExoBase->m_pDebug->Assert if nSize <= 0 (exobase.h:1858).
 * 2. Saves the previous buffer pointer pOld = m_pElement, sets m_nArraySize = nSize, and allocates nSize * 12 bytes using `new T[nSize]`.
 * 3. Asserts if allocation returns NULL (exobase.h:1863).
 * 4. Computes nCount = min(m_nArraySize, m_nNum); if nCount > 0, copies nCount 12-byte elements from pOld into m_pElement in 3-dword chunks.
 * 5. Frees pOld via `delete[]` when non-NULL.
 * 
 * Edge cases & compiler codegen:
 * - Shrinking below m_nNum copies only m_nArraySize elements without clamping m_nNum itself (matching Aurora CExoArrayList behavior).
 * - MSVC 7.1 computes `nSize * 12` via `lea ecx, [edi+edi*2]; add ecx, ecx; add ecx, ecx`, reloads `m_pElement` inside the copy loop due to conservative aliasing on struct assignment, and aligns the loop head with `mov edi, edi`.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    void Allocate(int nSize);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
    }

    T* pOld = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCount; ++i) {
        m_pElement[i] = pOld[i];
    }

    if (pOld != 0) {
        delete[] pOld;
    }
}

template void CExoArrayList<Vector3>::Allocate(int nSize);
