// Function: je_crt_0056a3b0
// Address:  0x0056a3b0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:50:28.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056a3b0
/*
 * Notes:
 * Role & Subsystem:
 * CExoArrayList<SGuiItemEntry>::Add is an instantiated dynamic-array append method from the BioWare Aurora Engine core container header (exobase.h, Engine_Runtime_CRT). It appends an 8-byte item record (two 32-bit fields) to the array, growing capacity geometrically when full.
 * 
 * Parameters & Key Struct Layout:
 * - this (CExoArrayList<SGuiItemEntry>*, ecx): 12-byte container with +0x00 m_nNum (current element count), +0x04 m_nAllocated (allocated capacity), and +0x08 m_pElements (heap array pointer).
 * - elem (const SGuiItemEntry&): Reference to the 8-byte entry copied into the newly appended slot.
 * 
 * Algorithm & Side Effects:
 * 1. Validates the container invariant m_nNum <= m_nAllocated; if violated, invokes g_pExoBase->m_pErrorHandler->AssertFailed(1916, "../commoninclude\\exobase.h", 0).
 * 2. If the array is full (m_nNum == m_nAllocated), calls Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 16), starting at 16 elements for an empty array and doubling capacity thereafter.
 * 3. Advances m_nNum by 1 and assigns the 8-byte element into m_pElements[oldNum].
 * 
 * Compiler Codegen Details:
 * Defining an inline assignment operator on the 8-byte SGuiItemEntry struct causes MSVC 7.1 (/O2 /G7) to compute the destination address lea ecx, [edx+eax*8] and increment m_nNum with add eax, 1 before copying both 32-bit fields via edx/eax without pushing edi, matching all 34 instructions with stack_delta == 0.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct SGuiItemEntry {
    int m_nFirst;
    int m_nSecond;
    void operator=(const SGuiItemEntry& rhs) { int b = rhs.m_nSecond; int a = rhs.m_nFirst; m_nFirst = a; m_nSecond = b; }
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);
    void Add(const T& elem);
};

template <class T>
void CExoArrayList<T>::Add(const T& elem) {
    if (m_nNum > m_nAllocated) {
        g_pExoBase->m_pErrorHandler->AssertFailed(1916, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nAllocated) {
        Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 16);
    }
    m_pElements[m_nNum++] = elem;
}

template void CExoArrayList<SGuiItemEntry>::Add(const SGuiItemEntry&);
