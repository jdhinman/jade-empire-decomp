// Function: je_crt_0052f710
// Address:  0x0052f710 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:21:44.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052f710
/*
 * Notes:
 * CGuiOptionsScreen::OnControlFocus updates the options screen's context help overlay whenever one of its five primary navigation buttons receives focus.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiOptionsScreen`, storing `CGuiScreenManager* m_pScreenManager` at `+0x28` (whose vtable slot 0 returns `CGuiHelpOverlay*`).
 * - Five embedded `0x2c4`-byte `CGuiButtonControl` subobjects sit at `+0x6a4` (`m_BtnAudio`), `+0xc2c` (`m_BtnGameplay`), `+0xef0` (`m_BtnControls`), `+0x11b4` (`m_BtnGraphics`), and `+0x1478` (`m_BtnBack`).
 * - Stack arguments (`__thiscall`, `ret 0x8`): `CGuiButtonControl* pControl`, `int nEventType` (unused).
 * 
 * Algorithm & Side Effects:
 * - Performs an `if / else if` identity chain comparing `pControl` against the addresses of the five embedded buttons in the order: `&m_BtnBack` -> StrRef `0x1fc0b`, `&m_BtnAudio` -> `0x1fc4e`, `&m_BtnGraphics` -> `0x1fcdd`, `&m_BtnGameplay` -> `0x1fcde`, and `&m_BtnControls` -> `0x1fcdf`.
 * - On match, queries `m_pScreenManager->GetHelpOverlay()` and calls `SetTooltipStrRef` with the corresponding dialog.tlk StrRef constant. Unrecognized control pointers are ignored.
 * 
 * Compiler Codegen:
 * - Straight-line 0-frame dispatch with `lea edx, [ecx+offset]; cmp eax, edx; jne`. MSVC evaluates the constant StrRef push prior to the virtual `GetHelpOverlay()` call and emits per-branch `ret 0x8` epilogues.
 */

#include "je_common.h"

class CGuiHelpOverlay {
public:
    void SetTooltipStrRef(int nStrRef);
};

class CGuiScreenManager {
public:
    virtual CGuiHelpOverlay* GetHelpOverlay();
};

class CGuiButtonControl {
public:
    unsigned char m_aData[0x2c4];
};

class CGuiOptionsScreen {
public:
    void OnControlFocus(CGuiButtonControl* pControl, int nEventType);

    unsigned char m_padA[0x28];
    CGuiScreenManager* m_pScreenManager;
    unsigned char m_padB[0x678];
    CGuiButtonControl m_BtnAudio;
    unsigned char m_padC[0x2c4];
    CGuiButtonControl m_BtnGameplay;
    CGuiButtonControl m_BtnControls;
    CGuiButtonControl m_BtnGraphics;
    CGuiButtonControl m_BtnBack;
};

void CGuiOptionsScreen::OnControlFocus(CGuiButtonControl* pControl, int nEventType) {
    if (pControl == &m_BtnBack) {
        m_pScreenManager->GetHelpOverlay()->SetTooltipStrRef(0x1fc0b);
    } else if (pControl == &m_BtnAudio) {
        m_pScreenManager->GetHelpOverlay()->SetTooltipStrRef(0x1fc4e);
    } else if (pControl == &m_BtnGraphics) {
        m_pScreenManager->GetHelpOverlay()->SetTooltipStrRef(0x1fcdd);
    } else if (pControl == &m_BtnGameplay) {
        m_pScreenManager->GetHelpOverlay()->SetTooltipStrRef(0x1fcde);
    } else if (pControl == &m_BtnControls) {
        m_pScreenManager->GetHelpOverlay()->SetTooltipStrRef(0x1fcdf);
    }
}
