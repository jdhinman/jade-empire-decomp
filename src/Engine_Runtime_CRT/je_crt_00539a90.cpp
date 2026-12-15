// Function: je_crt_00539a90
// Address:  0x00539a90 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:54:01.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00539a90
/*
 * Notes:
 * CExoArrayList<CResourceEntry>::Allocate(int nSize) is an instantiation of the BioWare Aurora Engine dynamic array reallocation template defined in ../commoninclude\exobase.h (lines 1858 and 1863) for a 36-byte (0x24) element type containing three 32-bit integer fields at offsets 0x00..0x08 followed by two 12-byte CExoString members at offsets 0x0C and 0x18.
 * 
 * Layout of CExoArrayList<T>:
 * - +0x00: int m_nNum (current element count)
 * - +0x04: int m_nArraySize (allocated element capacity)
 * - +0x08: T* m_pElement (heap-allocated array buffer)
 * 
 * Algorithm and side effects:
 * 1. Validates nSize > 0; if nSize <= 0, invokes g_pExoBase->m_pExoDebug->Assert(1858, "../commoninclude\\exobase.h", NULL).
 * 2. Saves the previous m_pElement pointer, updates m_nArraySize = nSize, and allocates a new element array via operator new[] (size nSize * 36 + 4 for the array cookie), constructing elements with __ehvec_ctor under an MSVC SEH frame.
 * 3. Validates m_pElement != NULL; if allocation failed, invokes CExoDebug::Assert at line 1863.
 * 4. Computes nCount = min(m_nArraySize, m_nNum). If nCount > 0, copies elements 0..nCount-1 from the old buffer to the new buffer using the compiler-generated memberwise assignment operator (three 32-bit moves and two CExoString::operator= calls).
 * 5. If the old buffer pointer was non-null, destroys its elements via __ehvec_dtor using the stored array cookie at [pOldElement - 4] and frees the allocation via operator delete[].
 * 
 * Edge cases and codegen notes:
 * - Shrinking the array truncates copied elements to m_nArraySize while leaving m_nNum unchanged; callers are responsible for keeping m_nNum in sync.
 * - MSVC 7.1 (/O2 /EHsc) uses an SEH frame solely for exception-safe new T[nSize] construction and strength-reduces the copy loop by biasing the source pointer by +8 and computing the destination offset via a negative base delta.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sString);
};

struct CResourceEntry {
    int m_nField0;
    int m_nField4;
    int m_nField8;
    CExoString m_sName;
    CExoString m_sPath;

    CResourceEntry();
    ~CResourceEntry();
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void Allocate(int nSize);
};

template <class T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pExoDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
    }

    T* pOldElement = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new T[nSize];

    if (m_pElement == 0) {
        g_pExoBase->m_pExoDebug->Assert(0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCount; i++) {
        m_pElement[i] = pOldElement[i];
    }

    if (pOldElement != 0) {
        delete[] pOldElement;
    }
}

template void CExoArrayList<CResourceEntry>::Allocate(int nSize);
