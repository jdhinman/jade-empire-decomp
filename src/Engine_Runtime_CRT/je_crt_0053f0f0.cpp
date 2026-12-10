// Function: je_crt_0053f0f0
// Address:  0x0053f0f0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:40:10.820Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f0f0
/*
 * Notes:
 * CGuiMenuButtonHandler::OnReturnToMainMenu is a GUI button callback (taking two unused event/user-data parameters, ret 0x8) that transitions the Jade Empire user interface back to the main menu screen state.
 * 
 * First, it dereferences g_pAppManager->m_pGuiManager (offset +0xB4) to call ActivateScreen(70) (0x46), then queries GetSubPanel(5) twice on the GUI manager to call ResetState() and RefreshDisplay() on that sub-panel. Next, it accesses its owning panel host pointer m_pHost (offset +0x28 on CGuiMenuButtonHandler), invokes SetModalActive(1), and calls the virtual method GetGuiManager() (vtable offset +0x00) on m_pHost to dispatch ActivateScreen(7) on the returned GUI manager.
 * 
 * Under MSVC 7.1 /O2, reloading g_pAppManager across non-inlined calls produces the exact eax/ecx/edx scratch-register rotation, and evaluating m_pHost->GetGuiManager()->ActivateScreen(7) pushes the constant 7 before the virtual call to vtable[0], matching all 29 instructions with zero stack delta.
 */

class CGuiSubPanel {
public:
    void ResetState();
    void RefreshDisplay();
};

class CGuiManager {
public:
    void ActivateScreen(int nScreenId);
    CGuiSubPanel* GetSubPanel(int nIndex);
};

class CGuiPanelHost {
public:
    virtual CGuiManager* GetGuiManager();
    void SetModalActive(int bActive);
};

class CAppManager {
public:
    int m_nPad0[45];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CGuiMenuButtonHandler {
public:
    int m_nPad0[10];
    CGuiPanelHost* m_pHost;

    void OnReturnToMainMenu(int nEventId, int nUserData);
};

void CGuiMenuButtonHandler::OnReturnToMainMenu(int nEventId, int nUserData) {
    g_pAppManager->m_pGuiManager->ActivateScreen(70);
    g_pAppManager->m_pGuiManager->GetSubPanel(5)->ResetState();
    g_pAppManager->m_pGuiManager->GetSubPanel(5)->RefreshDisplay();
    m_pHost->SetModalActive(1);
    m_pHost->GetGuiManager()->ActivateScreen(7);
}
