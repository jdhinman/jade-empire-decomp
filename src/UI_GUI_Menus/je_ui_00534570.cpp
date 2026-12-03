// Function: je_ui_00534570
// Address:  0x00534570 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:05.727Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534570
/*
 * Notes:
 * Purpose: Member helper in UI_GUI_Menus.cpp that selects one of four embedded 0x2c4-byte (708-byte) menu slot sub-objects by integer index and passes its address along with flag 0 to the object's own virtual method at vtable offset 0x8 (slot 2). Struct offsets: The class vftable pointer sits at 0x00, and the four contiguous sub-objects start at this+0x3250 (case 0), this+0x3514 (case 1), this+0x37d8 (case 2), and this+0x3a9c (default), spaced exactly 0x2c4 bytes apart. ABI & codegen rationale: Uses __thiscall (this in ECX, 1 stack arg cleaned via ret 0x4). MSVC .NET 2003 lowers the switch statement into a destructive sub eax, 0 / sub eax, 1 / sub eax, 1 chain, hoists the shared push 0x0 ahead of the first branch, and schedules mov eax, DWORD PTR [ecx] prior to the third je. Edge cases: Any index outside {0, 1, 2} (negative values or >= 3) falls through to default (this+0x3a9c); assumes valid this and vftable.
 */

#include "je_common.h"

struct UIMenuSlot {
    uint8_t data[0x2c4];
};

class CUIMenu {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2(UIMenuSlot* slot, int flag);

    void sub_00534570(int index);

    uint8_t m_pad[0x3250 - 4];
    UIMenuSlot m_slot0;
    UIMenuSlot m_slot1;
    UIMenuSlot m_slot2;
    UIMenuSlot m_slot3;
};

void CUIMenu::sub_00534570(int index) {
    switch (index) {
    case 0:
        VFunc2(&m_slot0, 0);
        break;
    case 1:
        VFunc2(&m_slot1, 0);
        break;
    case 2:
        VFunc2(&m_slot2, 0);
        break;
    default:
        VFunc2(&m_slot3, 0);
        break;
    }
}
