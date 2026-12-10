// Function: je_crt_005328f0
// Address:  0x005328f0 (347 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:14:53.503Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005328f0
/*
 * Notes:
 * CQuickSlotAssignPanel::OnConfirmSlot (0x005328f0, 347 B, Engine_Runtime_CRT.cpp) handles confirming a quick-slot assignment for a martial style, checking for occupied slots and either prompting to overwrite or committing the binding and dismissing the modal assignment panel.
 * 
 * Parameters and key class layout:
 * - nUnused (int): unused callback parameter; nClickCount (int): click count (> 0 confirms; callee cleans 8 bytes via ret 0x8).
 * - CQuickSlotAssignPanel: virtual GetPanelId() at vtable +0x64 (slot 25), uint8_t m_nSelectedSlot (+0x3A70, 0xFF indicates no slot selected), int m_nPendingStyleId (+0x3A74).
 * - CAppManager (g_pAppManager): CClientExoApp* m_pClient at +0xA0 (returning CPlayerCharacter* with int m_anQuickSlotStyleId[16] at +0x810) and CGuiManager* m_pGuiManager at +0xB4 (holding CGuiModalControl* m_pModalControl at +0x60, virtual SetModalActive at vtable +0x44).
 * 
 * Algorithm & side effects:
 * 1. If nClickCount > 0 and m_nSelectedSlot != 0xFF, retrieves the active player character; returns early if null.
 * 2. Reads pPlayer->m_anQuickSlotStyleId[m_nSelectedSlot]. If it is occupied (!= -1) by a different style (!= m_nPendingStyleId), opens confirmation dialog panel 7 with prompt strref 0x1091 and binds OnConfirmOverwriteQuickSlot to events 5 and 9 on m_okButton (+0x2C4), then returns.
 * 3. Otherwise notifies hotbar panel 0x1B via NotifySlotAssigned(m_nSelectedSlot), closes this panel via ClosePanel(GetPanelId()), deactivates and clears m_pModalControl if non-null, and calls CommitAssignment().
 * 4. If m_nSelectedSlot == 0xFF (regardless of nClickCount), opens single-button warning dialog panel 7 with strref 0x119EF.
 * 
 * Compiler codegen details:
 * - Binding local CConfirmDialogPanel* pHotbar before NotifySlotAssigned and CGuiManager* pGuiClose before ClosePanel(GetPanelId()) prevents early evaluation of m_nSelectedSlot and preserves edi across GetPanelId(), aligning every register and instruction identically on MSVC 7.1 /O2.
 */

class CPlayerCharacter {
public:
    uint32_t m_pad00[0x810 / 4];
    int m_anQuickSlotStyleId[16]; // +0x810
};

class CClientExoApp {
public:
    CPlayerCharacter* GetPlayerCharacter();
};

class CGuiButton {
public:
    void RegisterCallback(int nEventType, void* pTarget, void* pCallback);
};

class CConfirmDialogPanel {
public:
    uint32_t m_pad00[0x2C4 / 4];
    CGuiButton m_okButton; // +0x2C4

    void SetMessageStrRef(int nStrRef);
    void SetSingleButtonMode(int bSingle);
    void NotifySlotAssigned(uint8_t nSlot);
};

class CGuiModalControl {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void SetModalActive(int bActive); // +0x44 (slot 17)
};

class CGuiManager {
public:
    uint32_t m_pad00[0x60 / 4];
    CGuiModalControl* m_pModalControl; // +0x60

    void ClosePanel(int nPanelId);
    void ShowPanel(int nPanelId, int bFlag);
    CConfirmDialogPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    uint32_t m_pad00[0xA0 / 4];
    CClientExoApp* m_pClient;   // +0xA0
    uint32_t m_padA4[4];
    CGuiManager* m_pGuiManager; // +0xB4
};

extern CAppManager* g_pAppManager;
extern "C" void OnConfirmOverwriteQuickSlot();

class CQuickSlotAssignPanel {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual int GetPanelId(); // +0x64 (slot 25)

    uint32_t m_pad04[(0x3A70 - 0x04) / 4];
    uint8_t m_nSelectedSlot; // +0x3A70
    uint8_t m_pad3A71;
    uint16_t m_pad3A72;
    int m_nPendingStyleId;   // +0x3A74

    void CommitAssignment();
    void OnConfirmSlot(int nUnused, int nClickCount);
};

void CQuickSlotAssignPanel::OnConfirmSlot(int nUnused, int nClickCount)
{
    (void)nUnused;
    if (nClickCount > 0 && m_nSelectedSlot != 0xFF) {
        CPlayerCharacter* pPlayer = g_pAppManager->m_pClient->GetPlayerCharacter();
        if (pPlayer == 0) {
            return;
        }

        int nExistingId = pPlayer->m_anQuickSlotStyleId[m_nSelectedSlot];
        if (nExistingId != -1 && nExistingId != m_nPendingStyleId) {
            g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
            CConfirmDialogPanel* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
            pDialog->SetMessageStrRef(0x1091);
            pDialog->m_okButton.RegisterCallback(5, this, (void*)OnConfirmOverwriteQuickSlot);
            pDialog->m_okButton.RegisterCallback(9, this, (void*)OnConfirmOverwriteQuickSlot);
            return;
        }

        CConfirmDialogPanel* pHotbar = g_pAppManager->m_pGuiManager->GetPanel(0x1B);
        pHotbar->NotifySlotAssigned(m_nSelectedSlot);

        CGuiManager* pGuiClose = g_pAppManager->m_pGuiManager;
        pGuiClose->ClosePanel(GetPanelId());

        CGuiManager* pGui = g_pAppManager->m_pGuiManager;
        if (pGui->m_pModalControl != 0) {
            pGui->m_pModalControl->SetModalActive(0);
            pGui->m_pModalControl = 0;
        }

        CommitAssignment();
    } else if (m_nSelectedSlot == 0xFF) {
        g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
        CConfirmDialogPanel* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
        pDialog->SetMessageStrRef(0x119EF);
        pDialog->SetSingleButtonMode(1);
    }
}
