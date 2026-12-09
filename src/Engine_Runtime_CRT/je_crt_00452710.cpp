// Function: je_crt_00452710
// Address:  0x00452710 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:26:43.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00452710
/*
 * Notes:
 * CResourcePool::FindAvailableSlot (0x00452710, 167 bytes, __thiscall, 1 stack arg, ret 0x4) performs a linear scan over a CExoArrayList of CResourceSlot pointers to locate the first inactive slot matching a requested identifier.
 * 
 * Parameters & object layout:
 * - nID (uint32_t, [esp+4]): identifier to match against each slot's m_nID field.
 * - CResourcePool: m_aSlots (CExoArrayList<CResourceSlot*>) at +0x00 (m_nNum at +0x00, m_nArraySize at +0x04, m_pElement at +0x08).
 * - CResourceSlot: m_nID at +0x00, m_bInUse flag at +0x3C.
 * - g_pExoBase->m_pDebug (+0x08): receives bounds-check assertions from "../commoninclude\\exobase.h" line 0x72B (1835).
 * 
 * Algorithm & side effects:
 * 1. Loops index i from 0 to m_aSlots.m_nNum - 1.
 * 2. Indexes m_aSlots[i] through the bounds-checked operator[] and compares m_aSlots[i]->m_nID == nID.
 * 3. On ID match, indexes m_aSlots[i] again and checks whether m_bInUse == 0.
 * 4. When both conditions hold, returns m_aSlots[i] via a third checked operator[] access; otherwise continues until loop exhaustion and returns NULL.
 * 
 * Compiler codegen:
 * - Because each m_aSlots[i] invokes the inline bounds-checked operator[] without caching the pointer in a local, MSVC 7.1 inlines all three bounds checks (including the assertion call to g_pExoBase->m_pDebug->Assert at line 0x72B) and hoists nID into EBX after the empty-array early exit.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CResourceSlot {
    uint32_t m_nID;        // +0x00
    uint8_t m_pad04[0x38];
    int m_bInUse;          // +0x3C
};

struct CResourcePool {
    CExoArrayList<CResourceSlot*> m_aSlots; // +0x00

    CResourceSlot* FindAvailableSlot(uint32_t nID);
};

CResourceSlot* CResourcePool::FindAvailableSlot(uint32_t nID) {
    for (int i = 0; i < m_aSlots.m_nNum; ++i) {
        if (m_aSlots[i]->m_nID == nID && m_aSlots[i]->m_bInUse == 0) {
            return m_aSlots[i];
        }
    }
    return 0;
}
