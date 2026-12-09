// Function: je_crt_00401620
// Address:  0x00401620 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:08:16.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00401620
/*
 * Notes:
 * CExoArrayList<CObjectID>::Allocate (0x00401620, 184 B) is the __thiscall capacity-reallocation method of BioWare's Aurora dynamic array template specialized for 4-byte CObjectID elements (called from 0x004016e0, 0x00411c00, 0x00411d70, 0x004bf5d0, and 0x004fc340).
 * 
 * Parameters and layout:
 * - this (ecx): CExoArrayList<CObjectID>* containing m_nNum (+0x00), m_nArraySize (+0x04), and m_pElement (+0x08).
 * - nNewSize (arg0): requested element capacity (ret 0x4).
 * - Global g_nInvalidObjectId (0x006e832c = 0xffffffff) used by CObjectID's default constructor.
 * - Callees: CExoDebug::WriteAssert (0x006531f0, exobase.h lines 0x742 / 1858 and 0x747 / 1863), operator new[] (0x006b27aa), and operator delete[] (0x006b2306).
 * 
 * Algorithm and edge cases:
 * - Asserts nNewSize > 0 (exobase.h:1858), saves pOldElement = m_pElement, sets m_nArraySize = nNewSize, and allocates m_pElement = new CObjectID[nNewSize], default-initializing each slot to g_nInvalidObjectId.
 * - Asserts m_pElement != NULL (exobase.h:1863), computes nCopyCount = min(m_nArraySize, m_nNum), copies elements [0..nCopyCount-1] from pOldElement, and deletes pOldElement if non-null.
 * 
 * Compiler codegen:
 * - Because CObjectID has a non-trivial default constructor and trivial destructor, MSVC 7.1 (/G7) emits operator new[](nNewSize * 4) without an array cookie followed by an inlined initialization loop and exact 66-instruction copy/delete path with zero stack frame.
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
extern uint32_t g_nInvalidObjectId;

struct CObjectID {
    uint32_t m_id;

    CObjectID() : m_id(g_nInvalidObjectId) {}
};

template <typename T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    T* m_pElement;    // +0x08

    void Allocate(int nNewSize);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nNewSize) {
    if (nNewSize <= 0) {
        g_pExoBase->m_pDebug->WriteAssert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    T* pOldElement = m_pElement;
    m_nArraySize = nNewSize;
    m_pElement = new T[nNewSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->WriteAssert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopyCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopyCount; ++i) {
        m_pElement[i] = pOldElement[i];
    }

    if (pOldElement != 0) {
        delete[] pOldElement;
    }
}

template void CExoArrayList<CObjectID>::Allocate(int nNewSize);
