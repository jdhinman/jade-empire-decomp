// Function: je_crt_00542100
// Address:  0x00542100 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:52:48.701Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00542100
/*
 * Notes:
 * Member function CGuiCombatPanel::OnQuickStyleRight(void* pUnused, int nStep) in the GUI combat HUD subsystem (0x00542100, 199 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Handles D-pad/quick-style input for the right quick-style slot (slot 2). First queries g_pGameApp->m_pWorld->GetActivePlayer() and checks player state flag 9 (and flag 8 if flag 9 is clear) via CheckStateFlag. If nStep < 0, returns immediately without modifying the HUD.
 * Otherwise, displays the quick-style bar (ShowQuickBar(1)). If nStep != 2, sets a local skip-activation flag; specifically when nStep == 1 (highlight/press step), stores 2 into this->m_nActiveQuickSlot (offset 0x1840) and calls HighlightQuickSlot(2). Always updates the step highlight via UpdateStepHighlight(nStep).
 * When nStep == 2 (confirm/release step) and g_pGameApp->m_pCombatState->m_bStyleSwitchLocked (offset 0x78) is zero, re-fetches the active player; if non-null and active (m_bIsActive at offset 0x588), plays an error/invalid UI sound (PlayUiSound(6) on this->m_pSoundHost at offset 0x28) when m_nRightQuickStyleId (offset 0x818) is -1, or invokes virtual slot 29 (vtable offset 0x74) ActivateQuickStyleSlot(2, 1) to switch styles.
 * 
 * Compiler Codegen Notes:
 * Zero-frame __thiscall keeping this in esi, nStep in edi, and bSkipActivate in ebx across helper calls, with exact short-circuit branch ordering and virtual dispatch on slot 29.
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
    void OnQuickStyleRight(void* pUnused, int nStep);
};

void CGuiCombatPanel::OnQuickStyleRight(void* pUnused, int nStep) {
    CGamePlayer* pPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
    if (pPlayer && !pPlayer->CheckStateFlag(9)) {
        pPlayer->CheckStateFlag(8);
    }

    if (nStep < 0) {
        return;
    }

    ShowQuickBar(1);
    int bSkipActivate = 0;
    if (nStep != 2) {
        if (nStep == 1) {
            m_nActiveQuickSlot = 2;
            HighlightQuickSlot(2);
        }
        bSkipActivate = 1;
    }

    UpdateStepHighlight(nStep);

    if (!bSkipActivate && !g_pGameApp->m_pCombatState->m_bStyleSwitchLocked) {
        CGamePlayer* pCurPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
        if (pCurPlayer && pCurPlayer->m_bIsActive) {
            if (pCurPlayer->m_nRightQuickStyleId == -1) {
                m_pSoundHost->PlayUiSound(6);
            } else {
                ActivateQuickStyleSlot(2, 1);
            }
        }
    }
}
