// Function: je_crt_0057cb50
// Address:  0x0057cb50 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:18:27.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057cb50
/*
 * Notes:
 * CGuiStylesPanel::SortQuickStylesToFront (VA 0x0057cb50, Engine_Runtime_CRT.cpp) reorders the styles panel list after base sorting so that the player creature's four primary quick-assigned martial styles appear at the top (indices 0..3) in quick-slot order.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiStylesPanel instance (no stack parameters).
 * - +0x390C (CStyleEntryList m_aStyleEntries): int32_t m_nCount (+0x0), int32_t m_nCapacity (+0x4), SStyleListEntry** m_ppData (+0x8); each SStyleListEntry starts with uint32_t m_nStyleId (+0x0).
 * - CSWSCreature +0x810 (uint32_t m_aQuickStyles[10]): quick-slot style IDs obtained from g_pAppManager->m_pServerExoApp->GetPlayerCreature (0x00424700).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_aStyleEntries.m_nCount <= 0.
 * 2. Calls SortAllStyles (0x0057c710) to establish the canonical base ordering, then fetches the player creature.
 * 3. Loops i from 0 to 3 (the four primary quick slots), scanning j from i to nCount - 1 using bounds-checked operator[] (asserting at "../commoninclude\\exobase.h" line 0x72B on out-of-range).
 * 4. When m_aStyleEntries[j]->m_nStyleId matches pPlayer->m_aQuickStyles[i], saves the entry pointer, removes it via RemoveAt(j) (0x0057ebe0), clamps the insertion index to min(m_nCount, i), inserts it via Insert(pEntry, nPos) (0x0051d0c0), and breaks to the next quick slot.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /G7) caches nCount in a stack slot [esp+0x10], strength-reduces pPlayer->m_aQuickStyles[i] into a 4-byte advancing pointer in [esp+0x14], and allocates pEntry in [esp+0x18] because Insert takes SStyleListEntry* const&.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SStyleListEntry {
    uint32_t m_nStyleId;
};

struct CStyleEntryList {
    int32_t m_nCount;
    int32_t m_nCapacity;
    SStyleListEntry** m_ppData;

    SStyleListEntry* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_ppData[nIndex];
    }

    void RemoveAt(int32_t nIndex);
    void Insert(SStyleListEntry* const& pEntry, int32_t nIndex);
};

class CSWSCreature {
public:
    uint8_t m_pad00[0x810];
    uint32_t m_aQuickStyles[10];
};

class CServerExoApp {
public:
    CSWSCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CGuiStylesPanel {
public:
    uint8_t m_pad00[0x390C];
    CStyleEntryList m_aStyleEntries;

    void SortAllStyles();
    void SortQuickStylesToFront();
};

void CGuiStylesPanel::SortQuickStylesToFront() {
    int32_t nCount = m_aStyleEntries.m_nCount;
    if (nCount <= 0) {
        return;
    }

    SortAllStyles();
    CSWSCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerCreature();

    for (int32_t i = 0; i < 4; ++i) {
        uint32_t nQuickStyleId = pPlayer->m_aQuickStyles[i];
        for (int32_t j = i; j < nCount; ++j) {
            if (m_aStyleEntries[j]->m_nStyleId == nQuickStyleId) {
                SStyleListEntry* pEntry = m_aStyleEntries[j];
                m_aStyleEntries.RemoveAt(j);
                int32_t nPos = (m_aStyleEntries.m_nCount < i) ? m_aStyleEntries.m_nCount : i;
                m_aStyleEntries.Insert(pEntry, nPos);
                break;
            }
        }
    }
}
