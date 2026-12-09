// Function: je_crt_00542440
// Address:  0x00542440 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:04:40.142Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00542440
/*
 * Notes:
 * CGuiStyleQuickBar::ActivateStyleSlot (0x00542440, 213 B) activates the martial-arts combat style bound to a HUD quick-slot index, enforcing cooldown gating, combat-state blocks, and non-combat fallback handling.
 * 
 * Parameters & Layout:
 * - this (CGuiStyleQuickBar*): vtable slot +0x6C dispatches OnStyleActivated(int nStyleId, int bForce); holds float m_fCooldownTimer at +0x1838, int m_nHighlightedStyleId at +0x1844, and int m_bHighlightedActive at +0x1848.
 * - nSlot (uint8_t): quick-slot index (0..15) indexing CCreature::m_aStyleSlots[] at +0x810.
 * - bUnused (int): unused second stack argument (callee-cleaned ret 0x8).
 * - CCreature: vtable slot +0x138 dispatches CanUseStyle(int nStyleId, int bCheckMode); holds int m_bInCombat at +0x588 and int m_aStyleSlots[] at +0x810.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the player creature via g_pAppManager->m_pWorld->GetPlayerCreature() (0x00424700). If present, aborts immediately if HasCombatState(0x1D) (0x004b81f0) is true, or delegates to SelectNonCombatSlot(nSlot) (0x00541a60) and returns when m_bInCombat == 0.
 * 2. Checks m_fCooldownTimer <= 0.0f (fcomp 0.0f; test ah, 0x41; jp); if expired, resets m_fCooldownTimer = 0.5f.
 * 3. Re-fetches the player creature to read nStyleId = m_aStyleSlots[nSlot], verifies pPlayer->CanUseStyle(nStyleId, 1) and !pPlayer->HasCombatState(0x54).
 * 4. If m_bInCombat != 0, calls NotifySlotChanged(nSlot, 0) (0x00540c20); if nStyleId == m_nHighlightedStyleId, sets m_bHighlightedActive = 1; finally calls OnStyleActivated(nStyleId, 1) via vtable +0x6C.
 * 
 * Codegen Notes:
 * - Shrink-wrapping push ebx / push ebp inside the m_fCooldownTimer <= 0.0f block, widening uint8_t nSlot to int for SelectNonCombatSlot while passing raw uint8_t to NotifySlotChanged, reproduces all 68 instructions byte-for-byte.
 */

#include "je_common.h"

class CCreature {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08(); virtual void VFunc0C();
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24(); virtual void VFunc28(); virtual void VFunc2C();
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54(); virtual void VFunc58(); virtual void VFunc5C();
    virtual void VFunc60(); virtual void VFunc64(); virtual void VFunc68(); virtual void VFunc6C();
    virtual void VFunc70(); virtual void VFunc74(); virtual void VFunc78(); virtual void VFunc7C();
    virtual void VFunc80(); virtual void VFunc84(); virtual void VFunc88(); virtual void VFunc8C();
    virtual void VFunc90(); virtual void VFunc94(); virtual void VFunc98(); virtual void VFunc9C();
    virtual void VFuncA0(); virtual void VFuncA4(); virtual void VFuncA8(); virtual void VFuncAC();
    virtual void VFuncB0(); virtual void VFuncB4(); virtual void VFuncB8(); virtual void VFuncBC();
    virtual void VFuncC0(); virtual void VFuncC4(); virtual void VFuncC8(); virtual void VFuncCC();
    virtual void VFuncD0(); virtual void VFuncD4(); virtual void VFuncD8(); virtual void VFuncDC();
    virtual void VFuncE0(); virtual void VFuncE4(); virtual void VFuncE8(); virtual void VFuncEC();
    virtual void VFuncF0(); virtual void VFuncF4(); virtual void VFuncF8(); virtual void VFuncFC();
    virtual void VFunc100(); virtual void VFunc104(); virtual void VFunc108(); virtual void VFunc10C();
    virtual void VFunc110(); virtual void VFunc114(); virtual void VFunc118(); virtual void VFunc11C();
    virtual void VFunc120(); virtual void VFunc124(); virtual void VFunc128(); virtual void VFunc12C();
    virtual void VFunc130(); virtual void VFunc134();
    virtual int CanUseStyle(int nStyleId, int bCheckMode); // +0x138

    uint8_t m_pad04[0x584];
    int m_bInCombat;        // +0x588
    uint8_t m_pad58C[0x284];
    int m_aStyleSlots[16];  // +0x810

    int HasCombatState(int nState);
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

class CGuiStyleQuickBar {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08(); virtual void VFunc0C();
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24(); virtual void VFunc28(); virtual void VFunc2C();
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54(); virtual void VFunc58(); virtual void VFunc5C();
    virtual void VFunc60(); virtual void VFunc64(); virtual void VFunc68();
    virtual void OnStyleActivated(int nStyleId, int bForce); // +0x6C

    uint8_t m_pad04[0x1834];
    float m_fCooldownTimer;       // +0x1838
    uint32_t m_nPad183C;
    int m_nSelectedSlot;          // +0x1840
    int m_nHighlightedStyleId;    // +0x1844
    int m_bHighlightedActive;     // +0x1848

    void SelectNonCombatSlot(int nSlot);
    void NotifySlotChanged(uint8_t nSlot, int bParam);
    void ActivateStyleSlot(uint8_t nSlot, int bUnused);
};

void CGuiStyleQuickBar::ActivateStyleSlot(uint8_t nSlot, int bUnused) {
    CCreature* pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
    if (pPlayer != 0) {
        if (pPlayer->HasCombatState(0x1D)) {
            return;
        }
        if (pPlayer->m_bInCombat == 0) {
            SelectNonCombatSlot(nSlot);
            return;
        }
    }

    if (m_fCooldownTimer <= 0.0f) {
        m_fCooldownTimer = 0.5f;
        int nStyleId = g_pAppManager->m_pWorld->GetPlayerCreature()->m_aStyleSlots[nSlot];
        if (pPlayer->CanUseStyle(nStyleId, 1) && !pPlayer->HasCombatState(0x54)) {
            if (pPlayer->m_bInCombat != 0) {
                NotifySlotChanged(nSlot, 0);
            }
            if (nStyleId == m_nHighlightedStyleId) {
                m_bHighlightedActive = 1;
            }
            OnStyleActivated(nStyleId, 1);
        }
    }
}
