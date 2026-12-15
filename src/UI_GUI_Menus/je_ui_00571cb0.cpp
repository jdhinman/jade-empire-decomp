// Function: je_ui_00571cb0
// Address:  0x00571cb0 (448 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:39:50.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571cb0
/*
 * Notes:
 * Role & Subsystem:
 * Options menu exit/confirmation handler (`CPanelOptions::OnExitOptions`) in Jade Empire: Special Edition's GUI subsystem (`UI_GUI_Menus.cpp`, originally `.\cpaneloptions.cpp`, VA 0x00571cb0, 448 bytes). Checks whether any restart-requiring graphics/display options were modified before leaving the options panel; if so, opens a confirmation dialog, otherwise closes the options panel and triggers the transition fade.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, saved in `ebx`): `CPanelOptions` instance with:
 *   - `+0x28`: `CGuiOwner* m_pOwner` (vtable slot 0 returns the owning `CGuiManager*`).
 *   - `+0xef0`: `COptionControlList m_aControls` (`GetItem` at VA 0x00521bd0; item vtable slot 17 `+0x44` returns widget with `m_nOptionId` at `+0x1c4`).
 *   - `+0x143c`: `COptionSpinnerList m_aSpinners` (`GetItem` at VA 0x00521bd0; item holds `m_nSelectedValue` at `+0x4c`).
 *   - `+0x192c`: `int m_nOptionCount` — number of active option rows.
 *   - `+0x1d70`: `int m_bAllowHighPreset` — gate checked when option `0x9b` selects value `3`.
 * - `g_pAppManager` (VA 0x0076c924): `+0xb4` = `CGuiManager*` (`m_bModalActive` at `+0x88`), `+0xb8` = `CGameSettings*` (`+0xb0`, `+0xb4`, `+0xb8` hold saved values for option IDs `0x9b`, `0x9c`, `0xa4`).
 * - `g_pAssertSystem` (VA 0x0076c588): `+0x08` = `CAssertHandler*` (`ReportAssertion` at VA 0x006531f0, line `0xe1c` in `.\cpaneloptions.cpp`).
 * 
 * Algorithm & Side Effects:
 * 1. Iterates `0 <= i < m_nOptionCount`, reading each spinner's selected value and its corresponding widget's option ID.
 * 2. Switches on option ID (`0x9b`, `0x9c`, `0xa4`), comparing against `CGameSettings` fields (`+0xb0`, `+0xb4`, `+0xb8`). For `0x9b`, selecting value `3` only marks `bNeedsConfirm = 1` when `m_bAllowHighPreset != 0`.
 * 3. If `bNeedsConfirm` is set: shows dialog panel `7` (`ShowPanel(7, 0)`), retrieves it (`GetPanel(7)`), asserts non-null, sets message StrRef `0x1fcb7` (`130231`), sets button StrRefs `0x8980` / `0x8981` at offsets `+0x550` / `+0x814`, and registers callback VA 0x0056f9e0 on dispatcher `+0x2c4` for event IDs `5` and `0x29`.
 * 4. Otherwise: hides panel `0xb`, shows panel `8` if `m_bModalActive == 0`, retrieves panel `0x6a` from `m_pOwner->GetGuiManager()`, and starts a fade on `+0x80` with `(1.0f, 0.0f, 0.05f, 0.5f, 0, 1)`.
 * 
 * Compiler Codegen Details:
 * Storing `pSpinner` and `pControl` in local pointers aligns callee-saved register coloring (`i` in `esi`, `nValue` in `edi`, `pDialog` reusing `esi` without extra epilogue pops), and splitting `pOwnerGui = m_pOwner->GetGuiManager()` prevents MSVC 7.1 `/O2 /G7` from hoisting `push 0x6a` before `call DWORD PTR [eax]`.
 */

#include "je_common.h"

class CPanelOptions;

extern void __cdecl OnConfirmGraphicsCallback(void* pContext);

struct COptionSpinnerItem {
    unsigned char m_pad00[0x4c];
    int m_nSelectedValue;
};

class COptionSpinnerList {
public:
    unsigned char m_pad00[0x10];
    COptionSpinnerItem* GetItem(int nIndex);
};

struct COptionWidget {
    unsigned char m_pad00[0x1c4];
    int m_nOptionId;
};

