// Function: je_ui_00587d90
// Address:  0x00587d90 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:33:41.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00587d90
/*
 * Notes:
 * Subsystem & Role:
 * GUI dialog presentation helper (`CGuiDialogController::OpenMessageDialog`) in the Aurora UI subsystem. Resets panel 7 via the global GUI panel manager, retrieves the panel instance, configures its displayed message identifier, binds three dialog event callbacks to `this`, and makes the panel visible.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): dialog controller instance passed as the callback target context.
 * - `nMessageId` (`[esp+0x10]` after 3 callee-saved pushes): integer message/dialog identifier forwarded to `CGuiPanel::SetMessageId`.
 * - `g_pGuiSystem` (`0x76C924`): global GUI system pointer; `m_pPanelManager` resides at offset `+0xB4`.
 * - `CGuiPanel` (`edi`): panel object returned by `GetPanel(7)`; contains an embedded `CGuiEventDispatcher` at offset `+0x2C4`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `g_pGuiSystem->m_pPanelManager->SetPanelState(7, 0)` to initialize/reset panel 7.
 * 2. Reloads `g_pGuiSystem->m_pPanelManager` and calls `GetPanel(7)` to obtain `pPanel`.
 * 3. Calls `pPanel->SetMessageId(nMessageId)`.
 * 4. Registers `HandleDialogEvent` with context `this` on `pPanel->m_eventDispatcher` for event IDs `5`, `9`, and `0x29`.
 * 5. Calls `pPanel->Show(1)` to display the dialog.
 * 
 * Compiler Codegen Details:
 * - MSVC preserves `ebx`, `esi`, `edi` with no local stack frame (`ret 0x4`), caching `&pPanel->m_eventDispatcher` (`edi + 0x2C4`) in `ebx` across the three consecutive `RegisterCallback` calls.
 */

class CGuiDialogController;

typedef void (*GuiEventCallback)(void* pContext, int nEvent);

class CGuiEventDispatcher {
public:
    void RegisterCallback(int nEventId, void* pTarget, GuiEventCallback pfnCallback);
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x2C4];
    CGuiEventDispatcher m_eventDispatcher;

    void SetMessageId(int nMessageId);
    void Show(int nVisible);
};

class CGuiPanelManager {
public:
    void SetPanelState(int nPanelId, int nState);
    CGuiPanel* GetPanel(int nPanelId);
};

class CGuiSystem {
public:
    unsigned char m_pad00[0xB4];
    CGuiPanelManager* m_pPanelManager;
};

extern CGuiSystem* g_pGuiSystem;
extern void HandleDialogEvent(void* pContext, int nEvent);

class CGuiDialogController {
public:
    void OpenMessageDialog(int nMessageId);
};

void CGuiDialogController::OpenMessageDialog(int nMessageId) {
    g_pGuiSystem->m_pPanelManager->SetPanelState(7, 0);
    CGuiPanel* pPanel = g_pGuiSystem->m_pPanelManager->GetPanel(7);
    pPanel->SetMessageId(nMessageId);
    pPanel->m_eventDispatcher.RegisterCallback(5, this, HandleDialogEvent);
    pPanel->m_eventDispatcher.RegisterCallback(9, this, HandleDialogEvent);
    pPanel->m_eventDispatcher.RegisterCallback(0x29, this, HandleDialogEvent);
    pPanel->Show(1);
}
