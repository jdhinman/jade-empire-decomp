// Function: je_crt_004a0a30
// Address:  0x004a0a30 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:45:28.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a0a30
/*
 * Notes:
 * Role & Subsystem:
 * CObjectReferenceSet::AddUniqueObjectId inserts a 32-bit object identifier into an embedded dynamic array (CExoArrayList<uint32_t>) at offset 0x20 if and only if the identifier is not already present in the list.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CObjectReferenceSet* containing an embedded CExoArrayList<uint32_t> (m_idList) at offset 0x20:
 *   - m_nCount (int, offset 0x20 / list + 0x00): current number of elements in the array.
 *   - m_nCapacity (int, offset 0x24 / list + 0x04): allocated element capacity.
 *   - m_pElements (uint32_t*, offset 0x28 / list + 0x08): heap-allocated element buffer.
 * - nObjectId (uint32_t, stack arg 1, callee-cleaned via ret 0x4): identifier to insert uniquely.
 * 
 * Algorithm & Side Effects:
 * 1. Inlines CExoArrayList<uint32_t>::AddUnique(const uint32_t&) on &this->m_idList.
 * 2. Initializes a match counter to 0 and linearly scans all m_nCount elements in m_pElements, incrementing the counter for each element equal to nObjectId (without early break).
 * 3. If the match count remains 0 (including when m_nCount <= 0), passes a pointer/reference to nObjectId to CExoArrayList<uint32_t>::Add(const uint32_t&) (at 0x4064a0), which appends the element and grows the backing buffer if needed.
 * 4. If the identifier already exists, leaves the list unmodified.
 * 
 * Edge Cases & Invariants:
 * When m_nCount <= 0, the scan loop is bypassed entirely without dereferencing m_pElements, safely handling freshly initialized empty lists where m_pElements may be NULL.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), inlining CExoArrayList::AddUnique(const T&) computes the subobject pointer via add ecx, 0x20 after reading m_nCount into EAX, delays push edi until inside the m_nCount > 0 branch, and passes &nObjectId via lea eax, [esp+0x8] to CExoArrayList::Add.
 */

#include "je_common.h"

template <typename T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    void Add(const T& value);

    void AddUnique(const T& value) {
        int nMatches = 0;
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == value) {
                ++nMatches;
            }
        }
        if (nMatches == 0) {
            Add(value);
        }
    }
};

class CObjectReferenceSet {
public:
    uint8_t m_pad00[0x20];
    CExoArrayList<uint32_t> m_idList;

    void AddUniqueObjectId(uint32_t nObjectId);
};

void CObjectReferenceSet::AddUniqueObjectId(uint32_t nObjectId) {
    m_idList.AddUnique(nObjectId);
}
