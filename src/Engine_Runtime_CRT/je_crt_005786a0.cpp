// Function: je_crt_005786a0
// Address:  0x005786a0 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:09:03.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005786a0
/*
 * Notes:
 * Subsystem: GUI Modal Screen Navigation & Back Action (`CGuiModalScreen`, `CGuiScreenManager`, `CGuiManager`).
 * 
 * Role: `CGuiModalScreen::OnBackAction(int nEvent, int nState)` (`__thiscall`, 2 stack parameters) exits inline edit mode when `m_nEditMode == 1`, or otherwise (when `nState > 0`) locks GUI input, plays UI sound `0x5b`, and opens modal dialog `0xd` via tail call when dialog `0x2c` exists and no modal is already active.
 * 
 * Parameters & Key Struct Offsets (`CGuiModalScreen`):
 * - `this` (`ecx`, preserved in `esi`): Screen instance.
 *   - vtable `+0x8` (slot 2): `SetFocusedControl(void* pControl, int bParam)`.
 *   - `+0x28`: `CGuiScreenHolder* m_pHolder` (vtable `+0x0`: `GetScreenManager()`).
 *   - `+0xd4`: `m_ListControl` — default focus target after canceling edit mode.
 *   - `+0x4f8c`: `int m_nEditMode` (`1` = currently editing).
 * - `g_pApp` (`0x76c924`) -> `m_pGuiManager` (`+0xb4`): `m_bModalActive` at `+0x88`, `SetInputLocked(int)` at `0x51bf00`, `ShowDialog(int, int)` at `0x5653b0`.
 * - `CGuiScreenManager`: `PlayUiSound(int)` at `0x5613a0`, `GetDialog(int)` at `0x55d9f0`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nEditMode == 1`: calls `CancelEditMode()` (`0x577db0`), clears `m_nEditMode = 0`, focuses `m_ListControl`, calls `RefreshScreen()` (`0x5784b0`), and returns.
 * 2. Otherwise, if `nState > 0`: locks GUI input, plays sound `0x5b`, and if `GetDialog(0x2c)` is non-null and `g_pApp->m_pGuiManager->m_bModalActive == 0`, calls `g_pApp->m_pGuiManager->ShowDialog(0xd, 0)`.
 * 
 * Compiler Codegen Notes:
 * Because `OnBackAction` and `CGuiManager::ShowDialog` share the same 2-argument `__thiscall` stack convention (`ret 0x8`), MSVC 7.1 `/O2` tail-call optimizes the final `ShowDialog(0xd, 0)` into `pop esi; mov [esp+8], 0; mov [esp+4], 0xd; jmp 0x5653b0`.
 */

struct CGuiManager {
    unsigned char m_pad00[0x88];
    int m_bModalActive;

    void SetInputLocked(int bLocked);
    void ShowDialog(int nDialogID, int nParam);
};

struct CClientApp {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CClientApp* g_pApp;

struct CGuiScreenManager {
    void PlayUiSound(int nSoundID);
    void* GetDialog(int nDialogID);
};

struct CGuiScreenHolder {
    virtual CGuiScreenManager* GetScreenManager();
};

class CGuiModalScreen {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void SetFocusedControl(void* pControl, int bParam);

    unsigned char m_pad04[0x24];
    CGuiScreenHolder* m_pHolder;
    unsigned char m_pad2C[0xa8];
    unsigned char m_ListControl[0x4eb8];
    int m_nEditMode;

    void CancelEditMode();
    void RefreshScreen();
    void OnBackAction(int nEvent, int nState);
};

void CGuiModalScreen::OnBackAction(int nEvent, int nState) {
    if (m_nEditMode == 1) {
        CancelEditMode();
        m_nEditMode = 0;
        SetFocusedControl(m_ListControl, 0);
        RefreshScreen();
        return;
    }

    if (nState > 0) {
        g_pApp->m_pGuiManager->SetInputLocked(1);
        m_pHolder->GetScreenManager()->PlayUiSound(0x5b);
        if (m_pHolder->GetScreenManager()->GetDialog(0x2c) &&
            g_pApp->m_pGuiManager->m_bModalActive == 0) {
            g_pApp->m_pGuiManager->ShowDialog(0xd, 0);
        }
    }
}
