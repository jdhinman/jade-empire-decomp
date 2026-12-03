// Function: je_ui_00570990
// Address:  0x00570990 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:25:38.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570990
/*
 * Notes:
 * Purpose: Menu event/focus handler in UI_GUI_Menus.cpp (CGuiMenu::sub_00570990) reacting to eventType 1 or 3 to update menu flag bit 0x400 and route UI focus between an alternate control and a list control.
 * 
 * Struct Offsets (CGuiMenu):
 * - +0x00: vptr (vtable+0x08 = virtual void SetFocus(void* ctrl, int flags)).
 * - +0x2c: IGuiPanel* m_pSubPanel (vtable+0x10 = virtual int IsActive(), tested against 0).
 * - +0x48: uint32_t m_flags (bit 10 / 0x400, i.e., bit 2 of byte +0x49, tracks sub-panel active state).
 * - +0x2c4: CListControl m_listControl (embedded control; callee je_crt_00523a40(int index, int flag) is a __thiscall method selecting index m_itemCount - 1 with flag 1).
 * - +0x7b4: int32_t m_itemCount (entry count used to compute last index m_itemCount - 1).
 * - +0x7e2: int16_t m_w7e2 (16-bit counter/flag; nonzero restores bit 0x400 instead of focusing m_altControl).
 * - +0x113c: m_altControl (embedded control focused when sub-panel is active, m_w7e2 == 0, and eventType == 1).
 * 
 * ABI & Codegen Rationale:
 * - Standard MSVC 2003 __thiscall member function (ecx = this, unused first stack parameter sender at [esp+0xC], eventType at [esp+0x10], callee-cleanup ret 0x8). No local objects with destructors exist, so /EHsc emits no SEH frame.
 * - Writing if (m_w7e2 == 0) { if (eventType == 1) SetFocus(&m_altControl, 0); } else { m_flags |= 0x400u; } matches MSVC 13.10.3077 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) block ordering (jne to else), byte-level clear optimization (and BYTE PTR [esi+0x49], 0xfb), hoisted DWORD load before jne (mov eax, [esi+0x48]), and high-byte set (or ah, 0x4).
 * 
 * Edge Cases:
 * - Event types other than 1 and 3 return immediately with no side effects.
 * - Event type 3 updates m_flags bit 0x400 when m_pSubPanel is active, but never invokes je_crt_00523a40 or SetFocus.
 * - If m_pSubPanel is null or IsActive() returns 0, event type 1 passes m_itemCount - 1 directly to je_crt_00523a40 without clamping (passing -1 if m_itemCount is 0) before focusing m_listControl.
 */

#include "je_common.h"

struct IGuiPanel {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual int IsActive();
};

struct CListControl {
    void je_crt_00523a40(int index, int flag);
};

struct CGuiMenu {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void SetFocus(void* ctrl, int flags);

    uint8_t pad_04[0x28];
    IGuiPanel* m_pSubPanel;
    uint8_t pad_30[0x18];
    uint32_t m_flags;
    uint8_t pad_4c[0x278];
    CListControl m_listControl;
    uint8_t pad_2c5[0x4ef];
    int32_t m_itemCount;
    uint8_t pad_7b8[0x2a];
    int16_t m_w7e2;
    uint8_t pad_7e4[0x958];
    uint8_t m_altControl[4];

    void sub_00570990(void* sender, int eventType);
};

void CGuiMenu::sub_00570990(void* sender, int eventType) {
    if (eventType != 1 && eventType != 3) {
        return;
    }
    if (m_pSubPanel != 0 && m_pSubPanel->IsActive()) {
        m_flags &= ~0x400u;
        if (m_w7e2 == 0) {
            if (eventType == 1) {
                SetFocus(&m_altControl, 0);
            }
        } else {
            m_flags |= 0x400u;
        }
    } else if (eventType == 1) {
        m_listControl.je_crt_00523a40(m_itemCount - 1, 1);
        SetFocus(&m_listControl, 0);
    }
}
