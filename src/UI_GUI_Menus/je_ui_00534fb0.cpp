// Function: je_ui_00534fb0
// Address:  0x00534fb0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:38:17.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534fb0
/*
 * Notes:
 * Role and Subsystem:
 * CPanelAmulet2::OnPreviousSlotButton is a __thiscall GUI button callback in .\cpanelamulet2.cpp (UI_GUI_Menus.cpp, Dragon Amulet gem configuration screen). It cycles the currently selected amulet slot backward across the four slots (0..3) with wrap-around and updates the panel display via SelectSlot (0x00534570).
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CPanelAmulet2 panel instance storing m_nSelectedSlot (signed 32-bit integer, 0..3) at byte offset +0x3D60.
 * - pControl ([esp+0x4]): unused originating GUI control pointer from the standard two-argument button event handler signature.
 * - nEventState ([esp+0x8]): signed 32-bit event state/press indicator; only values > 0 trigger slot cycling.
 * 
 * Algorithm and Side Effects:
 * 1. Checks if nEventState > 0 (`cmp DWORD PTR [esp+0x8], 0; jle ret`).
 * 2. Decrements m_nSelectedSlot in-place (`add DWORD PTR [ecx+0x3d60], -1`).
 * 3. If the decremented result is negative (`jns` not taken), wraps m_nSelectedSlot to 3.
 * 4. Loads the updated m_nSelectedSlot and invokes this->SelectSlot(m_nSelectedSlot) (0x00534570) to refresh the amulet UI highlight and gem details.
 * 
 * Edge Cases and Compiler Codegen:
 * Events with nEventState <= 0 (e.g., button release or hover) are ignored with no state changes. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the decrement and sign test fuse into `add DWORD PTR [ecx+0x3d60], 0xffffffff` followed directly by `jns`, requiring no callee-saved registers or stack frame and cleaning 8 bytes with `ret 0x8`.
 */

#include "je_common.h"

class CPanelAmulet2 {
public:
    unsigned char m_pad00[0x3D60];
    int32_t m_nSelectedSlot;

    void SelectSlot(int32_t nSlot);
    void OnPreviousSlotButton(void* pControl, int32_t nEventState);
};

void CPanelAmulet2::OnPreviousSlotButton(void* pControl, int32_t nEventState) {
    (void)pControl;
    if (nEventState > 0) {
        m_nSelectedSlot--;
        if (m_nSelectedSlot < 0) {
            m_nSelectedSlot = 3;
        }
        SelectSlot(m_nSelectedSlot);
    }
}
