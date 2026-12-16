// Function: je_anim_0045f1b0
// Address:  0x0045f1b0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T21:30:36.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045f1b0
/*
 * Notes:
 * Animation_Skeleton.
 */

#include "je_common.h"

struct CAnimKeyList {
    char** m_pElements;  // +0x0
    unsigned int m_nCount;   // +0x4
    unsigned int m_nField8;  // +0x8

    char* GetAt(unsigned int nIdx, unsigned int nFlag);
};

char* CAnimKeyList::GetAt(unsigned int nIdx, unsigned int nFlag) {
    if (nFlag == 0 || nIdx >= m_nCount) {
        if (nIdx < m_nField8) return m_pElements[m_nCount + nIdx];
        return (char*)0;
    }
    return m_pElements[nIdx];
}
