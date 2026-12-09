// Function: je_crt_005422a0
// Address:  0x005422a0 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:04:14.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005422a0
/*
 * Notes:
 * CGuiStyleQuickBar::OnSlotInput (0x005422a0, 210 B) handles controller/keyboard quick-slot input events for the Jade Empire martial-arts style HUD wheel, updating slot selection and triggering style activation when in combat.
 * 
 * Parameters & Layout:
 * - this (CGuiStyleQuickBar*): vtable slot +0x74 dispatches ActivateStyleSlot(uint8_t nSlot, int bForce); holds CSoundEmitter* m_pSoundEmitter at +0x28 and int m_nSelectedSlot at +0x1840.
 * - nSlotIndex (int), nInputState (int): quick-slot index and input state code (< 0 ignored, 1 = select slot, 2 = activate selected slot).
 * - Global g_pAppManager (0x0076c924): accesses CWorld* (+0xA0) -> GetPlayerCreature() (0x00424700) and CGuiSystem* (+0xB4) -> m_bMenuOpen (+0x78).
 * - CCreature: m_bInCombat at +0x588 and int m_aStyleSlots[] at +0x810.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches the player creature; if present, tests HasCombatState(9) (0x004b81f0) and falls back to HasCombatState(8) if false.
 * 2. If nInputState >= 0, clears highlight via SetHighlight(0) (0x00541740), tracks bSkipActivate = 0, and if nInputState != 2 updates m_nSelectedSlot and calls SelectSlot(nSlotIndex) (0x00541f60) when nInputState == 1 before setting bSkipActivate = 1.
 * 3. Calls SetInputMode(nInputState) (0x00541130). If bSkipActivate == 0 (i.e. nInputState == 2), checks that no menu is open, re-fetches the player creature, and verifies m_bInCombat != 0.
 * 4. If m_aStyleSlots[m_nSelectedSlot] == -1 (empty slot), plays UI error sound 6 via 0x0051bf00 and returns; otherwise invokes ActivateStyleSlot((uint8_t)m_nSelectedSlot, 1) via vtable +0x74.
 * 
 * Codegen Notes:
 * - Using a local int bSkipActivate flag reproduces the exact xor edi, edi / mov edi, 1 / test edi, edi flow and CSE of g_pAppManager in eax across the menu and world checks, matching all 70 instructions byte-for-byte.
 */

#include "je_common.h"

class CCreature {
public:
    uint8_t m_pad00[0x588];
    int m_bInCombat;          // +0x588
    uint8_t m_pad58C[0x284];
    int m_aStyleSlots[16];    // +0x810

    int HasCombatState(int nState);
};

class CWorld {
public:
    CCreature* GetPlayerCreature();
};

class CGuiSystem {
public:
    uint8_t m_pad00[0x78];
    int m_bMenuOpen; // +0x78
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CWorld* m_pWorld;          // +0xA0
    uint8_t m_padA4[0x10];
    CGuiSystem* m_pGuiSystem;  // +0xB4
};

extern CAppManager* g_pAppManager;

class CSoundEmitter {
public:
    void PlayUiSound(int nSoundId);
};

class CGuiStyleQuickBar {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void ActivateStyleSlot(uint8_t nSlot, int bForce); // +0x74

    uint8_t m_pad04[0x24];
    CSoundEmitter* m_pSoundEmitter; // +0x28
    uint8_t m_pad2C[0x1814];
    int m_nSelectedSlot;            // +0x1840

    void SetHighlight(int bEnabled);
    void SelectSlot(int nSlotIndex);
    void SetInputMode(int nInputState);
    void OnSlotInput(int nSlotIndex, int nInputState);
};

void CGuiStyleQuickBar::OnSlotInput(int nSlotIndex, int nInputState) {
    CCreature* pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
    if (pPlayer != 0) {
        if (!pPlayer->HasCombatState(9)) {
            pPlayer->HasCombatState(8);
        }
    }

    if (nInputState >= 0) {
        SetHighlight(0);
        int bSkipActivate = 0;
        if (nInputState != 2) {
            if (nInputState == 1) {
                m_nSelectedSlot = nSlotIndex;
                SelectSlot(nSlotIndex);
            }
            bSkipActivate = 1;
        }
        SetInputMode(nInputState);

        if (bSkipActivate == 0) {
            if (g_pAppManager->m_pGuiSystem->m_bMenuOpen == 0) {
                CCreature* pCurPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
                if (pCurPlayer != 0 && pCurPlayer->m_bInCombat != 0) {
                    if (pCurPlayer->m_aStyleSlots[m_nSelectedSlot] == -1) {
                        m_pSoundEmitter->PlayUiSound(6);
                        return;
                    }
                    ActivateStyleSlot((uint8_t)m_nSelectedSlot, 1);
                }
            }
        }
    }
}