class COptionControl {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual COptionWidget* GetWidget() = 0;
};

class COptionControlList {
public:
    unsigned char m_pad00[0x10];
    COptionControl* GetItem(int nIndex);
};

class CGuiEventDispatcher {
public:
    unsigned char m_pad00[0x28c];
    void RegisterCallback(int nEventId, void* pTarget, void (__cdecl *pfnCallback)(void*));
};

class CGuiButton {
public:
    unsigned char m_pad00[0x2c4];
    void SetTextStrRef(int nStrRef);
};

class CGuiFadeController {
public:
    void StartFade(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, int nMode, int bActive);
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x80];
    CGuiFadeController m_fadeController;
    unsigned char m_pad81[0x243];
    CGuiEventDispatcher m_eventDispatcher;
    CGuiButton m_btnYes;
    CGuiButton m_btnNo;

    void SetMessageStrRef(int nStrRef);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x88];
    int m_bModalActive;

    void ShowPanel(int nPanelId, int bParam);
    void HidePanel(int nPanelId);
    CGuiPanel* GetPanel(int nPanelId);
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager() = 0;
};

struct CGameSettings {
    unsigned char m_pad00[0xb0];
    int m_nResolutionMode;
    int m_nTextureQuality;
    int m_nAntiAliasMode;
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
    CGameSettings* m_pSettings;
};

class CAssertHandler {
public:
    void ReportAssertion(int nLine, const char* szFile, int nUnused);
};

struct CAssertSystem {
    unsigned char m_pad00[0x08];
    CAssertHandler* m_pHandler;
};

extern CAppManager* g_pAppManager;
extern CAssertSystem* g_pAssertSystem;

class CPanelOptions {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;
    unsigned char m_pad2C[0xec4];
    COptionControlList m_aControls;
    unsigned char m_padF00[0x53c];
    COptionSpinnerList m_aSpinners;
    unsigned char m_pad144C[0x4e0];
    int m_nOptionCount;
    unsigned char m_pad1930[0x440];
    int m_bAllowHighPreset;

    void OnExitOptions();
};

void CPanelOptions::OnExitOptions() {
    int bNeedsConfirm = 0;

    for (int i = 0; i < m_nOptionCount; ++i) {
        COptionSpinnerItem* pSpinner = m_aSpinners.GetItem(i);
        int nValue = pSpinner->m_nSelectedValue;
        COptionControl* pControl = m_aControls.GetItem(i);
        int nOptionId = pControl->GetWidget()->m_nOptionId;

        switch (nOptionId) {
        case 0x9b:
            if (g_pAppManager->m_pSettings->m_nResolutionMode != nValue) {
                if (nValue != 3 || m_bAllowHighPreset != 0) {
                    bNeedsConfirm = 1;
                }
            }
            break;
        case 0x9c:
            if (g_pAppManager->m_pSettings->m_nTextureQuality != nValue) {
                bNeedsConfirm = 1;
            }
            break;
        case 0xa4:
            if (g_pAppManager->m_pSettings->m_nAntiAliasMode != nValue) {
                bNeedsConfirm = 1;
            }
            break;
        }
    }

    if (bNeedsConfirm) {
        g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
        CGuiPanel* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
        if (pDialog == 0) {
            g_pAssertSystem->m_pHandler->ReportAssertion(0xe1c, ".\\cpaneloptions.cpp", 0);
        }
        pDialog->SetMessageStrRef(0x1fcb7);
        pDialog->m_btnYes.SetTextStrRef(0x8980);
        pDialog->m_btnNo.SetTextStrRef(0x8981);
        pDialog->m_eventDispatcher.RegisterCallback(5, this, OnConfirmGraphicsCallback);
        pDialog->m_eventDispatcher.RegisterCallback(0x29, this, OnConfirmGraphicsCallback);
        return;
    }

    g_pAppManager->m_pGuiManager->HidePanel(0xb);
    if (g_pAppManager->m_pGuiManager->m_bModalActive == 0) {
        g_pAppManager->m_pGuiManager->ShowPanel(8, 0);
    }
    CGuiManager* pOwnerGui = m_pOwner->GetGuiManager();
    CGuiPanel* pFadePanel = pOwnerGui->GetPanel(0x6a);
    pFadePanel->m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
}
