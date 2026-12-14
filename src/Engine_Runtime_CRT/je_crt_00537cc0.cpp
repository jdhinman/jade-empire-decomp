// Function: je_crt_00537cc0
// Address:  0x00537cc0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:29:13.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00537cc0
/*
 * Notes:
 * CGuiPanelHandler::OnPanelEvent (0x00537cc0, 53 bytes, Engine_Runtime_CRT.cpp) is a __thiscall UI event callback that synchronizes a GUI control (`0x31`) with the panel's stored selection index and then dispatches a follow-up screen command (`0x54`).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGuiPanelHandler*` panel controller:
 *   - `+0x28`: `CGuiScreenOwner* m_pScreenOwner` (polymorphic owner whose vtable slot 0 `GetScreen()` returns `CGuiScreen*`).
 *   - `+0xfdc`: `int m_nSelectedIndex` (stored selection/state value applied to the control).
 * - `nEventId` (`[esp+0x4]`), `nParam` (`[esp+0x8]`): two 32-bit callback parameters unused by this handler (callee cleans 8 bytes via `ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * - Calls `m_pScreenOwner->GetScreen()` via vtable slot 0, looks up control `0x31` via `CGuiScreen::GetControlById(0x31)` (`0x0055d9f0`), and updates it via `CGuiControl::SetSelection(m_nSelectedIndex)` (`0x0058ce70`).
 * - Calls `m_pScreenOwner->GetScreen()->DispatchCommand(0x54)` (`0x005613a0`) to trigger screen action `0x54`.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), breaking the first chain into local `pScreen` and `pControl` variables prevents right-to-left argument hoisting of `0x31` and `m_nSelectedIndex` across the virtual and member calls, while keeping the second statement chained (`m_pScreenOwner->GetScreen()->DispatchCommand(0x54)`) causes `push 0x54` to be emitted immediately before the second `call DWORD PTR [edx]`.
 */

#include "je_common.h"

class CGuiControl {
public:
    void SetSelection(int nValue);
};

class CGuiScreen {
public:
    CGuiControl* GetControlById(int nControlId);
    void DispatchCommand(int nCommandId);
};

class CGuiScreenOwner {
public:
    virtual CGuiScreen* GetScreen();
};

class CGuiPanelHandler {
public:
    unsigned char m_pad00[0x28];
    CGuiScreenOwner* m_pScreenOwner;
    unsigned char m_pad2C[0xfb0];
    int m_nSelectedIndex;

    void OnPanelEvent(int nEventId, int nParam);
};

void CGuiPanelHandler::OnPanelEvent(int nEventId, int nParam) {
    CGuiScreen* pScreen = m_pScreenOwner->GetScreen();
    CGuiControl* pControl = pScreen->GetControlById(0x31);
    pControl->SetSelection(m_nSelectedIndex);
    m_pScreenOwner->GetScreen()->DispatchCommand(0x54);
}
