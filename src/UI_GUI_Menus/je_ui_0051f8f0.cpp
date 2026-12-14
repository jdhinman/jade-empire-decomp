// Function: je_ui_0051f8f0
// Address:  0x0051f8f0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:03:06.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f8f0
/*
 * Notes:
 * Subsystem & Role:
 * CGuiListControl::SetSelectedIndex() is a UI control state-setter in UI_GUI_Menus.cpp. It updates the control's selected item index when a new non-negative index is supplied and triggers a virtual layout/redraw notification passing the control's embedded bounds rectangle.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 1 stack argument int nIndex at [esp+0x4], callee cleans 4 bytes via ret 0x4, void return).
 * - CGuiListControl layout:
 *   - +0x00: vftable pointer; slot 1 (byte offset +0x04) is OnInvalidateRect(CGuiRect*).
 *   - +0x04: CGuiRect m_Bounds (embedded control bounding rectangle).
 *   - +0x98: int m_nSelectedIndex (signed selection index).
 * 
 * Algorithm & Side Effects:
 * 1. Compares this->m_nSelectedIndex (+0x98) with nIndex; if unchanged, returns without side effects.
 * 2. Checks nIndex >= 0 (signed); if negative, returns without side effects.
 * 3. Stores nIndex into this->m_nSelectedIndex (+0x98) and invokes virtual slot +0x04 (OnInvalidateRect) with &this->m_Bounds (+0x04).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) performs both guards (cmp [ecx+0x98], eax; je ret and test eax, eax; jl ret), computes &m_Bounds via lea edx, [ecx+0x4], overwrites the incoming stack slot [esp+0x4] with edx, and tail-jumps directly through the vtable (jmp dword ptr [eax+0x4]) because both caller and callee share the 1-arg __thiscall ret 0x4 stack discipline.
 */

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

class CGuiListControl {
public:
    virtual void VSlot00() = 0;
    virtual void OnInvalidateRect(CGuiRect* pRect) = 0;

    void SetSelectedIndex(int nIndex);

    CGuiRect m_Bounds;
    unsigned char m_pad14[0x84];
    int m_nSelectedIndex;
};

void CGuiListControl::SetSelectedIndex(int nIndex) {
    if (m_nSelectedIndex != nIndex && nIndex >= 0) {
        m_nSelectedIndex = nIndex;
        OnInvalidateRect(&m_Bounds);
    }
}
