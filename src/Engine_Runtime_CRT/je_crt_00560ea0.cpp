// Function: je_crt_00560ea0
// Address:  0x00560ea0 (286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:02:32.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560ea0
/*
 * Notes:
 * CGuiOptionsPanel::OnControlFocus (0x00560EA0, 286 bytes, Engine_Runtime_CRT.cpp) handles focus changes across six option controls in the Jade Empire options screen, updating both the panel description label and the owner screen's contextual help hint.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiOptionsPanel*, ecx -> esi): options menu panel object.
 *   - +0x0028 m_pOwner (CGuiOwner*): owner interface whose vtable slot +0x00 returns CGuiScreenState* (+0x8C CGuiSubState* -> +0x1A8 CHelpWidget*, SetHelpStrRef at 0x005523D0; SetContextHint at 0x00560520).
 *   - +0x0AE0 m_ctrlOption0, +0x0CD0 m_ctrlOption1, +0x0EC0 m_ctrlOption2: three radio/toggle controls sharing help StrRef 0x1FC20 with description StrRefs 0x17FC, 0x17FD, and 0x17FE.
 *   - +0x44C8 m_descLabel (CGuiDescLabel): panel description text widget updated via 0x005292F0.
 *   - +0x4500 m_ctrlSlider, +0x460C m_fSliderValue (float): slider control whose context hint switches between 0x1FC21 (< 1.0f) and 0x1FC22 (>= 1.0f).
 *   - +0x47C4 m_ctrlOption4 (desc 0x18D5, hint 0x1FC23), +0x4A88 m_ctrlOption5 (desc 0x1FC24, hint 0x1FC25).
 *   - +0x4D80 m_pFocusedControl (void*): stores the newly focused control pointer.
 * - pControl (void*, [esp+4] -> edi): newly focused child control address.
 * - nUnused (int32_t, [esp+8]): unused GUI event payload.
 * 
 * Algorithm & Side Effects:
 * 1. Matches pControl against each embedded child control address in an if/else-if chain, setting the corresponding description label StrRef and either the substate help widget or screen-state context hint.
 * 2. Stores pControl into m_pFocusedControl and calls the three display-refresh helpers (0x0055CFB0, 0x0055D110, 0x0055D270).
 * 
 * Codegen Details:
 * - MSVC 7.1 tail-merges the identical m_descLabel + CHelpWidget sequences for the first three controls and the trailing GetScreenState()->SetContextHint calls for the slider and last two controls, while `m_fSliderValue < 1.0f` emits `fcomp 1.0f; fnstsw ax; test ah, 5; jp`.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CHelpWidget {
public:
    void SetHelpStrRef(int32_t nStrRef);
};

class CGuiSubState {
public:
    unsigned char m_pad00[0x1A8];
    CHelpWidget* m_pHelpWidget;
};

class CGuiScreenState {
public:
    unsigned char m_pad00[0x8C];
    CGuiSubState* m_pSubState;

    void SetContextHint(int32_t nStrRef);
};

class CGuiOwner {
public:
    virtual CGuiScreenState* GetScreenState();
};

class CGuiDescLabel {
public:
    void SetTextByStrRef(int32_t nStrRef);
};

class CGuiOptionsPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;
    unsigned char m_pad2C[0xAB4];
    int32_t m_ctrlOption0;
    unsigned char m_padAE4[0x1EC];
    int32_t m_ctrlOption1;
    unsigned char m_padCD4[0x1EC];
    int32_t m_ctrlOption2;
    unsigned char m_padEC4[0x3604];
    CGuiDescLabel m_descLabel;
    unsigned char m_pad44CC[0x34];
    int32_t m_ctrlSlider;
    unsigned char m_pad4504[0x108];
    float m_fSliderValue;
    unsigned char m_pad4610[0x1B4];
    int32_t m_ctrlOption4;
    unsigned char m_pad47C8[0x2C0];
    int32_t m_ctrlOption5;
    unsigned char m_pad4A8C[0x2F4];
    void* m_pFocusedControl;

    void UpdatePrimaryDisplay();
    void UpdateSecondaryDisplay();
    void UpdateTertiaryDisplay();
    void OnControlFocus(void* pControl, int32_t nUnused);
};

void CGuiOptionsPanel::OnControlFocus(void* pControl, int32_t nUnused) {
    if (pControl == &m_ctrlOption0) {
        m_descLabel.SetTextByStrRef(0x17FC);
        CHelpWidget* pHelp = m_pOwner->GetScreenState()->m_pSubState->m_pHelpWidget;
        if (pHelp) {
            pHelp->SetHelpStrRef(0x1FC20);
        }
    } else if (pControl == &m_ctrlOption1) {
        m_descLabel.SetTextByStrRef(0x17FD);
        CHelpWidget* pHelp = m_pOwner->GetScreenState()->m_pSubState->m_pHelpWidget;
        if (pHelp) {
            pHelp->SetHelpStrRef(0x1FC20);
        }
    } else if (pControl == &m_ctrlOption2) {
        m_descLabel.SetTextByStrRef(0x17FE);
        CHelpWidget* pHelp = m_pOwner->GetScreenState()->m_pSubState->m_pHelpWidget;
        if (pHelp) {
            pHelp->SetHelpStrRef(0x1FC20);
        }
    } else if (pControl == &m_ctrlSlider) {
        m_descLabel.SetTextByStrRef(0x17FF);
        if (m_fSliderValue < 1.0f) {
            m_pOwner->GetScreenState()->SetContextHint(0x1FC21);
        } else {
            m_pOwner->GetScreenState()->SetContextHint(0x1FC22);
        }
    } else if (pControl == &m_ctrlOption4) {
        m_descLabel.SetTextByStrRef(0x18D5);
        m_pOwner->GetScreenState()->SetContextHint(0x1FC23);
    } else if (pControl == &m_ctrlOption5) {
        m_descLabel.SetTextByStrRef(0x1FC24);
        m_pOwner->GetScreenState()->SetContextHint(0x1FC25);
    }

    m_pFocusedControl = pControl;
    UpdatePrimaryDisplay();
    UpdateSecondaryDisplay();
    UpdateTertiaryDisplay();
}
