// Function: je_ui_0054aea0
// Address:  0x0054aea0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:38:41.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054aea0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiStatPanel::OnButtonClicked is a GUI button-event dispatcher in the character stat/attribute allocation menu (UI_GUI_Menus.cpp). It handles clicks on the decrement ("-") and increment ("+") stepper buttons for the currently focused attribute row.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CGuiStatPanel* containing:
 *   - m_pSelectedStatControl (CGuiControl*, offset 0x2c): pointer to the currently selected attribute row control.
 *   - m_btnDecrement (CGuiControl, offset 0x3c40, size 0x2c4): embedded decrement button control.
 *   - m_btnIncrement (CGuiControl, offset 0x3f04, size 0x2c4): embedded increment button control.
 * - pControl (stack arg 1, [esp+0x4]): pointer to the GUI control that originated the click event.
 * - nEvent (stack arg 2, [esp+0x8]): event code/parameter (unused by this handler, but part of the standard 2-argument GUI callback signature cleaned via ret 0x8).
 * 
 * Algorithm & Side Effects:
 * 1. Compares pControl against &this->m_btnDecrement (this + 0x3c40). If equal, calls this->AdjustSelectedStat(-1) to subtract one point from the currently focused attribute and update available points.
 * 2. Otherwise compares pControl against &this->m_btnIncrement (this + 0x3f04). If equal, invokes this->ApplyStatDelta(this->m_pSelectedStatControl, 1) to add one point to the focused attribute row if points remain and the stat cap has not been reached.
 * 3. Unrecognized controls are ignored with no state changes.
 * 
 * Edge Cases & Invariants:
 * Bounds checks (available points, minimum stat value, and maximum stat cap) are enforced inside AdjustSelectedStat and ApplyStatDelta rather than in this button router.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), no callee-saved registers are needed. Both embedded control addresses are computed via lea edx, [ecx+0x3c40] and lea edx, [ecx+0x3f04]. Because ApplyStatDelta shares the identical __thiscall 2-argument stack layout (ret 0x8), the compiler performs tail-call optimization by overwriting [esp+0x8] with 1 and [esp+0x4] with m_pSelectedStatControl, then jumping directly to ApplyStatDelta.
 */

#include "je_common.h"

class CGuiControl {
public:
    uint8_t m_data[0x2c4];
};

class CGuiStatPanel {
public:
    uint8_t m_pad00[0x2c];
    CGuiControl* m_pSelectedStatControl;
    uint8_t m_pad30[0x3c10];
    CGuiControl m_btnDecrement;
    CGuiControl m_btnIncrement;

    void AdjustSelectedStat(int nDelta);
    void ApplyStatDelta(CGuiControl* pControl, int nDelta);
    void OnButtonClicked(CGuiControl* pControl, int nEvent);
};

void CGuiStatPanel::OnButtonClicked(CGuiControl* pControl, int nEvent) {
    if (pControl == &m_btnDecrement) {
        AdjustSelectedStat(-1);
    } else if (pControl == &m_btnIncrement) {
        ApplyStatDelta(m_pSelectedStatControl, 1);
    }
}
