// Function: je_ui_0054ae60
// Address:  0x0054ae60 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:17:25.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ae60
/*
 * Notes:
 * CGuiInventoryMenu::OnListSelectionChanged (0x0054ae60, 51 bytes, UI_GUI_Menus.cpp) is a GUI menu callback handler that responds to selection changes on secondary list controls by either focusing the sender control or clearing the active selection index.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CGuiInventoryMenu` instance.
 *   - `+0x4b8` (`m_primaryList`): Embedded primary list `CGuiControl` sub-object whose address is compared against `pSender`.
 * - `pSender` ([esp+0x4]): Pointer to the `CGuiControl` that triggered the selection change callback.
 * - `pItem` ([esp+0x8]): Pointer to the `CGuiListItem` (or list data descriptor) storing a signed 32-bit count `m_nItemCount` at offset `+0x38`.
 * 
 * Algorithm & Side Effects:
 * 1. If `pSender == &this->m_primaryList`, returns immediately without modifying menu state.
 * 2. Otherwise inspects `pItem->m_nItemCount` (`[edx+0x38]`).
 * 3. When `m_nItemCount > 0`, tail-calls `this->SelectControl(pSender, 1)` (`0x0054ad40`) to activate/highlight the sender control.
 * 4. When `m_nItemCount <= 0`, invokes `this->SetSelectedIndex(-1)` (`0x0054aba0`) to deselect the current entry.
 * 
 * Edge Cases & Codegen:
 * Assumes `pItem` is non-null whenever `pSender != &m_primaryList`. Under MSVC 7.1 `/O2`, `SelectControl` shares the 2-argument `__thiscall` stack frame (`ret 0x8`), enabling tail-call optimization (`mov [esp+0x8], 1; mov [esp+0x4], eax; jmp 0x54ad40`), while the 1-argument `SetSelectedIndex(-1)` uses a standard `push -1; call 0x54aba0; ret 0x8`, matching all 13 instructions and 51 bytes.
 */

#include "je_common.h"

class CGuiControl {
public:
    uint32_t m_nReserved;
};

class CGuiListItem {
public:
    uint8_t m_pad00[0x38];
    int     m_nItemCount;
};

class CGuiInventoryMenu {
public:
    uint8_t     m_pad00[0x4b8];
    CGuiControl m_primaryList;

    void SelectControl(CGuiControl* pControl, int bHighlight);
    void SetSelectedIndex(int nIndex);
    void OnListSelectionChanged(CGuiControl* pSender, CGuiListItem* pItem);
};

void CGuiInventoryMenu::OnListSelectionChanged(CGuiControl* pSender, CGuiListItem* pItem) {
    if (pSender != &m_primaryList) {
        if (pItem->m_nItemCount > 0) {
            SelectControl(pSender, 1);
        } else {
            SetSelectedIndex(-1);
        }
    }
}
