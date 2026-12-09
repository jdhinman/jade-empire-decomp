// Function: je_ui_005342b0
// Address:  0x005342b0 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:34:04.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005342b0
/*
 * Notes:
 * CGuiModalPopupScreen::HandleInput processes controller/keyboard input for a modal popup dialog, translating scroll events to an embedded scroll control, handling confirm-to-dismiss with an optional script callback, and conditionally blocking cancel input.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiModalPopupScreen` (derived from `CGuiBaseScreen`), embedding `CGuiScrollControl m_ScrollControl` at `+0xa00` (virtual `OnInput(int, int)` at vtable `+0x18`, slot 6), `SModalDialogConfig* m_pDialogConfig` at `+0x323c` (`unsigned char m_bAllowCancel` at `+0x3c`), `int m_bDismissOnConfirm` at `+0x3240`, and `CExoString m_sDismissScript` at `+0x3244`.
 * - Global `g_pClientApp` exposes `CVirtualMachine*` at `+0x9c` and `CGuiPanelSystem*` at `+0xb4`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `int nInputCode`, `int bPressed`.
 * 
 * Algorithm & Side Effects:
 * - When `bPressed != 0`, switches on `nInputCode`: maps `0xe` -> `m_ScrollControl.OnInput(0xd, bPressed)` and `0x1a` -> `m_ScrollControl.OnInput(0x19, bPressed)`.
 * - If `m_bDismissOnConfirm != 0`, `bPressed != 0`, and `nInputCode` is `6` or `7`: runs `m_sDismissScript` via `CVirtualMachine::RunScript(&m_sDismissScript, -1, 0)` when non-empty, then closes panel `0x37`.
 * - Delegates to `CGuiBaseScreen::OnInput(nInputCode, bPressed)` unless `m_pDialogConfig->m_bAllowCancel == 0` and `nInputCode == 0xb`.
 * 
 * Compiler Codegen:
 * - Using `switch (nInputCode)` reproduces MSVC 7.1's `cmp 0xe; je; cmp 0x1a; jne` branch layout (`60/60`).
 */

#include "je_common.h"

class CVirtualMachine {
public:
    void RunScript(CExoString* pScriptName, int nObjectId, int bValidObject);
};

class CGuiPanelSystem {
public:
    void ClosePanel(int nPanelId);
};

class CClientApp {
public:
    unsigned char m_padA[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padB[0x14];
    CGuiPanelSystem* m_pPanelSystem;
};

extern CClientApp* g_pClientApp;

class CGuiScrollControl {
public:
    virtual ~CGuiScrollControl();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void OnFocus();
    virtual void OnInput(int nInputCode, int bPressed);
};

struct SModalDialogConfig {
    unsigned char m_pad[0x3c];
    unsigned char m_bAllowCancel;
};

class CGuiBaseScreen {
public:
    void OnInput(int nInputCode, int bPressed);
};

class CGuiModalPopupScreen : public CGuiBaseScreen {
public:
    void HandleInput(int nInputCode, int bPressed);

    unsigned char m_padA[0xa00];
    CGuiScrollControl m_ScrollControl;
    unsigned char m_padB[0x2838];
    SModalDialogConfig* m_pDialogConfig;
    int m_bDismissOnConfirm;
    CExoString m_sDismissScript;
};

void CGuiModalPopupScreen::HandleInput(int nInputCode, int bPressed) {
    if (bPressed != 0) {
        switch (nInputCode) {
        case 0xe:
            m_ScrollControl.OnInput(0xd, bPressed);
            break;
        case 0x1a:
            m_ScrollControl.OnInput(0x19, bPressed);
            break;
        }
    }

    if (m_bDismissOnConfirm != 0 && bPressed != 0 && nInputCode >= 6 && nInputCode <= 7) {
        if (m_sDismissScript.m_sString != 0 && m_sDismissScript.m_sString[0] != '\0') {
            g_pClientApp->m_pVirtualMachine->RunScript(&m_sDismissScript, -1, 0);
        }
        g_pClientApp->m_pPanelSystem->ClosePanel(0x37);
    }

    if (m_pDialogConfig->m_bAllowCancel != 0 || nInputCode != 0xb) {
        CGuiBaseScreen::OnInput(nInputCode, bPressed);
    }
}
