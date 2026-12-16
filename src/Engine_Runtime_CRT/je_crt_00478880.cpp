// Function: je_crt_00478880
// Address:  0x00478880 (294 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:04:38.533Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478880
/*
 * Notes:
 * CExoArrayList<float>::Allocate(int nSize) (VA 0x00478880, 294 bytes, Engine_Runtime_CRT.cpp, template instantiation from ../commoninclude\exobase.h) reallocates the heap-backed float buffer of a BioWare Aurora dynamic array list to a requested element capacity while preserving existing elements. Calling convention: __thiscall (`this` in ECX -> ESI; `nSize` at [esp+0x20] -> EDI; callee pops 4 bytes via `ret 0x4`; 0x10-byte local frame plus ebx/esi/edi saved and ebp shrink-wrapped around the unrolled copy loop). Callers: je_crt_00479220 and je_crt_004794e0. Struct layout: CExoArrayList<float> (12 bytes): +0x00 int m_nNum (active element count), +0x04 int m_nArraySize (allocated capacity), +0x08 float* m_pElement (heap array); CExoBase +0x08 CExoDebug* m_pDebug. Callees: CExoDebug::Assert (0x006531f0, lines 0x742/1858 and 0x747/1863 in ../commoninclude\exobase.h), operator new[] (0x006b27aa, size nSize*4), and operator delete[] (0x006b2306). Algorithm & edge cases: asserts nSize > 0, saves pOld = m_pElement, sets m_nArraySize = nSize, allocates new float[nSize], asserts non-null allocation, copies nCopy = min(m_nArraySize, m_nNum) elements from pOld into m_pElement (without modifying m_nNum if shrinking), and deletes pOld when non-null. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: unlike CExoArrayList<int>/CExoArrayList<void*> where integer/pointer aliasing prevents loop unrolling, instantiating T = float lets MSVC 7.1 /G7 auto-unroll the plain scalar `for (int i = 0; i < nCopy; i++) m_pElement[i] = pOld[i];` loop 4x with `cmp ecx, 4; jl`, trip count `((nCopy - 4) >> 2) + 1`, integer mov copies, and a scalar tail loop, matching all 97/97 instructions (294 bytes) 100% byte-for-byte with clean idiomatic C++.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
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
        g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
    }

    T* pOld = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopy; i++) {
        m_pElement[i] = pOld[i];
    }

    if (pOld != 0) {
        delete[] pOld;
    }
}

template void CExoArrayList<float>::Allocate(int nSize);
