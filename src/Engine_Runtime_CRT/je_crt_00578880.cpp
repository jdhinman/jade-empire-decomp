// Function: je_crt_00578880
// Address:  0x00578880 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:35:20.918Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578880
/*
 * Notes:
 * Subsystem & Role:
 * Engine_Runtime_CRT.cpp (GUI slot swap / quick-bar panel handler) — Member method `CGuiSwapPanel::OnConfirmSwap` that optionally swaps the currently selected slot's item value with the panel's embedded primary slot, refreshes the panel display if a swap occurred, and transitions the owning controller to `m_nReturnIndex`.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, cleans 8 bytes via `ret 0x8`): `CGuiSwapPanel` instance.
 * - `pEvent` (`[esp+0x4]`), `nFlags` (`[esp+0x8]`): Unused GUI event callback parameters.
 * - `+0x28`: `CGuiPanelController* m_pController` — panel/screen controller.
 * - `+0x2c`: `CGuiSlotItem* m_pSelectedSlot` — pointer to the currently selected slot entry (each `CGuiSlotItem` stores `int m_nItemValue` at `+0x4c`).
 * - `+0x1558`: `CGuiSlotItem m_primarySlot` — embedded primary slot struct (`m_nItemValue` at `+0x15a4`).
 * - `+0x4f8c`: `int m_bSwapEnabled` — nonzero when slot swapping is permitted.
 * - `+0x4f94`: `int m_nReturnIndex` — target screen/index passed to `m_pController->SetActiveIndex`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bSwapEnabled != 0` and `m_pSelectedSlot != &m_primarySlot`, compares `m_pSelectedSlot->m_nItemValue` with `m_primarySlot.m_nItemValue`.
 * 2. When the two values differ, swaps them in place and calls `RefreshDisplay()`.
 * 3. Unconditionally calls `m_pController->SetActiveIndex(m_nReturnIndex)`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 shrink-wraps `push esi` / `pop esi` around the inner comparison and swap block so the non-swap fast paths avoid touching ESI. Reading `pPrimary->m_nItemValue` into EDX before `pSelected->m_nItemValue` into ESI reproduces the exact register coloring and store order.
 */

struct CGuiSlotItem {
    unsigned char m_pad00[0x4c];
    int m_nItemValue;
};

struct CGuiPanelController {
    void SetActiveIndex(int nIndex);
};

class CGuiSwapPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelController* m_pController;
    CGuiSlotItem* m_pSelectedSlot;
    unsigned char m_pad30[0x1528];
    CGuiSlotItem m_primarySlot;
    unsigned char m_pad15a8[0x39e4];
    int m_bSwapEnabled;
    unsigned char m_pad4f90[0x4];
    int m_nReturnIndex;

    void RefreshDisplay();
    void OnConfirmSwap(void* pEvent, int nFlags);
};

void CGuiSwapPanel::OnConfirmSwap(void* pEvent, int nFlags)
{
    if (m_bSwapEnabled) {
        CGuiSlotItem* pSelected = m_pSelectedSlot;
        CGuiSlotItem* pPrimary = &m_primarySlot;
        if (pSelected != pPrimary) {
            int nPrimaryVal = pPrimary->m_nItemValue;
            int nSelectedVal = pSelected->m_nItemValue;
            if (nSelectedVal != nPrimaryVal) {
                pSelected->m_nItemValue = nPrimaryVal;
                pPrimary->m_nItemValue = nSelectedVal;
                RefreshDisplay();
            }
        }
    }
    m_pController->SetActiveIndex(m_nReturnIndex);
}
