// Function: je_ui_00569f60
// Address:  0x00569f60 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:30:17.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00569f60
/*
 * Notes:
 * CGuiMenuPanel::PromptExitDialog opens confirmation dialog panel 7, sets its prompt string to StrRef 0x1FCC8, and wires confirm and cancel button callbacks back to the menu panel.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, saved in `ebx`): `CGuiMenuPanel*` providing member callbacks `OnConfirmAction` (`0x5698e0`) and `OnCancelAction` (`0x5698b0`).
 * - `nUnused` (`[esp+0x4]`): unused control pointer from GUI callback signature.
 * - `nKeyState` (`[esp+0x8]`): input event state; returns early when `nKeyState` is `-1` or `0` (`nKeyState >= -1 && nKeyState <= 1 && nKeyState <= 0`).
 * - `g_pGameApp->m_pGuiMgr` (`+0xB4`): `CGuiPanelManager*` exposing `OpenPanel(7, 0)` (`0x5653b0`) and `GetPanel(7)` (`0x55d9f0`).
 * - `CGuiConfirmDialog`: exposes `SetPromptStrRef(int)` (`0x533b10`), `CGuiButton m_btnConfirm` at `+0x2C4`, and `CGuiButton m_btnCancel` at `+0x588` (each with `RegisterCallback` at `0x521f30`).
 * 
 * Algorithm and Side Effects:
 * 1. Guards against non-positive key states in `[-1, 1]` and returns immediately if triggered.
 * 2. Opens panel 7 and retrieves `pDialog = m_pGuiMgr->GetPanel(7)`, asserting via `.\cpanelmenu.cpp` line `0x384` if null.
 * 3. Sets prompt StrRef `0x1FCC8` on `pDialog`, registers `OnConfirmAction` on `m_btnConfirm` for events `5`, `9`, and `0x29`, and registers `OnCancelAction` on `m_btnCancel` for event `6`.
 * 
 * Edge Cases and Compiler Details:
 * - MSVC 7.1 shrink-wraps `push esi; push edi` past the `nKeyState` guard, reuses `eax` (which is zero on the null branch) for `push eax` into `Assert`, and caches `&pDialog->m_btnConfirm` in `edi` across the three consecutive `RegisterCallback` calls.
 */

struct CDebugService {
    void Assert(int nLine, const char* szFile, int nExtra);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CDebugService* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGuiMenuPanel;

typedef void (CGuiMenuPanel::*PanelCallbackFn)();

struct CGuiButton {
    unsigned char m_pad00[0x2c4];
    void RegisterCallback(int nEventId, CGuiMenuPanel* pTarget, PanelCallbackFn pFn);
};

struct CGuiConfirmDialog {
    unsigned char m_pad00[0x2c4];
    CGuiButton m_btnConfirm;
    CGuiButton m_btnCancel;

    void SetPromptStrRef(int nStrRef);
};

struct CGuiPanelManager {
    void OpenPanel(int nPanelId, int bParam);
    CGuiConfirmDialog* GetPanel(int nPanelId);
};

struct CGameApp {
    unsigned char m_pad00[0xb4];
    CGuiPanelManager* m_pGuiMgr;
};

extern CGameApp* g_pGameApp;

class CGuiMenuPanel {
public:
    void OnConfirmAction();
    void OnCancelAction();
    void PromptExitDialog(int nUnused, int nKeyState);
};

void CGuiMenuPanel::PromptExitDialog(int nUnused, int nKeyState) {
    if (nKeyState >= -1 && nKeyState <= 1) {
        if (nKeyState <= 0) {
            return;
        }
    }

    g_pGameApp->m_pGuiMgr->OpenPanel(7, 0);
    CGuiConfirmDialog* pDialog = g_pGameApp->m_pGuiMgr->GetPanel(7);
    if (!pDialog) {
        g_pExoBase->m_pDebug->Assert(0x384, ".\\cpanelmenu.cpp", 0);
    }

    pDialog->SetPromptStrRef(0x1fcc8);
    pDialog->m_btnConfirm.RegisterCallback(5, this, &CGuiMenuPanel::OnConfirmAction);
    pDialog->m_btnConfirm.RegisterCallback(9, this, &CGuiMenuPanel::OnConfirmAction);
    pDialog->m_btnConfirm.RegisterCallback(0x29, this, &CGuiMenuPanel::OnConfirmAction);
    pDialog->m_btnCancel.RegisterCallback(6, this, &CGuiMenuPanel::OnCancelAction);
}
