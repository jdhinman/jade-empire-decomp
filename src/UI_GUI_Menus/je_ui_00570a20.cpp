// Function: je_ui_00570a20
// Address:  0x00570a20 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:18.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570a20
/*
 * Notes:
 * Purpose: CGuiMenu::sub_00570a20 (UI_GUI_Menus.cpp) handles menu navigation/focus events for eventId == -1 or -3 (ignoring arg0). When the sub-widget at +0x2c is non-null and its virtual query at vtable +0x10 returns nonzero, the handler clears flag bit 0x400 in m_flags (+0x48) and checks whether the sign-extended int16_t selection index at +0x7e2 equals m_itemCount - 1 (+0x7b4). If at the last item, bit 0x400 remains clear and, for eventId == -1 only, virtual method vtable +0x08 (SetFocusControl) is invoked with &this->m_control113c (+0x113c) and 0. If not at the last item, bit 0x400 is set back in m_flags. When the sub-widget at +0x2c is null or inactive, only eventId == -1 acts: it invokes CUIControl::je_crt_00523a40(0, 1) on the embedded control at +0x2c4 and then calls vtable +0x08 with &this->m_control2c4 and 0.
 * 
 * Struct offsets: +0x00 vtable (vfunc +0x08 focus setter), +0x2c CUIWidget* (vfunc +0x10 activity check), +0x48 uint32_t m_flags (bit 10 / 0x400), +0x2c4 embedded CUIControl, +0x7b4 int32_t m_itemCount, +0x7e2 int16_t m_selectedIndex, +0x113c embedded CUIControl.
 * 
 * ABI & Codegen: Non-static __thiscall member function taking two 32-bit stack arguments (callee-cleanup ret 0x8) with ecx=this saved in esi and eventId in edi. Under MSVC .NET 2003 /O2, clearing m_flags &= ~0x400u compiles to `and BYTE PTR [esi+0x49], 0xfb`, while the compiler hoists `mov eax, DWORD PTR [esi+0x48]` before the boundary comparison and updates the else path with `or ah, 0x4` followed by `mov DWORD PTR [esi+0x48], eax`.
 * 
 * Edge cases: Any eventId other than -1 or -3 exits immediately without modifying flags or calling virtual methods; eventId == -3 updates bit 0x400 when the widget is active but never transfers focus; when m_itemCount == 0, m_itemCount - 1 evaluates to -1 and matches m_selectedIndex == -1 via int16_t sign extension.
 */

#include "je_common.h"

class CUIWidget {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual int IsActive();
};

class CUIControl {
public:
    uint32_t m_data;
    void je_crt_00523a40(int arg0, int arg1);
};

class CGuiMenu {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocusControl(void* pControl, int flag);

    uint8_t m_pad04[0x28];
    CUIWidget* m_pWidget;
    uint8_t m_pad30[0x18];
    uint32_t m_flags;
    uint8_t m_pad4C[0x278];
    CUIControl m_control2c4;
    uint8_t m_pad2C8[0x4EC];
    int32_t m_itemCount;
    uint8_t m_pad7B8[0x2A];
    int16_t m_selectedIndex;
    uint8_t m_pad7E4[0x958];
    CUIControl m_control113c;

    void sub_00570a20(int arg0, int eventId);
};

void CGuiMenu::sub_00570a20(int arg0, int eventId) {
    if (eventId == -1 || eventId == -3) {
        if (m_pWidget && m_pWidget->IsActive()) {
            m_flags &= ~0x400u;
            if (m_selectedIndex == m_itemCount - 1) {
                if (eventId == -1) {
                    SetFocusControl(&m_control113c, 0);
                }
            } else {
                m_flags |= 0x400u;
            }
        } else if (eventId == -1) {
            m_control2c4.je_crt_00523a40(0, 1);
            SetFocusControl(&m_control2c4, 0);
        }
    }
}
