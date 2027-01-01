// Function: je_crt_004f02e0
// Address:  0x004f02e0 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:06:18.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f02e0
/*
 * Notes:
 * CExoArrayList copy constructor at 0x004f02e0 copies a 4-byte-element dynamic array used throughout Jade Empire engine code. Layout is m_nNum at +0, m_nArraySize at +4, m_pElement at +8. The constructor starts empty and appends every source element through Add, so growth policy (initial 16, then doubling) and the exobase.h assertions at lines 0x731 and 0x77c still apply. Modders who replace this constructor must preserve the empty-start plus Add loop; a raw memcpy of the source buffer would skip capacity growth and leave the destination aliasing the source heap block. The function returns this in EAX and cleans one stack argument with ret 4.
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

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void Allocate(int nSize);

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void Add(const T& t) {
        if (m_nNum > m_nArraySize) {
            g_pExoBase->m_pDebug->Assert(0x77C, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
        }
        m_pElement[m_nNum] = t;
        ++m_nNum;
    }

    CExoArrayList(const CExoArrayList& rhs);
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

template CExoArrayList<uint32_t>::CExoArrayList(const CExoArrayList<uint32_t>& rhs);
