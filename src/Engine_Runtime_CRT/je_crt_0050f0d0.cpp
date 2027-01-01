// Function: je_crt_0050f0d0
// Address:  0x0050f0d0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:16:09.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f0d0
/*
 * Notes:
 * CExoArrayList<STrackedAllocation>::DelIndex (0x0050f0d0, 135 B, __thiscall, ret 4) removes one 12-byte tracked-allocation record and compact-shifts the tail. Layout: m_nNum +0x00, m_nArraySize +0x04, m_pElement +0x08; STrackedAllocation is m_nTag +0x00, m_pAddress +0x04, m_nSize +0x08. Out-of-range nIndex still continues after Assert(0x7EE); after the decrement a negative count asserts 0x7F5. Capacity is not shrunk. Callers include RemoveTrackedAllocation at 0x0050f160, which subtracts m_nSize from g_nTotalTrackedBytes then deletes the matching slot. Safe for mods that walk the tracker: delete high indices first, and never assume the vacated tail slot is cleared.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct STrackedAllocation {
    uint32_t m_nTag;
    void* m_pAddress;
    uint32_t m_nSize;
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void DelIndex(int nIndex);
};

template <class T>
void CExoArrayList<T>::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pDebug->Assert(0x7EE, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    m_nNum--;
    for (; nIndex < m_nNum; nIndex++) {
        m_pElement[nIndex] = m_pElement[nIndex + 1];
    }

    if (m_nNum < 0) {
        g_pExoBase->m_pDebug->Assert(0x7F5, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
}

template void CExoArrayList<STrackedAllocation>::DelIndex(int nIndex);
