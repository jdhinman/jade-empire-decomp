// Function: je_crt_004e2550
// Address:  0x004e2550 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:26:49.300Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2550
/*
 * Notes:
 * CAbilityManager::ConsumeAbilityUse (Engine_Runtime_CRT.cpp, 0x004e2550, 291 bytes) applies a stored ability/item slot to a target, decrements its remaining use count, and removes the slot entry from the dynamic array if uses reach zero.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAbilityManager* instance:
 *   - +0x04: m_aSlots (CAbilitySlotArray / CExoArrayList<SAbilitySlot>) holding m_nCount (+0x04), m_nAlloc (+0x08), and m_pElements (+0x0C).
 * - SAbilitySlot (8 bytes): m_nId (+0x00, uint16_t), m_nFlags (+0x02, uint8_t), m_nUses (+0x03, uint8_t), m_nField04 (+0x04, uint32_t).
 * - pTarget (CAbilityTarget*): target object whose ApplyAbilitySlot(SAbilitySlot*) is invoked.
 * - nAbilityId (uint16_t): identifier looked up via FindSlot(nAbilityId, &nIndex).
 * - nUnused (uint32_t): third stack parameter (ret 0x0C).
 * 
 * Algorithm & Side Effects:
 * Initializes nIndex = 0 and searches m_aSlots via FindSlot(nAbilityId, &nIndex). If found, copies nIndex into nSlot, calls pTarget->ApplyAbilitySlot(&m_aSlots[nSlot]), decrements m_aSlots[nSlot].m_nUses when > 0, and removes the entry via m_aSlots.RemoveAt(nSlot) if m_nUses == 0. Each operator[] access runs the inline CExoArrayList bounds assertion at exobase.h line 0x72B.
 * 
 * Compiler Codegen Notes:
 * Copying nIndex into a non-address-taken local nSlot keeps the index in edi and nSlot*8 in ebp across all five inlined operator[] checks, while reading uint8_t nUses = m_aSlots[nSlot].m_nUses before writing nUses - 1 preserves nUses in bl across the second bounds assertion and matches all 93 instructions.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SAbilitySlot {
    uint16_t m_nId;
    uint8_t m_nFlags;
    uint8_t m_nUses;
    uint32_t m_nField04;
};

class CAbilitySlotArray {
public:
    int32_t m_nCount;
    int32_t m_nAlloc;
    SAbilitySlot* m_pElements;

    SAbilitySlot& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFailed(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int32_t nIndex);
};

class CAbilityTarget {
public:
    void ApplyAbilitySlot(SAbilitySlot* pSlot);
};

class CAbilityManager {
public:
    uint32_t m_nField00;
    CAbilitySlotArray m_aSlots;

    int32_t FindSlot(uint16_t nAbilityId, int32_t* pOutIndex);
    void ConsumeAbilityUse(CAbilityTarget* pTarget, uint16_t nAbilityId, uint32_t nUnused);
};

void CAbilityManager::ConsumeAbilityUse(CAbilityTarget* pTarget, uint16_t nAbilityId, uint32_t nUnused) {
    int32_t nIndex = 0;
    if (FindSlot(nAbilityId, &nIndex)) {
        int32_t nSlot = nIndex;
        pTarget->ApplyAbilitySlot(&m_aSlots[nSlot]);
        if (m_aSlots[nSlot].m_nUses > 0) {
            uint8_t nUses = m_aSlots[nSlot].m_nUses;
            m_aSlots[nSlot].m_nUses = nUses - 1;
        }
        if (m_aSlots[nSlot].m_nUses == 0) {
            m_aSlots.RemoveAt(nSlot);
        }
    }
}
