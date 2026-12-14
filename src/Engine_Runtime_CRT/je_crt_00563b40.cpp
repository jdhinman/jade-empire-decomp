// Function: je_crt_00563b40
// Address:  0x00563b40 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:45:34.727Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563b40
/*
 * Notes:
 * Subsystem & Role:
 * Aurora UI confirmation dialog trigger (`CGuiConfirmController::OnButtonPressed`). When invoked with the expected trigger source (`(void*)1` or `&g_ConfirmButtonTag`), resets panel 7 through the screen owner's panel manager, retrieves panel 7 from the panel array, sets its localized message string ID (`0x1A21B`), and binds three confirmation event callbacks to `this`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CGuiConfirmController` instance.
 *   - `+0x28`: `CGuiScreenOwner* m_pScreenOwner`; virtual slot 0 (`GetPanelManager`) returns `CGuiPanelManager*`.
 * - `nEventId` (`[esp+0x4]`, unused).
 * - `pSource` (`[esp+0x8]`): event source discriminator compared against `(void*)1` and `&g_ConfirmButtonTag` (`0x75B528`).
 * - `CGuiPanelManager`: `CGuiPanel** m_ppPanels` resides at `+0x8C` (index `7` is at `+0x1C`).
 * - `CGuiPanel` (`edi`): `SetMessageId` at `0x533B10`; embedded `CGuiEventDispatcher` at `+0x2C4` (`RegisterCallback` at `0x521F30`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless `pSource == (void*)1 || pSource == &g_ConfirmButtonTag`.
 * 2. Calls `m_pScreenOwner->GetPanelManager()->SetPanelState(7, 0)`.
 * 3. Queries `m_pScreenOwner->GetPanelManager()->m_ppPanels[7]` and calls `pPanel->SetMessageId(0x1A21B)`.
 * 4. Registers `HandleConfirmDialogEvent` (`0x5634F0`) with context `this` on `pPanel->m_eventDispatcher` for event IDs `5`, `9`, and `0x29`.
 * 
 * Compiler Codegen Details:
 * - MSVC pushes `edi` only inside the taken branch, advances `edi` in place (`add edi, 0x2C4`) after `SetMessageId`, and reuses `edi` as `this` across all three `RegisterCallback` calls (`ret 0x8`).
 */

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
};

class CGuiPanelManager {
public:
    unsigned char m_pad00[0x8C];
    CGuiPanel** m_ppPanels;

    void SetPanelState(int nPanelId, int nState);
};

class CGuiScreenOwner {
public:
    virtual CGuiPanelManager* GetPanelManager();
};

extern int g_ConfirmButtonTag;
extern void HandleConfirmDialogEvent(void* pContext, int nEvent);

class CGuiConfirmController {
public:
    unsigned char m_pad00[0x28];
    CGuiScreenOwner* m_pScreenOwner;

    void OnButtonPressed(int nEventId, void* pSource);
};

void CGuiConfirmController::OnButtonPressed(int nEventId, void* pSource) {
    if (pSource == (void*)1 || pSource == &g_ConfirmButtonTag) {
        m_pScreenOwner->GetPanelManager()->SetPanelState(7, 0);
        CGuiPanel* pPanel = m_pScreenOwner->GetPanelManager()->m_ppPanels[7];
        pPanel->SetMessageId(0x1A21B);
        pPanel->m_eventDispatcher.RegisterCallback(5, this, HandleConfirmDialogEvent);
        pPanel->m_eventDispatcher.RegisterCallback(9, this, HandleConfirmDialogEvent);
        pPanel->m_eventDispatcher.RegisterCallback(0x29, this, HandleConfirmDialogEvent);
    }
}
