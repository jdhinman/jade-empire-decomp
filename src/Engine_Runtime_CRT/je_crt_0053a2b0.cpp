// Function: je_crt_0053a2b0
// Address:  0x0053a2b0 (214 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:20:02.132Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053a2b0
/*
 * Notes:
 * CGuiStyleScreen::OnCancelButton processes cancel/back input events for a two-mode Jade Empire GUI screen (such as the combat styles/character customization panel). When the second stack argument nEventValue is greater than zero, it first notifies the global GUI manager at g_pGameApp->m_pGui (+0xb4) via SetInputState(1) and then dispatches on the screen's current state field m_nScreenMode at this+0xd4 via a two-case switch statement.
 * 
 * In mode 0 (browse mode), it plays UI sound 6 via m_pOwner->GetGuiManager()->PlayUiSound(6) (m_pOwner at this+0x28, virtual slot 0). It then checks that panel 5 exists, that m_pListControl (this+0x5c58) is non-null, and that m_pListControl->IsBusy() returns zero; if all conditions pass, it closes panel 5 by calling GetPanel(5)->Close().
 * 
 * In mode 1 (selection/edit mode), it calls SetAnimationSpeed(0, -1.0f), restores m_nActiveSlot (this+0x16cc) from m_nPendingSlot (this+0x5c24), resets m_nPendingSlot to -1, invokes SyncSlotSelection() and RefreshWidgets(), updates the embedded CGuiTextLabel at this+0x330 with StrRef 0xab84, and returns m_nScreenMode to 0. Under MSVC 7.1 (/O2), the switch generates sub eax,0 / je / sub eax,1 / jne with an inline epilogue on case 1, and binding pGui to a local before GetPanel(5)->Close() keeps push 5 ordered after the virtual GetGuiManager() call.
 */

class CGuiSubPanel {
public:
    void Close();
};

class CGuiManager {
public:
    void SetInputState(int bActive);
    void PlayUiSound(int nSoundId);
    CGuiSubPanel* GetPanel(int nPanelId);
};

struct CGameApp {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGui;
};

extern CGameApp* g_pGameApp;

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager();
};

class CGuiTextLabel {
public:
    void SetStrRef(int nStrRef);
};

class CGuiListControl {
public:
    int IsBusy();
};

class CGuiStyleScreen {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;
    unsigned char m_pad2C[0xa8];
    int m_nScreenMode;
    unsigned char m_padD8[0x258];
    CGuiTextLabel m_TitleLabel;
    unsigned char m_pad331[0x139b];
    int m_nActiveSlot;
    unsigned char m_pad16D0[0x4554];
    int m_nPendingSlot;
    unsigned char m_pad5C28[0x30];
    CGuiListControl* m_pListControl;

    void SetAnimationSpeed(int nChannel, float fSpeed);
    void SyncSlotSelection();
    void RefreshWidgets();
    void OnCancelButton(int nControlId, int nEventValue);
};

void CGuiStyleScreen::OnCancelButton(int nControlId, int nEventValue) {
    if (nEventValue > 0) {
        g_pGameApp->m_pGui->SetInputState(1);
        switch (m_nScreenMode) {
        case 0:
            m_pOwner->GetGuiManager()->PlayUiSound(6);
            if (m_pOwner->GetGuiManager()->GetPanel(5) && m_pListControl && !m_pListControl->IsBusy()) {
                CGuiManager* pGui = m_pOwner->GetGuiManager();
                pGui->GetPanel(5)->Close();
            }
            break;
        case 1:
            SetAnimationSpeed(0, -1.0f);
            m_nActiveSlot = m_nPendingSlot;
            m_nPendingSlot = -1;
            SyncSlotSelection();
            RefreshWidgets();
            m_TitleLabel.SetStrRef(0xab84);
            m_nScreenMode = 0;
            break;
        }
    }
}
