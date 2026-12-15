// Function: je_render_005ee8c0
// Address:  0x005ee8c0 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:57:43.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ee8c0
/*
 * Notes:
 * Subsystem & Role: Aurora container reallocation routine CExoNestedArrayList::Allocate(int32_t nSize) (instantiation of CExoArrayList<CExoArrayList<uint32_t>>::Allocate) used in the D3D9 renderer to resize a 2D array of uint32_t lists.
 * 
 * Parameters & Layout: __thiscall taking int32_t nSize (ret 0x4). Both outer and inner CExoArrayList types are 12 bytes: T* m_pElement (+0x00), int32_t m_nNum (+0x04), and int32_t m_nArraySize (+0x08).
 * 
 * Algorithm & Side Effects:
 * Saves m_pElement as pOld and computes nCopy = min(nSize, m_nNum). If nSize != 0, allocates `new CExoUIntArrayList[nSize]`; on allocation failure restores m_pElement = pOld and returns early without mutating m_nArraySize or freeing pOld. If nSize == 0, sets m_nArraySize = 0 and m_pElement = NULL. Copies nCopy elements via CExoUIntArrayList::operator= (which caches nCount = other.m_nNum, zeroes m_nNum, calls inner Allocate(nCount), sets m_nNum = nCount, and copies nCount uint32_t entries). Finally calls `delete[] pOld` if pOld != NULL.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) emits a 4-byte array cookie (`nSize * 12 + 4`) with `__ehvec_ctor_vb` (EH state 0) for `new[]` and `__ehvec_dtor` + `operator delete(pOld - 4)` for `delete[]`. Caching `nCount = other.m_nNum` before `m_nNum = 0` matches the exact inner-loop load/store order and register allocation.
 */

#include "je_common.h"

class CExoUIntArrayList {
public:
    uint32_t* m_pElement;
    int32_t m_nNum;
    int32_t m_nArraySize;

    CExoUIntArrayList();
    ~CExoUIntArrayList();

    void Allocate(int32_t nSize);

    CExoUIntArrayList& operator=(const CExoUIntArrayList& other) {
        int32_t nCount = other.m_nNum;
        m_nNum = 0;
        Allocate(nCount);
        m_nNum = nCount;
        for (int32_t i = 0; i < nCount; ++i) {
            m_pElement[i] = other.m_pElement[i];
        }
        return *this;
    }
};

class CExoNestedArrayList {
public:
    CExoUIntArrayList* m_pElement;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);
};

void CExoNestedArrayList::Allocate(int32_t nSize) {
    CExoUIntArrayList* pOld = m_pElement;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pElement = new CExoUIntArrayList[nSize];
        if (m_pElement) {
            m_nArraySize = nSize;
        } else {
            m_pElement = pOld;
            return;
        }
    } else {
        m_nArraySize = 0;
        m_pElement = 0;
    }
    for (int32_t i = 0; i < nCopy; ++i) {
        m_pElement[i] = pOld[i];
    }
    if (pOld) {
        delete[] pOld;
    }
}
