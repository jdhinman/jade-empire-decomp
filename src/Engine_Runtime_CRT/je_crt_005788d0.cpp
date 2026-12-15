// Function: je_crt_005788d0
// Address:  0x005788d0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:36:06.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005788d0
/*
 * Notes:
 * CGuiSlotPanel::OnConfirmSlotSelection is a GUI event callback in Engine_Runtime_CRT.cpp (69 bytes, VA 0x005788d0, __thiscall taking two 32-bit event arguments with ret 0x8). It handles slot confirmation in a panel that supports swapping an active selection with an embedded primary slot, then restores focus to the panel's default control.
 * 
 * Execution flow and key struct offsets:
 * - Checks m_bAllowSwap at this+0x4f8c. If non-zero, loads m_pSelectedSlot from this+0x2c and computes the address of the embedded primary slot subobject m_primarySlot at this+0x181c.
 * - When m_pSelectedSlot != &m_primarySlot, reads the 32-bit entry ID (offset +0x4c on each CGuiSlotControl) from both slots. If the two IDs differ, swaps them in place and calls RefreshSlotDisplay() (0x005784b0) on this to update the panel visuals.
 * - Unconditionally loads m_pDefaultFocusControl from this+0x4f94 and m_pFocusManager from this+0x28, then invokes CGuiFocusManager::SetFocusedControl(m_pDefaultFocusControl) (0x0051da10).
 * 
 * MSVC 7.1 (/O2) codegen: The compiler shrink-wraps the callee-saved ESI push/pop strictly around the inner ID-comparison and swap block (`push esi` after `mov edx, [ecx+0x4c]`, `pop esi` right after the `RefreshSlotDisplay` call) so the fast paths avoid extra stack traffic.
 */

#include "je_common.h"

struct CGuiSlotControl {
    uint8_t m_pad00[0x4c];
    int32_t m_nEntryId;
};

class CGuiFocusManager {
public:
    void SetFocusedControl(void* pControl);
};

class CGuiSlotPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiFocusManager* m_pFocusManager;
    CGuiSlotControl* m_pSelectedSlot;
    uint8_t m_pad30[0x17ec];
    CGuiSlotControl m_primarySlot;
    uint8_t m_pad186c[0x3720];
    int32_t m_bAllowSwap;
    int32_t m_nReserved;
    void* m_pDefaultFocusControl;

    void RefreshSlotDisplay();
    void OnConfirmSlotSelection(int nControlId, int nEventType);
};

void CGuiSlotPanel::OnConfirmSlotSelection(int nControlId, int nEventType) {
    if (m_bAllowSwap) {
        CGuiSlotControl* pSelected = m_pSelectedSlot;
        CGuiSlotControl* pPrimary = &m_primarySlot;
        if (pSelected != pPrimary) {
            int32_t nPrimaryId = pPrimary->m_nEntryId;
            int32_t nSelectedId = pSelected->m_nEntryId;
            if (nSelectedId != nPrimaryId) {
                pSelected->m_nEntryId = nPrimaryId;
                pPrimary->m_nEntryId = nSelectedId;
                RefreshSlotDisplay();
            }
        }
    }

    m_pFocusManager->SetFocusedControl(m_pDefaultFocusControl);
}
