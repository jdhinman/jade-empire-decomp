// Function: je_crt_0056c2d0
// Address:  0x0056c2d0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:01:34.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056c2d0
/*
 * Notes:
 * Subsystem: GUI Modal Dialog Response Handler (Engine_Runtime_CRT.cpp).
 * Role: Handles a dialog confirmation response code and, when the response indicates confirmation or an out-of-range code (`nResponseCode < -1 || nResponseCode > 1 || nResponseCode > 0`), dismisses popup `0x3a` and restores/focuses GUI screen `2`.
 * 
 * Parameters & Global State:
 * - `nControlId` (`[esp+0x4]`): unused control identifier parameter (`ret 0x8`).
 * - `nResponseCode` (`[esp+0x8]`): signed dialog outcome (`-1` cancel, `0` neutral, `1` confirm, or outside `[-1, 1]`).
 * - Global `g_pAppManager` (`0x76c924`) -> `m_pGuiManager` (`+0xb4`): GUI manager singleton with:
 *   - `ClosePopup(0x3a)` (`0x5613a0`)
 *   - `SetScreenState(2, 1)` (`0x5653b0`)
 *   - `GetScreen(2)` (`0x55d9f0`) returning `CGuiScreen*` (virtual `+0x3c` = `SetVisible(1)`, method `0x56a090` = `ResetFocus(1, 0)`).
 * 
 * Algorithm & Compiler Codegen Details:
 * Evaluates `(nResponseCode < -1 || nResponseCode > 1) || nResponseCode > 0`, which MSVC 7.1 emits as three consecutive comparisons (`cmp -1; jl`, `cmp 1; jg`, `test eax, eax; jle`) rather than collapsing into `nResponseCode < -1 || nResponseCode > 0`. When triggered, it reloads `g_pAppManager->m_pGuiManager` before each of the four GUI manager calls (standard non-cached global pointer access across external calls that may alias memory). Modders modifying confirmation dialog transitions can intercept popup ID `0x3a` or screen ID `2` to route menus to custom screens.
 */

class CGuiScreen {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void SetVisible(int bVisible); // +0x3c

    void ResetFocus(int bFlagA, int bFlagB);
};

class CGuiManager {
public:
    void ClosePopup(int nPopupId);
    void SetScreenState(int nScreenId, int nState);
    CGuiScreen* GetScreen(int nScreenId);
};

class CAppManager {
public:
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;       // +0xb4
};

extern CAppManager* g_pAppManager;

class CGuiDialogHandler {
public:
    void OnDialogResponse(int nControlId, int nResponseCode);
};

void CGuiDialogHandler::OnDialogResponse(int nControlId, int nResponseCode) {
    if ((nResponseCode < -1 || nResponseCode > 1) || nResponseCode > 0) {
        g_pAppManager->m_pGuiManager->ClosePopup(0x3a);
        g_pAppManager->m_pGuiManager->SetScreenState(2, 1);
        g_pAppManager->m_pGuiManager->GetScreen(2)->SetVisible(1);
        g_pAppManager->m_pGuiManager->GetScreen(2)->ResetFocus(1, 0);
    }
}
