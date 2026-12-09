// Function: je_crt_00556020
// Address:  0x00556020 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:19:47.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556020
/*
 * Notes:
 * CGuiSettingsSubScreen::OnControlFocus updates the help bar text for a five-control settings sub-screen when focus changes by mapping the focused embedded control address to its dialog StrRef and refreshing the help panel.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`): `CGuiSettingsSubScreen*` containing `CGuiHelpProvider* m_pHelpProvider` at `+0x28` and five contiguous `0x2C4`-byte `CGuiControl` members at offsets `+0xD4` (`m_ctrlEntry0`), `+0x398` (`m_ctrlEntry1`), `+0x65C` (`m_ctrlEntry2`), `+0x920` (`m_ctrlEntry3`), and `+0xBE4` (`m_ctrlEntry4`).
 * - `pControl` (`[esp+0x4]`): pointer to the newly focused `CGuiControl`.
 * - `nFocusParam` (`[esp+0x8]`): unused callback parameter from the standard GUI focus notification signature.
 * - `CGuiHelpProvider` exposes virtual `SetHelpStrRef(int nStrRef)` at vtable slot 0 (`+0x0`), returning a `CGuiHelpPanel*` whose `RefreshHelpDisplay()` method (`0x560520`) commits the updated tooltip text.
 * 
 * Algorithm and Side Effects:
 * 1. Tests `pControl` in order against `&m_ctrlEntry0` through `&m_ctrlEntry4` using pointer equality.
 * 2. Calls `m_pHelpProvider->SetHelpStrRef(strRef)->RefreshHelpDisplay()` with StrRef `0x1FC4C`, `0x1FC27`, `0x1FC4A`, `0x15A2A`, `0x1FC4D`, or fallback `0x1FC4B` for any other control.
 * 
 * Edge Cases and Compiler Details:
 * - Structurally identical twin of `CGuiOptionsScreen::OnControlFocus` (`0x534490`): zero stack frame, no callee-saved registers, hoisted `m_pHelpProvider` load before the final branch, and six inline `ret 0x8` epilogues.
 */

struct CGuiControl {
    unsigned char m_pad00[0x2c4];
};

struct CGuiHelpPanel {
    void RefreshHelpDisplay();
};

struct CGuiHelpProvider {
    virtual CGuiHelpPanel* SetHelpStrRef(int nStrRef);
};

class CGuiSettingsSubScreen {
public:
    unsigned char m_pad00[0x28];
    CGuiHelpProvider* m_pHelpProvider;
    unsigned char m_pad2c[0xa8];
    CGuiControl m_ctrlEntry0;
    CGuiControl m_ctrlEntry1;
    CGuiControl m_ctrlEntry2;
    CGuiControl m_ctrlEntry3;
    CGuiControl m_ctrlEntry4;

    void OnControlFocus(CGuiControl* pControl, int nFocusParam);
};

void CGuiSettingsSubScreen::OnControlFocus(CGuiControl* pControl, int nFocusParam) {
    if (pControl == &m_ctrlEntry0) {
        m_pHelpProvider->SetHelpStrRef(0x1fc4c)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlEntry1) {
        m_pHelpProvider->SetHelpStrRef(0x1fc27)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlEntry2) {
        m_pHelpProvider->SetHelpStrRef(0x1fc4a)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlEntry3) {
        m_pHelpProvider->SetHelpStrRef(0x15a2a)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlEntry4) {
        m_pHelpProvider->SetHelpStrRef(0x1fc4d)->RefreshHelpDisplay();
    } else {
        m_pHelpProvider->SetHelpStrRef(0x1fc4b)->RefreshHelpDisplay();
    }
}
