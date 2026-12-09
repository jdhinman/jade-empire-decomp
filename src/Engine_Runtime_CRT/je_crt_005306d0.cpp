// Function: je_crt_005306d0
// Address:  0x005306d0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:57:46.982Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005306d0
/*
 * Notes:
 * Subsystem: GUI Menu Screen / Confirmation Dialog Dispatch (`CGuiMenuScreen`, `CGuiDialog`, `CGuiEventDispatcher`).
 * 
 * Role: `CGuiMenuScreen::OnApplyButton(int nEvent, int nState)` (`__thiscall`, 2 stack parameters) handles an apply/confirm button event: if `nState >= 1`, locks GUI input, compares the current and original string values, and either opens confirmation dialog `7` with callback hooks or immediately invokes `OnConfirmAction(0, 1)`.
 * 
 * Parameters & Key Struct Offsets (`CGuiMenuScreen`):
 * - `this` (`ecx`, preserved in `esi`): Menu screen instance.
 *   - `+0x28`: `CGuiScreenHolder* m_pHolder` (vtable `+0x0`: `GetScreenManager()`).
 *   - `+0x173c`: `CExoString m_sCurrentValue` (12-byte string struct).
 *   - `+0x1748`: `CExoString m_sOriginalValue`.
 * - `g_pApp` (`0x76c924`) -> `m_pGuiManager` (`+0xb4`): `SetInputLocked(1)` (`0x51bf00`).
 * - `CGuiDialog`: `SetPromptStrRef(0x1e339)` (`0x533b10`), `CGuiEventDispatcher m_Dispatcher` at `+0x2c4` (`RegisterCallback` at `0x521f30`).
 * - `nState` (`[esp+0x8]` at entry): Event state (`< 1` returns immediately).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nState < 1`.
 * 2. Calls `g_pApp->m_pGuiManager->SetInputLocked(1)`.
 * 3. Compares `m_sCurrentValue != m_sOriginalValue` via `CExoString::operator!=` (`0x653960`):
 *    - If changed: shows dialog `7` (`ShowDialog(7, 0)` at `0x5653b0`), fetches `pDialog = pMgr->GetDialog(7)` (`0x55d9f0`), sets prompt StrRef `0x1e339`, and registers `&CGuiMenuScreen::OnConfirmAction` (`0x52f960`) on dialog events `5` and `0x29`.
 *    - If unchanged: directly invokes `OnConfirmAction(0, 1)` (`0x52f960`).
 * 
 * Compiler Codegen Notes:
 * Assigning `CGuiScreenManager* pMgr = m_pHolder->GetScreenManager()` into a local before calling `pMgr->GetDialog(7)` ensures `call DWORD PTR [eax]` precedes `push 0x7`, while the chained `m_pHolder->GetScreenManager()->ShowDialog(7, 0)` hoists `push 0; push 7` ahead of `call DWORD PTR [edx]`.
 */

struct CGuiManager {
    void SetInputLocked(int bLocked);
};

struct CClientApp {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CClientApp* g_pApp;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    int operator!=(const CExoString& rhs) const;
};

class CGuiMenuScreen;
typedef void (CGuiMenuScreen::*MenuCallback)(int, int);

struct CGuiEventDispatcher {
    void RegisterCallback(int nEventID, CGuiMenuScreen* pTarget, MenuCallback pfnCallback);
};

struct CGuiDialog {
    unsigned char m_pad00[0x2c4];
    CGuiEventDispatcher m_Dispatcher;

    void SetPromptStrRef(int nStrRef);
};

struct CGuiScreenManager {
    void ShowDialog(int nDialogID, int nParam);
    CGuiDialog* GetDialog(int nDialogID);
};

struct CGuiScreenHolder {
    virtual CGuiScreenManager* GetScreenManager();
};

class CGuiMenuScreen {
public:
    unsigned char m_pad00[0x28];
    CGuiScreenHolder* m_pHolder;
    unsigned char m_pad2C[0x1710];
    CExoString m_sCurrentValue;
    CExoString m_sOriginalValue;

    void OnConfirmAction(int nEvent, int nState);
    void OnApplyButton(int nEvent, int nState);
};

void CGuiMenuScreen::OnApplyButton(int nEvent, int nState) {
    if (nState < 1) {
        return;
    }

    g_pApp->m_pGuiManager->SetInputLocked(1);

    if (m_sCurrentValue != m_sOriginalValue) {
        m_pHolder->GetScreenManager()->ShowDialog(7, 0);
        CGuiScreenManager* pMgr = m_pHolder->GetScreenManager();
        CGuiDialog* pDialog = pMgr->GetDialog(7);
        pDialog->SetPromptStrRef(0x1e339);
        pDialog->m_Dispatcher.RegisterCallback(5, this, &CGuiMenuScreen::OnConfirmAction);
        pDialog->m_Dispatcher.RegisterCallback(0x29, this, &CGuiMenuScreen::OnConfirmAction);
    } else {
        OnConfirmAction(0, 1);
    }
}
