// Function: je_crt_00578970
// Address:  0x00578970 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:37:04.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578970
/*
 * Notes:
 * Subsystem & Role:
 * Engine_Runtime_CRT.cpp (GUI slot swap / quick-bar panel handler) — Sister handler `CGuiSwapPanel::OnConfirmSecondarySwap` that optionally swaps the currently selected slot's item value with the panel's embedded secondary slot at `+0x1ae0`, refreshes the panel display when a swap occurs, and transitions the owning controller to `m_nReturnIndex`.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, cleans 8 bytes via `ret 0x8`): `CGuiSwapPanel` instance.
 * - `pEvent` (`[esp+0x4]`), `nFlags` (`[esp+0x8]`): Unused GUI event callback parameters.
 * - `+0x28`: `CGuiPanelController* m_pController` — panel/screen controller.
 * - `+0x2c`: `CGuiSlotItem* m_pSelectedSlot` — pointer to the currently selected slot entry (each `CGuiSlotItem` stores `int m_nItemValue` at `+0x4c`).
 * - `+0x1ae0`: `CGuiSlotItem m_secondarySlot` — embedded secondary slot struct (`m_nItemValue` at `+0x1b2c`).
 * - `+0x4f8c`: `int m_bSwapEnabled` — nonzero when slot swapping is permitted.
 * - `+0x4f94`: `int m_nReturnIndex` — target screen/index passed to `m_pController->SetActiveIndex`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bSwapEnabled != 0` and `m_pSelectedSlot != &m_secondarySlot`, compares `m_pSelectedSlot->m_nItemValue` with `m_secondarySlot.m_nItemValue`.
 * 2. When the two values differ, swaps them in place and calls `RefreshDisplay()`.
 * 3. Unconditionally calls `m_pController->SetActiveIndex(m_nReturnIndex)`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 shrink-wraps `push esi` / `pop esi` around the inner comparison and swap block so the non-swap fast paths avoid saving ESI. Loading `pSecondary->m_nItemValue` into EDX before `pSelected->m_nItemValue` into ESI reproduces the exact register coloring and store order.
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
    unsigned char m_pad30[0x1ab0];
    CGuiSlotItem m_secondarySlot;
    unsigned char m_pad1b30[0x345c];
    int m_bSwapEnabled;
    unsigned char m_pad4f90[0x4];
    int m_nReturnIndex;

    void RefreshDisplay();
    void OnConfirmSecondarySwap(void* pEvent, int nFlags);
};

void CGuiSwapPanel::OnConfirmSecondarySwap(void* pEvent, int nFlags)
{
    if (m_bSwapEnabled) {
        CGuiSlotItem* pSelected = m_pSelectedSlot;
        CGuiSlotItem* pSecondary = &m_secondarySlot;
        if (pSelected != pSecondary) {
            int nSecondaryVal = pSecondary->m_nItemValue;
            int nSelectedVal = pSelected->m_nItemValue;
            if (nSelectedVal != nSecondaryVal) {
                pSelected->m_nItemValue = nSecondaryVal;
                pSecondary->m_nItemValue = nSelectedVal;
                RefreshDisplay();
            }
        }
    }
    m_pController->SetActiveIndex(m_nReturnIndex);
}
