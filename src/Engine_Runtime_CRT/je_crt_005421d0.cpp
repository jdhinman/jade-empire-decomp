// Function: je_crt_005421d0
// Address:  0x005421d0 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:53:53.064Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005421d0
/*
 * Notes:
 * Member function CGuiCombatPanel::OnQuickStyleLeft(void* pUnused, int nStep) in the GUI combat HUD subsystem (0x005421d0, 199 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Handles D-pad/quick-style input for the left quick-style slot (slot 3), mirroring OnQuickStyleRight (0x00542100). First retrieves the active player via g_pGameApp->m_pWorld->GetActivePlayer() and queries CheckStateFlag(9) (falling through to CheckStateFlag(8) when flag 9 is not set). Returns immediately if nStep < 0.
 * Otherwise, displays the quick-style bar (ShowQuickBar(1)). When nStep != 2, marks activation skipped; specifically when nStep == 1 (highlight/press step), records slot 3 in this->m_nActiveQuickSlot (offset 0x1840) and calls HighlightQuickSlot(3). Always calls UpdateStepHighlight(nStep) afterward.
 * When nStep == 2 (confirm/release step) and g_pGameApp->m_pCombatState->m_bStyleSwitchLocked (offset 0x78) is clear, re-fetches the active player; if present and active (m_bIsActive at offset 0x588), plays UI error sound 6 via this->m_pSoundHost->PlayUiSound(6) when m_nLeftQuickStyleId (offset 0x81C) equals -1, or dispatches virtual slot 29 (vtable offset 0x74) ActivateQuickStyleSlot(3, 1).
 * 
 * Compiler Codegen Notes:
 * Zero-frame __thiscall identical in structure to OnQuickStyleRight, holding this in esi, nStep in edi, and bSkipActivate in ebx across calls with identical branch layout and virtual call on slot 29.
 */

class CGamePlayer {
public:
    unsigned char m_pad00[0x588];
    int m_bIsActive;
    unsigned char m_pad58C[0x28c];
    int m_nRightQuickStyleId;
    int m_nLeftQuickStyleId;

    int CheckStateFlag(int nFlagId);
};

class CGameWorld {
public:
    CGamePlayer* GetActivePlayer();
};

struct CGameCombatState {
    unsigned char m_pad00[0x78];
    int m_bStyleSwitchLocked;
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    unsigned char m_padA4[0x10];
    CGameCombatState* m_pCombatState;
};

extern CGameApp* g_pGameApp;

class CGuiSoundHost {
public:
    void PlayUiSound(int nSoundId);
};

class CGuiCombatPanel {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void ActivateQuickStyleSlot(int nSlot, int bPlayFeedback);

    unsigned char m_pad04[0x24];
    CGuiSoundHost* m_pSoundHost;
    unsigned char m_pad2C[0x1814];
    int m_nActiveQuickSlot;

    void ShowQuickBar(int bVisible);
    void HighlightQuickSlot(int nSlot);
    void UpdateStepHighlight(int nStep);
    void OnQuickStyleLeft(void* pUnused, int nStep);
};

void CGuiCombatPanel::OnQuickStyleLeft(void* pUnused, int nStep) {
    CGamePlayer* pPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
    if (pPlayer && !pPlayer->CheckStateFlag(9)) {
        pPlayer->CheckStateFlag(8);
    }

    if (nStep > 0) {
        return;
    }

    ShowQuickBar(1);
    int bSkipActivate = 0;
    if (nStep != -2) {
        if (nStep == -1) {
            m_nActiveQuickSlot = 3;
            HighlightQuickSlot(3);
        }
        bSkipActivate = 1;
    }

    UpdateStepHighlight(nStep);

    if (!bSkipActivate && !g_pGameApp->m_pCombatState->m_bStyleSwitchLocked) {
        CGamePlayer* pCurPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
        if (pCurPlayer && pCurPlayer->m_bIsActive) {
            if (pCurPlayer->m_nLeftQuickStyleId == -1) {
                m_pSoundHost->PlayUiSound(6);
            } else {
                ActivateQuickStyleSlot(3, 1);
            }
        }
    }
}
