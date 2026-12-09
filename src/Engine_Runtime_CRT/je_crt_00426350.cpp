// Function: je_crt_00426350
// Address:  0x00426350 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:23:13.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00426350
/*
 * Notes:
 * CExoArrayList<SExoTripletEntry>::Allocate (0x00426350, 164 bytes, __thiscall, 1 stack arg, ret 0x4) is a COMDAT template instantiation of Aurora's dynamic array allocator for 12-byte POD elements, compiled from a translation unit that expanded __FILE__ to the absolute path "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h".
 * 
 * Object layout & parameters:
 * - CExoArrayList<T>: m_nNum (+0x00, active count), m_nArraySize (+0x04, capacity), m_pElement (+0x08, heap array of 12-byte entries).
 * - nSize: requested new element capacity.
 * - g_pExoBase->m_pDebug (+0x08): assertion handler called on lines 0x742 (1858) and 0x747 (1863).
 * 
 * Algorithm & side effects:
 * 1. Asserts via g_pExoBase->m_pDebug->Assert if nSize <= 0.
 * 2. Saves the old buffer pointer, updates m_nArraySize = nSize, and allocates nSize * 12 bytes with `new T[nSize]`.
 * 3. Asserts if allocation returns NULL.
 * 4. Copies min(m_nArraySize, m_nNum) 12-byte elements from the previous buffer to the new buffer in 3-dword iterations when the count is positive.
 * 5. Frees the old buffer with `delete[]` if non-NULL.
 * 
 * Edge cases & compiler codegen:
 * - Distinct from the relative-path instantiation at 0x00404f00 only by its literal file-path string pointer, which prevented linker /OPT:ICF folding.
 * - MSVC 7.1 computes `nSize * 12` via `lea ecx, [edi+edi*2]; add ecx, ecx; add ecx, ecx` and reloads m_pElement each loop iteration due to conservative struct-assignment aliasing.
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

struct SExoTripletEntry {
    uint32_t m_nField0;
    uint32_t m_nField1;
    uint32_t m_nField2;
};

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
        g_pExoBase->m_pDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    T* pOld = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCount; ++i) {
        m_pElement[i] = pOld[i];
    }

    if (pOld != 0) {
        delete[] pOld;
    }
}

template void CExoArrayList<SExoTripletEntry>::Allocate(int nSize);
