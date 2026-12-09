// Function: je_crt_00540e10
// Address:  0x00540e10 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:24:02.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540e10
/*
 * Notes:
 * CGuiQuickSlotBar::UpdateResourceLocks refreshes the affordability lock flags across all 10 quick-slot entries in the HUD based on the active player's current Chi and Focus resource pools. It fetches the active player creature via g_pGameApp->m_pWorld (+0xa0)->GetActivePlayer() and returns immediately if no active player exists.
 * 
 * Otherwise, it truncates the player's floating-point resource values at CPlayerCreature+0x478 (m_fCurrentChi) and +0x48c (m_fCurrentFocus) to 32-bit integers and iterates through the 10 contiguous 16-byte SQuickSlotState records starting at this+0x184c (fields: m_nFocusCost at +0x0, m_nChiCost at +0x4, m_bChiLocked at +0x8, m_bFocusLocked at +0xc). For each slot, if m_bChiLocked is set and m_nChiCost <= nChi, it clears m_bChiLocked and marks bChanged = 1; if m_bChiLocked is clear and m_nChiCost > nChi, it sets m_bChiLocked = 1 and marks bChanged = 1. It applies the identical hysteresis check to m_bFocusLocked against m_nFocusCost and nFocus.
 * 
 * After scanning all 10 slots, if any lock flag changed, it invokes virtual OnSlotsChanged(1) (vtable slot 26, offset +0x68). Under MSVC 7.1 (/O2 /G7), both float-to-int truncations are inlined via fnstcw / or ah,0xc / fldcw / fistp / fldcw using the 0x10-byte stack frame, while the loop steps a pointer biased to +0x1854 by 0x10 bytes per iteration.
 */

struct CPlayerCreature {
    unsigned char m_pad00[0x478];
    float m_fCurrentChi;
    unsigned char m_pad47C[0x10];
    float m_fCurrentFocus;
};

class CGameWorld {
public:
    CPlayerCreature* GetActivePlayer();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CGameApp* g_pGameApp;

struct SQuickSlotState {
    int m_nFocusCost;
    int m_nChiCost;
    int m_bChiLocked;
    int m_bFocusLocked;
};

class CGuiQuickSlotBar {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25();
    virtual void OnSlotsChanged(int bFlag);

    unsigned char m_pad04[0x1848];
    SQuickSlotState m_aSlots[10];

    void UpdateResourceLocks();
};

void CGuiQuickSlotBar::UpdateResourceLocks() {
    CPlayerCreature* pPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
    if (!pPlayer) {
        return;
    }

    int nChi = (int)pPlayer->m_fCurrentChi;
    int nFocus = (int)pPlayer->m_fCurrentFocus;
    int bChanged = 0;

    for (int i = 0; i < 10; i++) {
        if (m_aSlots[i].m_bChiLocked) {
            if (m_aSlots[i].m_nChiCost <= nChi) {
                m_aSlots[i].m_bChiLocked = 0;
                bChanged = 1;
            }
        } else if (m_aSlots[i].m_nChiCost > nChi) {
            m_aSlots[i].m_bChiLocked = 1;
            bChanged = 1;
        }

        if (m_aSlots[i].m_bFocusLocked) {
            if (m_aSlots[i].m_nFocusCost <= nFocus) {
                m_aSlots[i].m_bFocusLocked = 0;
                bChanged = 1;
            }
        } else if (m_aSlots[i].m_nFocusCost > nFocus) {
            m_aSlots[i].m_bFocusLocked = 1;
            bChanged = 1;
        }
    }

    if (bChanged) {
        OnSlotsChanged(1);
    }
}
