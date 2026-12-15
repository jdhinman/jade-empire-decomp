// Function: je_ui_00525ac0
// Address:  0x00525ac0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:17:34.098Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525ac0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiConfirmationMenu::OnConfirmDialogCallback(int nDialogId, int nResult) (UI_GUI_Menus.cpp) is a modal confirmation dialog callback for a GUI menu screen. When the user confirms the prompt (nResult > 0), it dismisses the active modal dialog managed by CGuiManager and dispatches the menu's queued game-state transition to CAppManager.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, 2 stack arguments nDialogId at [ESP+0x04] and nResult at [ESP+0x08], callee cleans 8 bytes via ret 0x8). nDialogId is unused in the body.
 * - CGuiConfirmationMenu: stores pending transition arguments m_nPendingState at offset +0xA00 and m_nPendingParam at offset +0xA04.
 * - Global singleton g_pAppManager (CAppManager*): holds CGuiManager* m_pGuiManager at offset +0xB4 and exposes RequestGameState(int nState, int nParam) (__thiscall, callee cleans 8 bytes).
 * - CGuiManager: holds CGuiModalDialog* m_pModalDialog at offset +0x78.
 * - CGuiModalDialog: virtual method SetVisible(int bVisible) at vtable offset +0x44 (slot 17).
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Tests whether nResult > 0 (signed comparison). If nResult <= 0 (cancel/dismiss), the function returns immediately with no side effects. Otherwise, it fetches g_pAppManager->m_pGuiManager; if m_pModalDialog is non-null, it calls m_pModalDialog->SetVisible(0) and clears m_pModalDialog to NULL. Finally, it reloads g_pAppManager and calls RequestGameState(m_nPendingState, m_nPendingParam).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) performs the signed nResult <= 0 check before pushing ESI, keeping the fast cancel path minimal (only EDI saved/restored). Inside the confirmed branch, ESI caches g_pAppManager->m_pGuiManager across the virtual SetVisible(0) call so m_pModalDialog can be cleared without reloading m_pGuiManager, while g_pAppManager itself is reloaded before RequestGameState in case the virtual call mutated global state.
 */

struct CGuiModalDialog {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void SetVisible(int bVisible);
};

struct CGuiManager {
    unsigned char m_pad00[0x78];
    CGuiModalDialog* m_pModalDialog;
};

struct CAppManager {
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;

    void RequestGameState(int nState, int nParam);
};

extern CAppManager* g_pAppManager;

struct CGuiConfirmationMenu {
    unsigned char m_pad00[0xA00];
    int m_nPendingState;
    int m_nPendingParam;

    void OnConfirmDialogCallback(int nDialogId, int nResult);
};

void CGuiConfirmationMenu::OnConfirmDialogCallback(int nDialogId, int nResult) {
    if (nResult > 0) {
        CGuiManager* pGuiManager = g_pAppManager->m_pGuiManager;
        if (pGuiManager->m_pModalDialog != 0) {
            pGuiManager->m_pModalDialog->SetVisible(0);
            pGuiManager->m_pModalDialog = 0;
        }
        g_pAppManager->RequestGameState(m_nPendingState, m_nPendingParam);
    }
}
