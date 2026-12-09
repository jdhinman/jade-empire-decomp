// Function: je_crt_0058e950
// Address:  0x0058e950 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:56:08.808Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058e950
/*
 * Notes:
 * Member function CGuiModeTogglePanel::OnToggleMode(void* pSender, void* pEvent) in the GUI panel subsystem (0x0058e950, 199 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Event callback toggling a two-state panel between mode 0 and mode 1. Returns immediately unless pEvent equals (void*)1 or the global confirmation event sentinel (0x0075b528).
 * Dispatches on this->m_nCurrentMode (offset 0xD4):
 * - Case 0: calls SetSectionVisible(1, 1, m_nModeParam) (0x0058e0e0, reading m_nModeParam at offset 0x24A4), calls UpdateModeControls(0, 1) (0x0058e6e0), sets m_nCurrentMode = 1, updates the toggle button label at offset 0x16AC to StrRef 0x1FC05 via SetLabelStrRef (0x005292f0), and updates the host prompt label retrieved via virtual slot 0 of this->m_pHost (offset 0x28) to StrRef 0x1FBFB via SetStrRef (0x00560520).
 * - Case 1: performs the inverse transition—SetSectionVisible(0, 1, m_nModeParam), UpdateModeControls(1, 1), sets m_nCurrentMode = 0, updates the toggle button label to StrRef 0x1FC06, and sets the host prompt label to StrRef 0x1FBFA.
 * Any other value of m_nCurrentMode falls through without action.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 lowers the two-case switch to sub eax, 0 / je case0 / sub eax, 1 / jne exit, placing case 1 inline with its own duplicated pop esi; ret 8 epilogue ahead of case 0.
 */

extern int g_ConfirmEventSentinel;

class CGuiLabel {
public:
    void SetStrRef(int nStrRef);
};

class CGuiButtonControl {
public:
    void SetLabelStrRef(int nStrRef);
};

class CGuiPanelHost {
public:
    virtual CGuiLabel* GetPromptLabel();
};

class CGuiModeTogglePanel {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelHost* m_pHost;
    unsigned char m_pad2C[0xa8];
    int m_nCurrentMode;
    unsigned char m_padD8[0x15d4];
    CGuiButtonControl m_ToggleButton;
    unsigned char m_pad16AD[0xdf7];
    int m_nModeParam;

    void SetSectionVisible(int bVisible, int bImmediate, int nParam);
    void UpdateModeControls(int nMode, int bRefresh);
    void OnToggleMode(void* pSender, void* pEvent);
};

void CGuiModeTogglePanel::OnToggleMode(void* pSender, void* pEvent) {
    if (pEvent != (void*)1 && pEvent != (void*)&g_ConfirmEventSentinel) {
        return;
    }

    switch (m_nCurrentMode) {
        case 0:
            SetSectionVisible(1, 1, m_nModeParam);
            UpdateModeControls(0, 1);
            m_nCurrentMode = 1;
            m_ToggleButton.SetLabelStrRef(0x1fc05);
            m_pHost->GetPromptLabel()->SetStrRef(0x1fbfb);
            break;

        case 1:
            SetSectionVisible(0, 1, m_nModeParam);
            UpdateModeControls(1, 1);
            m_nCurrentMode = 0;
            m_ToggleButton.SetLabelStrRef(0x1fc06);
            m_pHost->GetPromptLabel()->SetStrRef(0x1fbfa);
            break;
    }
}
