// Function: je_ui_00535080
// Address:  0x00535080 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:13:25.091Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00535080
/*
 * Notes:
 * CPanelAmulet2::GetGemFromButton (0x00535080, 213 B) resolves the dragon-amulet gem pointer associated with a UI slot button in Jade Empire's amulet panel (cpanelamulet2.cpp), distinguishing equipped amulet sockets from player inventory gems.
 * 
 * Parameters & Layout:
 * - this (CPanelAmulet2*): holds CAmuletData* m_pAmuletData at +0x323C (equipped gem pointer array at +0x1C).
 * - pButton (CGuiGemButton*): stores signed int m_nGemSlotTag at +0x4C (> 0 encodes equipped socket index tag - 1; <= 0 encodes inventory index -tag).
 * - pbEquipped (int*): optional output flag set to 1 for an equipped socket or 0 for an inventory gem.
 * - CCreature (retrieved via g_pAppManager->m_pWorld->GetPlayerCreature() at 0x00424700): holds CExoArrayListGem m_aInventoryGems at +0xA10 (num at +0x00, elements at +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Evaluates nEquippedIdx = pButton->GetEquippedSlot() ((m_nGemSlotTag > 0) ? (m_nGemSlotTag - 1) : -1). If >= 0, loads pGem = m_pAmuletData->m_aEquippedGems[nEquippedIdx] and sets *pbEquipped = 1 when pbEquipped is non-null.
 * 2. Otherwise evaluates nInvIdx = pButton->GetInventorySlot() ((m_nGemSlotTag <= 0) ? -m_nGemSlotTag : -1), asserts nInvIdx >= 0 at ".\cpanelamulet2.cpp" line 0x47C (1148), fetches the player creature, reads pPlayer->m_aInventoryGems[nInvIdx] with bounds-check assert at "../commoninclude\exobase.h" line 0x72B (1835), and sets *pbEquipped = 0 if non-null.
 * 3. Asserts pGem != nullptr at ".\cpanelamulet2.cpp" line 0x486 (1158) and returns pGem.
 * 
 * Codegen Notes:
 * - Factoring the two inline slot accessors GetEquippedSlot() and GetInventorySlot() on CGuiGemButton reproduces the exact double sign test on m_nGemSlotTag, lea edx, [eax-1] indexing into [ecx+edx*4+0x1c], shrink-wrapped push edi inside the inventory branch, and all 63 instructions byte-for-byte.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class CExoArrayListGem {
public:
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    void** m_pElement; // +0x08

    void* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CCreature {
public:
    uint8_t m_pad00[0xA10];
    CExoArrayListGem m_aInventoryGems; // +0xA10
};

class CWorld {
public:
    CCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CWorld* m_pWorld; // +0xA0
};

extern CAppManager* g_pAppManager;

struct CAmuletData {
    uint8_t m_pad00[0x1C];
    void* m_aEquippedGems[8]; // +0x1C
};

struct CGuiGemButton {
    uint8_t m_pad00[0x4C];
    int m_nGemSlotTag; // +0x4C

    int GetEquippedSlot() const { return (m_nGemSlotTag > 0) ? (m_nGemSlotTag - 1) : -1; }
    int GetInventorySlot() const { return (m_nGemSlotTag <= 0) ? -m_nGemSlotTag : -1; }
};

class CPanelAmulet2 {
public:
    uint8_t m_pad00[0x323C];
    CAmuletData* m_pAmuletData; // +0x323C

    void* GetGemFromButton(CGuiGemButton* pButton, int* pbEquipped);
};

void* CPanelAmulet2::GetGemFromButton(CGuiGemButton* pButton, int* pbEquipped) {
    void* pGem;
    int nEquippedIdx = pButton->GetEquippedSlot();

    if (nEquippedIdx >= 0) {
        pGem = m_pAmuletData->m_aEquippedGems[nEquippedIdx];
        if (pbEquipped != 0) {
            *pbEquipped = 1;
        }
    } else {
        int nInvIdx = pButton->GetInventorySlot();
        if (nInvIdx < 0) {
            g_pExoBase->m_pDebug->Assert(0x47c, ".\\cpanelamulet2.cpp", 0);
        }
        CCreature* pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
        pGem = pPlayer->m_aInventoryGems[nInvIdx];
        if (pbEquipped != 0) {
            *pbEquipped = 0;
        }
    }

    if (pGem == 0) {
        g_pExoBase->m_pDebug->Assert(0x486, ".\\cpanelamulet2.cpp", 0);
    }

    return pGem;
}
