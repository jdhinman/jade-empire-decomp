// Function: je_crt_004017c0
// Address:  0x004017c0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:05:46.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004017c0
/*
 * Notes:
 * Subsystem: Core Aurora dynamic array container (Engine_Runtime_CRT / CExoArrayList<uint32_t>).
 * Role: CExoArrayListUInt::RemoveValue(const unsigned int& rValue) checks whether a 32-bit unsigned value exists in the array list and, if present, finds its first occurrence and removes it via DelIndex.
 * Parameters and struct layout:
 * - this (ecx): CExoArrayListUInt instance. Field m_nNum (+0x00) is the active element count, m_nArraySize (+0x04) is allocated capacity, and m_pElements (+0x08) points to the contiguous uint32_t buffer.
 * - rValue ([esp+0x04]): const reference to the 32-bit unsigned value to remove.
 * Algorithm and edge cases:
 * If m_nNum <= 0, returns 1 immediately without touching m_pElements. Otherwise counts occurrences of rValue across [0, m_nNum) using a pointer-strided loop. If the count is non-zero, performs an inlined IndexOf linear scan over m_pElements; if a matching index (!= -1) is found, calls DelIndex(nIndex) to compact the array. Always returns 1.
 * Modding hooks and codegen details:
 * This container is used throughout Jade Empire for object ID sets, effect lists, and target tracking lists. MSVC 7.1 caches m_nNum in esi, m_pElements in edx, and *(&rValue) in ebp, strength-reducing the counting loop to a countdown in edi and folding the not-found path of IndexOf directly into an early return-1 epilogue.
 */

#include "je_common.h"

class CExoArrayListUInt {
public:
    int m_nNum;
    int m_nArraySize;
    unsigned int* m_pElements;

    void DelIndex(int nIndex);

    inline int IndexOf(unsigned int nValue) const {
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pElements[i] == nValue) {
                return i;
            }
        }
        return -1;
    }

    int RemoveValue(const unsigned int& rValue);
};

int CExoArrayListUInt::RemoveValue(const unsigned int& rValue) {
    int nCount = 0;
    for (int i = 0; i < m_nNum; ++i) {
        if (m_pElements[i] == rValue) {
            ++nCount;
        }
    }
    if (nCount != 0) {
        int nIndex = IndexOf(rValue);
        if (nIndex != -1) {
            DelIndex(nIndex);
        }
    }
    return 1;
}
