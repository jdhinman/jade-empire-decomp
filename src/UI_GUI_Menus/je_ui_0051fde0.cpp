// Function: je_ui_0051fde0
// Address:  0x0051fde0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:00:16.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051fde0
/*
 * Notes:
 * `CGuiListBox::SetSelectedIndex` (VA `0x0051fde0`, 56 bytes, `UI_GUI_Menus.cpp`) updates the currently selected item index of a GUI list widget, records its scroll/highlight flag bit, and dispatches a virtual change notification when the selection changes to a valid non-negative index.
 * 
 * ### Parameters & Struct Layout
 * - ABI: `__thiscall` (`this` in `ecx`, 2 stack args `int nIndex` at `[esp+0x04]` and `bool bScrollToSelection` at `[esp+0x08]`, callee cleanup `ret 0x8`).
 * - `this+0x00`: vtable pointer; virtual slot `+0x04` is `NotifySelectionChanged(SGuiWidgetInfo*)`.
 * - `this+0x04`: `SGuiWidgetInfo m_WidgetInfo` — embedded widget descriptor block passed by pointer to the notification callback.
 * - `this+0x98`: `int m_nSelectedIndex` — current list selection index.
 * - `this+0xB0`: 32-bit packed flags bitfield; bit 1 (`0x02`) is `m_bScrollToSelection`.
 * 
 * ### Behavior & Edge Cases
 * - Performs an early no-op return if `nIndex == m_nSelectedIndex` or `nIndex < 0` (preserving negative sentinel indices like `-1` without firing spurious UI notifications).
 * - Otherwise stores `m_nSelectedIndex = nIndex`, updates bit 1 of the flags word at `+0xB0` to `bScrollToSelection`, and invokes `NotifySelectionChanged(&m_WidgetInfo)`.
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy`: the 1-bit bitfield write at `+0xB0` bit 1 lowers to the branchless read-modify-write sequence `movzx eax, BYTE PTR [esp+0x8]; add eax, eax; xor eax, [ecx+0xb0]; and eax, 0x2; xor [ecx+0xb0], eax`, with no stack frame or callee-saved spills.
 */

struct SGuiWidgetInfo {
    unsigned char m_pad00[0x94];
};

class CGuiListBox {
public:
    virtual void Slot00();
    virtual void NotifySelectionChanged(SGuiWidgetInfo* pWidgetInfo);

    void SetSelectedIndex(int nIndex, bool bScrollToSelection);

    SGuiWidgetInfo m_WidgetInfo;           // +0x04
    int m_nSelectedIndex;                  // +0x98
    unsigned char m_pad9C[0x14];
    unsigned int m_bFlag0 : 1;             // +0xb0 bit 0
    unsigned int m_bScrollToSelection : 1; // +0xb0 bit 1
};

void CGuiListBox::SetSelectedIndex(int nIndex, bool bScrollToSelection) {
    if (m_nSelectedIndex != nIndex && nIndex >= 0) {
        m_nSelectedIndex = nIndex;
        m_bScrollToSelection = bScrollToSelection;
        NotifySelectionChanged(&m_WidgetInfo);
    }
}
