// Function: je_crt_00551500
// Address:  0x00551500 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:33:59.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551500
/*
 * Notes:
 * Subsystem & Role:
 * Engine_Runtime_CRT.cpp (GUI panel event handling) — Member method `CGuiHandler::OnSelectItem` that resets control 7 on the owning GUI panel, retrieves control 7, updates its value from the incoming event data, and marks it visible/active.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, cleans 8 bytes via `ret 0x8`): `CGuiHandler` instance holding `CGuiPanelOwner* m_pOwner` at `+0x28`.
 * - `pEvent` (`[esp+0x4]`): Pointer to `CGuiEventData` containing `int m_nItemId` at `+0x4c`.
 * - `nFlags` (`[esp+0x8]`): Unused second argument passed by the GUI callback dispatcher.
 * - `CGuiPanelOwner`: Polymorphic owner interface whose vtable slot 0 (`+0x00`) returns `CGuiPanel*`.
 * 
 * Algorithm & Side Effects:
 * 1. Reads `nItemId = pEvent->m_nItemId` (`+0x4c`) into EDI.
 * 2. Calls `m_pOwner->GetGuiPanel()->SetControlState(7, 0)` to reset/configure control slot 7.
 * 3. Queries `pPanel = m_pOwner->GetGuiPanel()` a second time and looks up control 7 via `pPanel->GetControl(7)`.
 * 4. Updates the retrieved `CGuiControl*` by calling `SetValue(nItemId)` followed by `SetVisible(1)`.
 * 
 * Compiler Codegen Notes:
 * In the chained expression `m_pOwner->GetGuiPanel()->SetControlState(7, 0)`, MSVC 7.1 pushes the constant arguments (`0`, `7`) before the virtual call to `GetGuiPanel()` (since it takes 0 stack arguments). Storing `pPanel = m_pOwner->GetGuiPanel()` in a local before `pPanel->GetControl(7)` causes `push 0x7` to be emitted after the second virtual call, matching the exact instruction sequence.
 */

struct CGuiControl {
    void SetValue(int nValue);
    void SetVisible(int bVisible);
};

struct CGuiPanel {
    void SetControlState(int nControlId, int nState);
    CGuiControl* GetControl(int nControlId);
};

class CGuiPanelOwner {
public:
    virtual CGuiPanel* GetGuiPanel();
};

struct CGuiEventData {
    unsigned char m_pad00[0x4c];
    int m_nItemId;
};

class CGuiHandler {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelOwner* m_pOwner;

    void OnSelectItem(CGuiEventData* pEvent, int nFlags);
};

void CGuiHandler::OnSelectItem(CGuiEventData* pEvent, int nFlags)
{
    int nItemId = pEvent->m_nItemId;
    m_pOwner->GetGuiPanel()->SetControlState(7, 0);
    CGuiPanel* pPanel = m_pOwner->GetGuiPanel();
    CGuiControl* pControl = pPanel->GetControl(7);
    pControl->SetValue(nItemId);
    pControl->SetVisible(1);
}
