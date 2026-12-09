// Function: je_crt_004d6110
// Address:  0x004d6110 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:24:18.855Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d6110
/*
 * Notes:
 * CExoArrayList<SAreaPoint>::Allocate (0x004d6110, 203 bytes) is a template instantiation of BioWare's Aurora Engine dynamic array reallocation method (from commoninclude\exobase.h) for a 12-byte trivially destructible struct with a zero-initializing default constructor.
 * 
 * Parameters & Key Offsets:
 * - Takes int nSize (requested new element capacity).
 * - CExoArrayList layout: int m_nNum (+0x00), int m_nArraySize (+0x04), T* m_pElement (+0x08).
 * - Asserts via g_pExoBase->m_pDebug (+0x08)->WriteAssert (0x006531f0) at exobase.h line 0x742 when nSize <= 0 and line 0x747 if allocation returns null.
 * - Calls operator new (0x006b27aa) for nSize * 12 bytes and operator delete (0x006b2306) to free the prior buffer.
 * 
 * Algorithm & Side Effects:
 * 1. Validates nSize > 0 (asserting at line 0x742 otherwise).
 * 2. Saves pOld = m_pElement, updates m_nArraySize = nSize, and allocates `new T[nSize]`, zero-initializing all three 32-bit fields of each 12-byte element in a stride-12 loop.
 * 3. Asserts at line 0x747 if the new buffer pointer is null.
 * 4. Copies `min(m_nArraySize, m_nNum)` 12-byte elements from pOld into the new array via 3-dword struct assignment.
 * 5. Frees pOld via `delete[] pOld` if non-null.
 * 
 * Codegen Notes:
 * Using a 12-byte struct with a zero-initializing default constructor and trivial destructor causes MSVC 7.1 to inline the stride-12 zero-init loop after `operator new(nSize * 12)` without array-cookie overhead, matching all 78 instructions under `/G7`.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct SAreaPoint {
    int m_nX;
    int m_nY;
    int m_nZ;
    SAreaPoint() : m_nX(0), m_nY(0), m_nZ(0) {}
};

template <typename T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    T* m_pElement;    // +0x08

    void Allocate(int nSize);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->WriteAssert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    T* pOld = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];
    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->WriteAssert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopy; ++i) {
        m_pElement[i] = pOld[i];
    }

    if (pOld != 0) {
        delete[] pOld;
    }
}

template void CExoArrayList<SAreaPoint>::Allocate(int nSize);
