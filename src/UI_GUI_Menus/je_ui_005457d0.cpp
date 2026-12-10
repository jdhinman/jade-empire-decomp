// Function: je_ui_005457d0
// Address:  0x005457d0 (346 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:12:32.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005457d0
/*
 * Notes:
 * CPanelControlDisplay::OnBackAction (0x005457d0, 346 B, UI_GUI_Menus.cpp) handles backing out of the key-binding / controls configuration menu, comparing all 20 editable bindings against the live application bindings and prompting with a confirmation dialog if unsaved changes exist.
 * 
 * Parameters and key class layout:
 * - nUnused (int): unused callback parameter (callee cleans 8 bytes via ret 0x8).
 * - pEventSource (void*): event source trigger; proceeds only if pEventSource equals (void*)1 or &g_nCancelButtonTag (0x75b528).
 * - CPanelControlDisplay: CKeyBindingSet m_pendingBindings at +0x2D80.
 * - CAppManager (g_pAppManager): CGuiManager* m_pGuiManager at +0xB4 (with m_bInGameMode at +0x88) and CKeyBindingSet m_activeBindings at +0x604.
 * - CConfirmDialogPanel (panel ID 7): CGuiButton m_okButton at +0x2C4, CGuiLabel m_okLabel at +0x550, CGuiButton m_cancelButton at +0x588, and CGuiLabel m_cancelLabel at +0x814.
 * 
 * Algorithm & side effects:
 * 1. Takes the address of g_pAppManager->m_activeBindings and guards on pEventSource.
 * 2. Iterates i from 0 to 19, comparing pGlobalBindings->GetBinding(i) against m_pendingBindings.GetBinding(i).
 * 3. On the first mismatch, opens dialog panel 7 via ShowPanel(7, 0), retrieves it via GetPanel(7) (asserting at .\cpanelcontroldisplay.cpp line 0xC2A if null), sets prompt strref 0x1A1EF, button labels 0x8980 and 0x8981, and registers OnConfirmSaveBindings and OnCancelSaveBindings on events 5 and 0x29 for both buttons, then returns.
 * 4. If no bindings changed, closes panel 0x6B and, when not in-game (m_bInGameMode == 0), tail-calls ShowPanel(0xD, 0) to return to the parent options screen.
 * 
 * Compiler codegen details:
 * - Caching CKeyBindingSet* pGlobalBindings = &g_pAppManager->m_activeBindings before the event guard reproduces the single push ecx stack slot, exact loop register allocation (ebx/esi/ebp/edi), and tail-call jmp ShowPanel(0xD, 0) on MSVC 7.1 /O2.
 */

class CErrorLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, int nFlag);
};

class CAppGlobals {
public:
    uint32_t m_pad00[2];
    CErrorLogger* m_pLogger; // +0x08
};

extern CAppGlobals* g_pAppGlobals;

class CKeyBindingSet {
public:
    int GetBinding(int nIndex);
};

class CGuiButton {
public:
    void RegisterCallback(int nEventType, void* pTarget, void* pCallback);
};

class CGuiLabel {
public:
    void SetStrRef(int nStrRef);
};

class CConfirmDialogPanel {
public:
    uint32_t m_pad00[0x2C4 / 4];
    CGuiButton m_okButton;      // +0x2C4
    uint32_t m_pad2C8[(0x550 - 0x2C8) / 4];
    CGuiLabel m_okLabel;        // +0x550
    uint32_t m_pad554[(0x588 - 0x554) / 4];
    CGuiButton m_cancelButton;  // +0x588
    uint32_t m_pad58C[(0x814 - 0x58C) / 4];
    CGuiLabel m_cancelLabel;    // +0x814

    void SetMessageStrRef(int nStrRef);
};

class CGuiManager {
public:
    uint32_t m_pad00[0x88 / 4];
    int m_bInGameMode; // +0x88

    void ClosePanel(int nPanelId);
    void ShowPanel(int nPanelId, int bFlag);
    CConfirmDialogPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    uint32_t m_pad00[0xB4 / 4];
    CGuiManager* m_pGuiManager; // +0xB4
    uint32_t m_padB8[(0x604 - 0xB8) / 4];
    CKeyBindingSet m_activeBindings; // +0x604
};

extern CAppManager* g_pAppManager;
extern uint32_t g_nCancelButtonTag;

extern "C" void OnConfirmSaveBindings();
extern "C" void OnCancelSaveBindings();

class CPanelControlDisplay {
public:
    uint32_t m_pad00[0x2D80 / 4];
    CKeyBindingSet m_pendingBindings; // +0x2D80

    void OnBackAction(int nUnused, void* pEventSource);
};

void CPanelControlDisplay::OnBackAction(int nUnused, void* pEventSource)
{
    (void)nUnused;
    CKeyBindingSet* pGlobalBindings = &g_pAppManager->m_activeBindings;
    if (pEventSource != (void*)1 && pEventSource != &g_nCancelButtonTag) {
        return;
    }

    for (int i = 0; i < 20; ++i) {
        if (pGlobalBindings->GetBinding(i) != m_pendingBindings.GetBinding(i)) {
            g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
            CConfirmDialogPanel* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
            if (pDialog == 0) {
                g_pAppGlobals->m_pLogger->ReportAssertion(0xC2A, ".\\cpanelcontroldisplay.cpp", 0);
            }
            pDialog->SetMessageStrRef(0x1A1EF);
            pDialog->m_okLabel.SetStrRef(0x8980);
            pDialog->m_cancelLabel.SetStrRef(0x8981);
            pDialog->m_okButton.RegisterCallback(5, this, (void*)OnConfirmSaveBindings);
            pDialog->m_cancelButton.RegisterCallback(5, this, (void*)OnCancelSaveBindings);
            pDialog->m_okButton.RegisterCallback(0x29, this, (void*)OnConfirmSaveBindings);
            pDialog->m_cancelButton.RegisterCallback(0x29, this, (void*)OnCancelSaveBindings);
            return;
        }
    }

    g_pAppManager->m_pGuiManager->ClosePanel(0x6B);
    if (g_pAppManager->m_pGuiManager->m_bInGameMode == 0) {
        g_pAppManager->m_pGuiManager->ShowPanel(0xD, 0);
    }
}
