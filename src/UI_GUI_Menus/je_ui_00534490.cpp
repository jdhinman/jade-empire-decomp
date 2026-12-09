// Function: je_ui_00534490
// Address:  0x00534490 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:19:32.022Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534490
/*
 * Notes:
 * CGuiOptionsScreen::OnControlFocus updates the screen's help bar text when focus moves to one of the embedded option controls by dispatching the matching dialog StrRef to the help provider and refreshing the help panel display.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`): `CGuiOptionsScreen*` containing `CGuiHelpProvider* m_pHelpProvider` at `+0x28` and five embedded `0x2C4`-byte `CGuiControl` members at offsets `+0xD4` (`m_ctrlDefault`), `+0x3250` (`m_ctrlOptionA`), `+0x3514` (`m_ctrlOptionB`), `+0x37D8` (`m_ctrlOptionC`), and `+0x3A9C` (`m_ctrlOptionD`).
 * - `pControl` (`[esp+0x4]`): pointer to the newly focused `CGuiControl`.
 * - `nFocusParam` (`[esp+0x8]`): unused callback parameter from the GUI focus event signature.
 * - `CGuiHelpProvider` exposes virtual `SetHelpStrRef(int nStrRef)` at vtable slot 0 (`+0x0`), returning a `CGuiHelpPanel*` updated via `RefreshHelpDisplay()` (`0x560520`).
 * 
 * Algorithm and Side Effects:
 * 1. Compares `pControl` sequentially against `&m_ctrlOptionA`, `&m_ctrlOptionB`, `&m_ctrlOptionC`, `&m_ctrlOptionD`, and `&m_ctrlDefault`.
 * 2. Selects the corresponding StrRef (`0x1FC57`, `0x1FC58`, `0x19DC3`, `0x15A2A`, `0x1FC59`, or fallback `0x1FC5A`), invokes `m_pHelpProvider->SetHelpStrRef(strRef)->RefreshHelpDisplay()`, and returns.
 * 
 * Edge Cases and Compiler Details:
 * - Zero-frame leaf-like function with no callee-saved register spills; MSVC 7.1 hoists `mov ecx, DWORD PTR [ecx+0x28]` into the final `jne` pair before the `0x1FC59`/`0x1FC5A` branches and tail-duplicates `ret 0x8` across all six arms.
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

class CGuiOptionsScreen {
public:
    unsigned char m_pad00[0x28];
    CGuiHelpProvider* m_pHelpProvider;
    unsigned char m_pad2c[0xa8];
    CGuiControl m_ctrlDefault;
    unsigned char m_pad398[0x2eb8];
    CGuiControl m_ctrlOptionA;
    CGuiControl m_ctrlOptionB;
    CGuiControl m_ctrlOptionC;
    CGuiControl m_ctrlOptionD;

    void OnControlFocus(CGuiControl* pControl, int nFocusParam);
};

void CGuiOptionsScreen::OnControlFocus(CGuiControl* pControl, int nFocusParam) {
    if (pControl == &m_ctrlOptionA) {
        m_pHelpProvider->SetHelpStrRef(0x1fc57)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlOptionB) {
        m_pHelpProvider->SetHelpStrRef(0x1fc58)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlOptionC) {
        m_pHelpProvider->SetHelpStrRef(0x19dc3)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlOptionD) {
        m_pHelpProvider->SetHelpStrRef(0x15a2a)->RefreshHelpDisplay();
    } else if (pControl == &m_ctrlDefault) {
        m_pHelpProvider->SetHelpStrRef(0x1fc59)->RefreshHelpDisplay();
    } else {
        m_pHelpProvider->SetHelpStrRef(0x1fc5a)->RefreshHelpDisplay();
    }
}
