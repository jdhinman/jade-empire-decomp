// Function: je_crt_00511040
// Address:  0x00511040 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:53:42.898Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511040
/*
 * Notes:
 * CExoArrayList<Vector4>::Allocate (0x00511040, 170 bytes, __thiscall, 1 stack arg, ret 0x4) reallocates the heap storage of an Aurora dynamic array list holding 16-byte POD elements (such as Vector4 / Quaternion / CResRef), copying existing elements up to the new capacity and freeing the old buffer.
 * 
 * Object layout & parameters:
 * - CExoArrayList<T>: m_nNum (+0x00, active count), m_nArraySize (+0x04, capacity), m_pElement (+0x08, heap array of 16-byte entries).
 * - nSize (int, [esp+4]): requested capacity in elements.
 * - g_pExoBase->m_pDebug (+0x08): diagnostic assertion sink for "../commoninclude\\exobase.h" lines 0x742 (1858) and 0x747 (1863).
 * 
 * Algorithm & side effects:
 * 1. Asserts via g_pExoBase->m_pDebug->Assert if nSize <= 0 (exobase.h:1858).
 * 2. Saves pOld = m_pElement, sets m_nArraySize = nSize, and allocates nSize * 16 bytes via `new T[nSize]`.
 * 3. Asserts if allocation returns NULL (exobase.h:1863).
 * 4. Computes nCount = min(m_nArraySize, m_nNum); if positive, copies nCount 16-byte elements from pOld into m_pElement as 4-dword chunks.
 * 5. Frees pOld via `delete[]` when non-NULL.
 * 
 * Compiler codegen:
 * - MSVC 7.1 computes the byte count via `shl edi, 0x4`, aligns the copy loop with `lea ebx, [ebx+0]`, and reloads m_pElement on each iteration due to conservative struct-assignment aliasing.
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

template void CExoArrayList<Vector4>::Allocate(int nSize);
