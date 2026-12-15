// Function: je_anim_004aa970
// Address:  0x004aa970 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:34:43.536Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aa970
/*
 * Notes:
 * CCreatureAnimData::SharesEntryWith checks whether two creature animation/actor objects share at least one common 32-bit identifier in their respective CEntryIdList collections.
 * 
 * Parameters and struct layout:
 * - this (CCreatureAnimData*): holds CEntryIdList* m_pEntryList at +0x4fc.
 * - pOther (CCreatureAnimData*): peer object whose m_pEntryList (+0x4fc) is compared against this->m_pEntryList.
 * - CEntryIdList: int m_nCount at +0x00, int m_nCapacity at +0x04, CEntryId* m_pElements at +0x08; GetAt(int) returns a 4-byte non-POD CEntryId by value (defaulting to 0xFFFFFFFF if out of range).
 * 
 * Algorithm and edge cases:
 * 1. If pOther is NULL, branches directly to the shared return-0 epilogue.
 * 2. Performs an O(N*M) nested loop over i in [0, this->m_pEntryList->m_nCount) and j in [0, pOther->m_pEntryList->m_nCount).
 * 3. Calls pOther->m_pEntryList->GetAt(j) and this->m_pEntryList->GetAt(i), compares their 32-bit IDs via CEntryId::operator==, and returns 1 on the first match.
 * 4. Returns 0 if either list is empty or no common entry is found.
 * 
 * Codegen notes:
 * Because CEntryId has user-defined constructors, MSVC 7.1 returns it via a hidden sret pointer (allocating two 4-byte stack temporaries). Caching CEntryIdList* pList = m_pEntryList inside the inner loop loads edi before the first GetAt call, occupying all four callee-saved registers (ebp=i, esi=j, edi=pList, ebx=&rhsTemp) and spilling this to [esp+0x10] in a 12-byte (sub esp, 0xc) stack frame.
 */

#include "je_common.h"

struct CEntryId {
    uint32_t m_nId;

    CEntryId() : m_nId(0xffffffff) {}
    CEntryId(uint32_t nId) : m_nId(nId) {}
    bool operator==(const CEntryId& other) const {
        return m_nId == other.m_nId;
    }
};

struct CEntryIdList {
    int m_nCount;
    int m_nCapacity;
    CEntryId* m_pElements;

    CEntryId GetAt(int nIndex);
};

struct CCreatureAnimData {
    unsigned char m_pad00[0x4fc];
    CEntryIdList* m_pEntryList;

    int SharesEntryWith(CCreatureAnimData* pOther);
};

int CCreatureAnimData::SharesEntryWith(CCreatureAnimData* pOther) {
    if (pOther != 0) {
        for (int i = 0; i < m_pEntryList->m_nCount; i++) {
            for (int j = 0; j < pOther->m_pEntryList->m_nCount; j++) {
                CEntryIdList* pList = m_pEntryList;
                if (pList->GetAt(i) == pOther->m_pEntryList->GetAt(j)) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
