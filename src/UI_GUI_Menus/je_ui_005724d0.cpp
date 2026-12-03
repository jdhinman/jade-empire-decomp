// Function: je_ui_005724d0
// Address:  0x005724d0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:18.049Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005724d0
/*
 * Notes:
 * UIGuiMenu::sub_005724d0 (UI_GUI_Menus.cpp, 0x005724d0, 142 bytes) is a __thiscall menu navigation/focus handler taking (UIControl* pControl, int nAction) with callee-cleanup ret 0x8. It first queries whether the source control or its child sub-control at UIControl+0x28 has active/scrollable state via two virtual calls: pControl->vtable[0x5c]() and, if zero, pControl->m_pSubControl->vtable[0x10](). It then filters for navigation actions 1 or 3 (e.g., primary up/down wrap or focus transition). When triggered, it unconditionally clears bit 10 (0x400) of the menu flags field at this+0x48 (compiled by MSVC 2003 as `and byte ptr [esi+0x49], 0xfb`). If the control query returned zero and nAction == 1, it selects the last entry of the embedded list control at this+0xef0 via je_crt_00523a40(m_nItemCount - 1, 0) using the count at this+0x13e0, and transfers menu focus to &this->m_listControl via this->vtable[0x08](&m_listControl, 0). Otherwise, if the 16-bit state field at this+0x140e is zero and nAction == 1, focus moves to the embedded control at this+0xd4 via this->vtable[0x08](&m_topControl, 0); if this+0x140e is non-zero, bit 10 (0x400) of this+0x48 is re-enabled (`or ch, 0x4; mov [esi+0x48], ecx`). Edge cases: actions other than 1 or 3 return immediately without modifying flags or focus; action 3 updates the 0x400 flag bit without changing focus or list selection. Codegen note: ordering the branches as `if (!nResult)` and `else if (m_nState140E == 0)` lets MSVC 2003 propagate known register values (`eax == 0`, `edx == 1`) into `push eax` and `sub eax, edx`, matching all 56 instructions with zero diffs.
 */

#include "je_common.h"

struct UISubControl {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual int VFunc10();
};

struct UIControl {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual int VFunc5C();

    uint8_t m_pad04[0x24];
    UISubControl* m_pSubControl;
};

struct UIListControl {
    void SelectItem(int nIndex, int nFlag);
};

struct UIGuiMenu {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocusControl(void* pControl, int nFlag);

    uint8_t m_pad04[0x44];
    uint32_t m_nFlags;
    uint8_t m_pad4C[0x88];
    uint8_t m_topControl[0xE1C];
    UIListControl m_listControl;
    uint8_t m_padEF1[0x4EF];
    int m_nItemCount;
    uint8_t m_pad13E4[0x2A];
    int16_t m_nState140E;

    void sub_005724d0(UIControl* pControl, int nAction);
};

void UIGuiMenu::sub_005724d0(UIControl* pControl, int nAction) {
    int nResult = pControl->VFunc5C();
    if (!nResult) {
        nResult = pControl->m_pSubControl->VFunc10();
    }
    if (nAction == 1 || nAction == 3) {
        m_nFlags &= ~0x400u;
        if (!nResult) {
            if (nAction == 1) {
                m_listControl.SelectItem(m_nItemCount - 1, 0);
                SetFocusControl(&m_listControl, 0);
            }
        } else if (m_nState140E == 0) {
            if (nAction == 1) {
                SetFocusControl(&m_topControl, 0);
            }
        } else {
            m_nFlags |= 0x400u;
        }
    }
}
