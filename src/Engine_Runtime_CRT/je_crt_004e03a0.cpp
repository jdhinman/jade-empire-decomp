// Function: je_crt_004e03a0
// Address:  0x004e03a0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:45:29.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e03a0
/*
 * Notes:
 * CEffectListTracker::AddUniqueEffectID(uint32_t nEffectID) inserts an effect ID into a BioWare Aurora CExoArray<uint32_t> only if it is not already present (adjacent to EffectList / EffectListPosition / EffectID serialization routines, called by 0x004e0d90).
 * 
 * Struct layout and parameters:
 * - this (ECX): CEffectListTracker instance.
 *   - +0x1c (CExoArray<uint32_t> m_aEffectIDs): Aurora dynamic array header:
 *     - +0x00 (this+0x1c): int m_nCount.
 *     - +0x04 (this+0x20): int m_nAllocated.
 *     - +0x08 (this+0x24): uint32_t* m_pElements.
 * - nEffectID ([esp+0x4]): 32-bit effect identifier to append uniquely.
 * 
 * Algorithm and side effects:
 * Scans all m_nCount elements of m_aEffectIDs via inline CExoArray::Count(nEffectID), incrementing a match counter whenever an element equals nEffectID. If the array is empty (m_nCount <= 0) or no matches are found, calls CExoArray<uint32_t>::Add(const uint32_t&) (0x004064a0), passing the address of the stack parameter nEffectID.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2 /Ob2) advances ECX by 0x1c up front so ECX holds &m_aEffectIDs for both the inlined scan and the Add call, strength-reduces the loop to a down-counting sub eax, 1 / jne with pointer stride add edx, 4, and passes lea eax, [esp+0x8] by reference to Add.
 */

#include "je_common.h"

template <typename T>
struct CExoArray {
    int m_nCount;     // +0x00
    int m_nAllocated; // +0x04
    T* m_pElements;   // +0x08

    void Add(const T& item);

    int Count(const T& item) const {
        int nMatches = 0;
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == item) {
                ++nMatches;
            }
        }
        return nMatches;
    }
};

class CEffectListTracker {
public:
    uint8_t m_pad00[0x1c];
    CExoArray<uint32_t> m_aEffectIDs; // +0x1c

    void AddUniqueEffectID(uint32_t nEffectID);
};

void CEffectListTracker::AddUniqueEffectID(uint32_t nEffectID) {
    if (m_aEffectIDs.Count(nEffectID) == 0) {
        m_aEffectIDs.Add(nEffectID);
    }
}
