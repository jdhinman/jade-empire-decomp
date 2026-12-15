// Function: je_crt_00578920
// Address:  0x00578920 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:36:12.068Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578920
/*
 * Notes:
 * CGuiSlotSwapScreen::OnSwapSecondarySlotCallback (Engine_Runtime_CRT.cpp) is the sister callback to OnSwapSlotCallback (0x00578740), exchanging the assigned ID between the currently selected slot and the embedded secondary slot at offset 0x1da4 when swapping is enabled, refreshing the display, and notifying the owning UI panel.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGuiSlotSwapScreen` UI screen instance.
 *   - `0x28` (`CGuiPanelOwner* m_pOwner`): Owning UI panel notified via `NotifySlotChanged` (`0x0051da10`).
 *   - `0x2c` (`CGuiSlotItem* m_pSelectedSlot`): Pointer to the currently focused slot item.
 *   - `0x1da4` (`CGuiSlotItem m_secondarySlot`): Embedded secondary slot item (each slot stores its assigned 32-bit ID at offset `0x4c`).
 *   - `0x4f8c` (`uint32_t m_bSwapEnabled`): Non-zero when slot swapping is enabled.
 *   - `0x4f94` (`uint32_t m_nActionParam`): Parameter forwarded to `m_pOwner->NotifySlotChanged`.
 * - `nControlId`, `nEventParam` (8 bytes stack args, unused): Standard GUI event callback signature (`ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bSwapEnabled != 0` and `m_pSelectedSlot != &m_secondarySlot`, compares the two slots' `m_nAssignedId` values.
 * 2. When they differ, swaps them in place and calls `RefreshSlotDisplay()` (`0x005784b0`).
 * 3. Unconditionally invokes `m_pOwner->NotifySlotChanged(m_nActionParam)` (`0x0051da10`).
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy` `__thiscall` (`ret 0x8`), saving `edi` for `this` and shrink-wrapping `push esi / pop esi` around the swap block.
 */

#include "je_common.h"

struct CGuiSlotItem {
    uint8_t m_pad00[0x4c];
    uint32_t m_nAssignedId;
};

class CGuiPanelOwner {
public:
    void NotifySlotChanged(uint32_t nActionParam);
};

class CGuiSlotSwapScreen {
public:
    uint8_t m_pad00[0x28];
    CGuiPanelOwner* m_pOwner;
    CGuiSlotItem* m_pSelectedSlot;
    uint8_t m_pad30[0x1d74];
    CGuiSlotItem m_secondarySlot;
    uint8_t m_pad1df4[0x3198];
    uint32_t m_bSwapEnabled;
    uint32_t m_pad4f90;
    uint32_t m_nActionParam;

    void RefreshSlotDisplay();
    void OnSwapSecondarySlotCallback(int32_t nControlId, uint32_t nEventParam);
};

void CGuiSlotSwapScreen::OnSwapSecondarySlotCallback(int32_t nControlId, uint32_t nEventParam) {
    if (m_bSwapEnabled != 0) {
        CGuiSlotItem* pSelected = m_pSelectedSlot;
        CGuiSlotItem* pSecondary = &m_secondarySlot;
        if (pSelected != pSecondary) {
            uint32_t nSecondaryId = pSecondary->m_nAssignedId;
            uint32_t nSelectedId = pSelected->m_nAssignedId;
            if (nSelectedId != nSecondaryId) {
                pSelected->m_nAssignedId = nSecondaryId;
                pSecondary->m_nAssignedId = nSelectedId;
                RefreshSlotDisplay();
            }
        }
    }
    m_pOwner->NotifySlotChanged(m_nActionParam);
}
