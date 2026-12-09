// Function: je_crt_005785e0
// Address:  0x005785e0 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:40:30.135Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005785e0
/*
 * Notes:
 * Handles the cancel/back button on a confirmation GUI panel: either dismisses an active sub-confirmation prompt and resets the selected slot state, or closes panel 0x5b and returns to panel 0x0d.
 * 
 * Subsystem & Role:
 * Part of the Aurora in-game GUI configuration/confirmation panel (`CGuiConfirmationPanel::OnCancelButtonPressed`). Supports two modes: canceling a pending slot-change confirmation prompt, or exiting the entire panel back to the parent screen.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiConfirmationPanel*` containing:
 *   - `+0x00`: vtable (`+0x08` virtual `SetChildVisible(void*, int)`)
 *   - `+0x28`: `IParentGuiOwner* m_pOwner` (vtable `+0x00` `GetGuiManager()`)
 *   - `+0xd4`: embedded confirmation sub-panel passed to `SetChildVisible(&m_childSubPanel, 0)`
 *   - `+0x4f84`: `SCharacterSlotConfig* m_pSlotConfig` (`+0x180` primary slot state, `+0x184` secondary slot state)
 *   - `+0x4f88`: `int m_nSelectedSlot` (`1` = primary, otherwise secondary)
 *   - `+0x4f8c`: `int m_bInConfirmState` (`1` = prompt active)
 * - `nUnused` (`int`), `nAction` (`int`).
 * - Global `g_pClientExoApp` (`0x76c924`) -> `m_pInGameGui` (`+0xb4`, with `m_bModalBlocked` at `+0x88`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bInConfirmState == 1`: clears `m_bInConfirmState = 0`, hides `&m_childSubPanel`, calls `ResetConfirmPrompt()` (`0x5784b0`), sets either `m_pSlotConfig->m_nPrimarySlotState` or `m_nSecondarySlotState` to `2`, and calls `RefreshButtons()` (`0x577b00`).
 * 2. Otherwise, if `nAction > 0`: calls `ClearSelection(0)` (`0x51bf00`), closes panel `0x5b` via `m_pOwner->GetGuiManager()->ClosePanelById(0x5b)` (`0x5613a0`), and if `!m_bModalBlocked`, tail-calls `OpenPanelById(0xd, 0)` (`0x5653b0`).
 * 
 * Edge Cases & Invariants:
 * - Non-positive `nAction` when not in confirm state is a no-op.
 * 
 * Compiler Codegen:
 * Caching `m_pSlotConfig` in a local hoists `[esi+0x4f84]` before `jne` and aligns the `eax/edx/ecx` scratch-register round-robin phase across the `else` branch; MSVC converts `OpenPanelById(0xd, 0)` into a sibling tail-call (`jmp 0x5653b0`) reusing the two stack argument slots.
 */

class CInGameGuiManager {
public:
    unsigned char m_pad00[0x88];
    int m_bModalBlocked;

    void ClearSelection(int nMode);
    void ClosePanelById(int nPanelId);
    void OpenPanelById(int nPanelId, int nArg);
};

struct CClientExoAppStub {
    unsigned char m_pad00[0xb4];
    CInGameGuiManager* m_pInGameGui;
};

extern CClientExoAppStub* g_pClientExoApp;

struct IParentGuiOwner {
    virtual CInGameGuiManager* GetGuiManager() = 0;
};

struct SCharacterSlotConfig {
    unsigned char m_pad00[0x180];
    int m_nPrimarySlotState;
    int m_nSecondarySlotState;
};

class CGuiConfirmationPanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void SetChildVisible(void* pChild, int bVisible);

    unsigned char m_pad04[0x24];
    IParentGuiOwner* m_pOwner;
    unsigned char m_pad2C[0xa8];
    int m_childSubPanel;
    unsigned char m_padD8[0x4eac];
    SCharacterSlotConfig* m_pSlotConfig;
    int m_nSelectedSlot;
    int m_bInConfirmState;

    void RefreshButtons();
    void ResetConfirmPrompt();
    void OnCancelButtonPressed(int nUnused, int nAction);
};

void CGuiConfirmationPanel::OnCancelButtonPressed(int nUnused, int nAction) {
    if (m_bInConfirmState == 1) {
        m_bInConfirmState = 0;
        SetChildVisible(&m_childSubPanel, 0);
        ResetConfirmPrompt();
        SCharacterSlotConfig* pConfig = m_pSlotConfig;
        if (m_nSelectedSlot == 1) {
            pConfig->m_nPrimarySlotState = 2;
        } else {
            pConfig->m_nSecondarySlotState = 2;
        }
        RefreshButtons();
    } else if (nAction > 0) {
        g_pClientExoApp->m_pInGameGui->ClearSelection(0);
        m_pOwner->GetGuiManager()->ClosePanelById(0x5b);
        if (!g_pClientExoApp->m_pInGameGui->m_bModalBlocked) {
            g_pClientExoApp->m_pInGameGui->OpenPanelById(0xd, 0);
        }
    }
}
