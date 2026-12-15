// Function: je_crt_00578740
// Address:  0x00578740 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:34:44.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578740
/*
 * Notes:
 * CGuiSlotSwapScreen::OnSwapSlotCallback (Engine_Runtime_CRT.cpp) handles a GUI slot confirmation/swap event by exchanging the assigned ID between the currently selected slot and the embedded primary slot when swapping is enabled, refreshing the screen, and notifying the owning panel.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGuiSlotSwapScreen` UI screen instance.
 *   - `0x28` (`CGuiPanelOwner* m_pOwner`): Owning UI panel notified at the end of the callback.
 *   - `0x2c` (`CGuiSlotItem* m_pSelectedSlot`): Pointer to the currently focused/selected slot item.
 *   - `0x2068` (`CGuiSlotItem m_primarySlot`): Embedded primary slot item; both slot items store their assigned 32-bit ID at offset `0x4c`.
 *   - `0x4f8c` (`uint32_t m_bSwapEnabled`): Non-zero when slot swapping is active.
 *   - `0x4f94` (`uint32_t m_nActionParam`): Parameter forwarded to `m_pOwner->NotifySlotChanged`.
 * - `nControlId`, `nEventParam` (8 bytes stack args, unused): Standard GUI event callback signature (`ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bSwapEnabled != 0` and `m_pSelectedSlot != &m_primarySlot`, compares the two slots' `m_nAssignedId` values (offset `0x4c`).
 * 2. When they differ, swaps the two 32-bit IDs in place and invokes `RefreshSlotDisplay()` (`0x005784b0`).
 * 3. Unconditionally calls `m_pOwner->NotifySlotChanged(m_nActionParam)` (`0x0051da10`).
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy` `__thiscall` (`ret 0x8`), saving `edi` for `this` and shrink-wrapping `push esi / pop esi` around the inner swap block.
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
    uint8_t m_pad30[0x2038];
    CGuiSlotItem m_primarySlot;
    uint8_t m_pad20b8[0x2ed4];
    uint32_t m_bSwapEnabled;
    uint32_t m_pad4f90;
    uint32_t m_nActionParam;

    void RefreshSlotDisplay();
    void OnSwapSlotCallback(int32_t nControlId, uint32_t nEventParam);
};

void CGuiSlotSwapScreen::OnSwapSlotCallback(int32_t nControlId, uint32_t nEventParam) {
    if (m_bSwapEnabled != 0) {
        CGuiSlotItem* pSelected = m_pSelectedSlot;
        CGuiSlotItem* pPrimary = &m_primarySlot;
        if (pSelected != pPrimary) {
            uint32_t nPrimaryId = pPrimary->m_nAssignedId;
            uint32_t nSelectedId = pSelected->m_nAssignedId;
            if (nSelectedId != nPrimaryId) {
                pSelected->m_nAssignedId = nPrimaryId;
                pPrimary->m_nAssignedId = nSelectedId;
                RefreshSlotDisplay();
            }
        }
    }
    m_pOwner->NotifySlotChanged(m_nActionParam);
}
