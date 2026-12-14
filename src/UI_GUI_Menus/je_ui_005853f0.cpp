// Function: je_ui_005853f0
// Address:  0x005853f0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:55.862Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005853f0
/*
 * Notes:
 * Subsystem & Role:
 * Options menu apply callback CPanelOptions::OnConfirmApply in UI_GUI_Menus.cpp. Commits the pending options changes via ApplyCurrentSettings() (0x005852C0) and then closes modal panel ID 7 through g_pAppManager->m_pPanelSystem (+0xB4).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelOptions* panel instance.
 * - pSender, nEvent: Unused UI callback parameters (8 bytes cleaned via ret 0x8).
 * - g_pAppManager->m_pPanelSystem (+0xB4): CUIPanelSystem* receiving ClosePanel(7) (0x005613A0).
 * 
 * Algorithm & Side Effects:
 * 1. Calls ApplyCurrentSettings() on this.
 * 2. Loads g_pAppManager->m_pPanelSystem into ECX, calls ClosePanel(7), and returns via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * Matches all 6 instructions of the MSVC 7.1 /O2 zero-frame UI callback cleanly.
 */

class CUIPanelSystem {
public:
    void ClosePanel(int nPanelId);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CUIPanelSystem* m_pPanelSystem;
};

extern CAppManager* g_pAppManager;

class CPanelOptions {
public:
    void ApplyCurrentSettings();
    void OnConfirmApply(void* pSender, int nEvent);
};

void CPanelOptions::OnConfirmApply(void* pSender, int nEvent) {
    ApplyCurrentSettings();
    g_pAppManager->m_pPanelSystem->ClosePanel(7);
}
