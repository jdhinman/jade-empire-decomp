// Function: je_crt_004fa660
// Address:  0x004fa660 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:32:54.686Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa660
/*
 * Notes:
 * CExoArrayList<SPairEntry>::CExoArrayList (0x004fa660, 174 B) is the __thiscall copy constructor of BioWare's Aurora dynamic array template specialized for an 8-byte pair element (SPairEntry), called by container copy helpers at 0x004fa7c0 and 0x004fa7e0.
 * 
 * Parameters and layout:
 * - this (ecx): destination CExoArrayList<SPairEntry>* containing m_nNum (int32 at +0x00), m_nArraySize (int32 at +0x04), and m_pElement (SPairEntry* at +0x08). Returns this in eax (ret 0x4).
 * - rhs (arg0): const CExoArrayList<SPairEntry>& source array.
 * - Callees: CExoDebug::WriteAssert (0x006531f0) and CExoArrayList<SPairEntry>::Allocate (0x004f9f00).
 * 
 * Algorithm and edge cases:
 * - Initializes m_nNum = 0, m_nArraySize = 0, and m_pElement = NULL.
 * - Loops i = 0 .. rhs.m_nNum - 1, indexing rhs[i] via const operator[] (asserting at exobase.h line 0x731 / 1841 on out-of-range) and appending via Add(const SPairEntry&) (asserting m_nNum <= m_nArraySize at exobase.h line 0x77c / 1916, growing capacity via Allocate(m_nArraySize ? 2 * m_nArraySize : 16) when full, copying both 32-bit fields, and incrementing m_nNum). Empty source arrays exit without allocating.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) reuses zeroed edi for initializing all three header fields and as loop counter i, inlines both const operator[] and Add, and emits the exact 62-instruction loop with zero stack frame.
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

struct SPairEntry {
    uint32_t m_nFirst;
    uint32_t m_nSecond;
};

template <typename T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    T* m_pElement;    // +0x08

    void Allocate(int nSize);

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void Add(const T& element) {
        if (m_nNum > m_nArraySize) {
            g_pExoBase->m_pDebug->WriteAssert(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
        }
        m_pElement[m_nNum] = element;
        ++m_nNum;
    }

    CExoArrayList(const CExoArrayList<T>& rhs);
};

template <typename T>
CExoArrayList<T>::CExoArrayList(const CExoArrayList<T>& rhs) {
    m_nNum = 0;
    m_nArraySize = 0;
    m_pElement = 0;
    for (int i = 0; i < rhs.m_nNum; ++i) {
        Add(rhs[i]);
    }
}

template CExoArrayList<SPairEntry>::CExoArrayList(const CExoArrayList<SPairEntry>& rhs);
