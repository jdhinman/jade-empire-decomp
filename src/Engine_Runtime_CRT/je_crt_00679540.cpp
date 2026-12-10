// Function: je_crt_00679540
// Address:  0x00679540 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:52:59.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00679540
/*
 * Notes:
 * Role & Subsystem:
 * CExoArrayList<int>::SetSize is an instantiated dynamic-array resize method from the BioWare Aurora Engine container header (exobase.h, Engine_Runtime_CRT). It adjusts the logical element count and either releases the heap buffer when resized to zero or calls Allocate to ensure capacity for non-zero sizes.
 * 
 * Parameters & Key Struct Layout:
 * - this (CExoArrayList<int>*, ecx): 12-byte container with +0x00 m_nNum (logical count), +0x04 m_nAllocated (capacity), and +0x08 m_pElements (element buffer pointer).
 * - nSize (int): Requested new logical size of the array.
 * 
 * Algorithm & Side Effects:
 * 1. Asserts nSize >= 0 via g_pExoBase->m_pErrorHandler->AssertFailed(1887, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0).
 * 2. When nSize == 0, frees m_pElements via delete[] if non-null and zeroes m_pElements and m_nAllocated.
 * 3. Otherwise calls Allocate(nSize) to reserve backing storage.
 * 4. Stores m_nNum = nSize on exit.
 * 
 * Compiler Codegen Details:
 * Placing the single m_nNum = nSize assignment after the if (nSize == 0) / else block allows MSVC 7.1 (/O2) to tail-duplicate mov DWORD PTR [esi], edi into the non-null delete branch without constant-folding edi to immediate 0, producing an exact 33/33 instruction match with stack_delta == 0.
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

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);
    void SetSize(int nSize);
};

template <class T>
void CExoArrayList<T>::SetSize(int nSize) {
    if (nSize < 0) {
        g_pExoBase->m_pErrorHandler->AssertFailed(1887, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    if (nSize == 0) {
        if (m_pElements != 0) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAllocated = 0;
        }
    } else {
        Allocate(nSize);
    }
    m_nNum = nSize;
}

template void CExoArrayList<int>::SetSize(int);
