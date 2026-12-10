// Function: je_crt_004e1c40
// Address:  0x004e1c40 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:27:16.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1c40
/*
 * Notes:
 * CAbilityManager::RemoveAbilityUses (Engine_Runtime_CRT.cpp, 0x004e1c40, 291 bytes) locates an ability/item slot by ID, subtracts a specified number of uses (removing the slot entirely if remaining uses drop to zero or below), and notifies the owner's ability listener if present.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAbilityManager* instance:
 *   - +0x00: m_pOwner (CAbilityOwner*) owning object with virtual GetAbilityListener() at vtable +0x28.
 *   - +0x04: m_aSlots (CAbilitySlotArray / CExoArrayList<SAbilitySlot>) holding m_nCount (+0x04), m_nAlloc (+0x08), and m_pElements (+0x0C).
 * - SAbilitySlot (8 bytes): m_nId (+0x00, uint16_t), m_nFlags (+0x02, uint8_t), m_nUses (+0x03, uint8_t), m_nField04 (+0x04, uint32_t).
 * - nAbilityId (uint16_t): ability/item ID to search for in m_aSlots.
 * - nCount (uint8_t): number of uses to subtract; sentinel value 0xFF skips mutating m_aSlots while still firing OnAbilityRemoved.
 * 
 * Algorithm & Side Effects:
 * Scans m_aSlots from index 0 to m_nCount - 1 comparing m_aSlots[i].m_nId == nAbilityId. On the first match: if nCount != 0xFF, removes the entry via m_aSlots.RemoveAt(i) when (int32_t)m_aSlots[i].m_nUses - (int32_t)nCount <= 0, otherwise subtracts nCount from m_aSlots[i].m_nUses. Then checks m_pOwner->GetAbilityListener() and, if non-null, invokes OnAbilityRemoved(nAbilityId, nCount) before returning.
 * 
 * Compiler Codegen Notes:
 * Sister function to ConsumeAbilityUse (0x004e2550) using the identical CExoArrayList::operator[] bounds assert at exobase.h line 0x72B and local uint8_t nUses read-before-write idiom, matching all 101 instructions on the first compile.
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

class CAbilityListener {
public:
    void OnAbilityRemoved(uint16_t nAbilityId, uint8_t nCount);
};

class CAbilityOwner {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {}
    virtual CAbilityListener* GetAbilityListener() { return 0; }
};

class CAbilityManager {
public:
    CAbilityOwner* m_pOwner;
    CAbilitySlotArray m_aSlots;

    void RemoveAbilityUses(uint16_t nAbilityId, uint8_t nCount);
};

void CAbilityManager::RemoveAbilityUses(uint16_t nAbilityId, uint8_t nCount) {
    for (int32_t i = 0; i < m_aSlots.m_nCount; ++i) {
        if (m_aSlots[i].m_nId == nAbilityId) {
            if (nCount != 0xFF) {
                if ((int32_t)m_aSlots[i].m_nUses - (int32_t)nCount <= 0) {
                    m_aSlots.RemoveAt(i);
                } else {
                    uint8_t nUses = m_aSlots[i].m_nUses;
                    m_aSlots[i].m_nUses = nUses - nCount;
                }
            }
            if (m_pOwner->GetAbilityListener()) {
                m_pOwner->GetAbilityListener()->OnAbilityRemoved(nAbilityId, nCount);
            }
            return;
        }
    }
}
