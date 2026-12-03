// Function: je_ui_00533c80
// Address:  0x00533c80 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:20.645Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00533c80
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall method ParentMenu::sub_00533c80 (VA 0x00533C80, 139 bytes, 42 instructions, ret 0x4) instantiates, registers, and activates a child UI menu object. Struct layout and offsets: ParentMenu stores the child pointer SubMenu* m_pSubMenu at offset +0x70 and exposes RegisterSubMenu(SubMenu*, int32_t, int32_t) (je_ui_0051d6e0). SubMenu has total size 0x3140 bytes with its vtable pointer at +0x00 (slot index 15 / offset +0x3c is the virtual activation callback OnActivate(uint32_t)), a 32-bit flags word m_nFlags at +0x48 (bit 1 extracted via (m_nFlags >> 1) & 1), and a 32-bit state/active flag m_nFieldD0 at +0xd0 set to 1. ABI and codegen rationale: compiled with MSVC .NET 2003 /EHsc, `new SubMenu(this, param)` emits a standard fs:0x0 SEH frame with try-level 0 wrapping the constructor call (je_crt_00588af0) after operator new(0x3140) (je_crt_006b27aa) so that allocated memory is freed if construction throws, then resets try-level to -1 as m_pSubMenu is assigned and passed with flags (1, 1) to RegisterSubMenu. Using inline SubMenu::Activate() ensures m_pSubMenu ([esi+0x70]) is reloaded only once into ecx after the registration call, allowing the compiler to read m_nFlags (+0x48) into eax, fetch the vtable into edx, and schedule the non-aliasing store [ecx+0xd0] = 1 directly before the indirect virtual call. Edge cases: if operator new returns NULL, the constructor is bypassed and NULL is stored at +0x70 and passed to RegisterSubMenu, after which Activate() dereferences m_pSubMenu without a null check (assuming registration does not fail or repopulate it). Modders customizing or subclassing this 0x3140-byte menu must preserve vtable slot +0x3c, flag bit 1 at +0x48, and the active dword at +0xd0.
 */

#include "je_common.h"

class ParentMenu;

class SubMenu {
public:
    SubMenu(ParentMenu *parent, int32_t param);

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void OnActivate(uint32_t flag);

    void Activate() {
        m_nFieldD0 = 1;
        OnActivate((m_nFlags >> 1) & 1);
    }

    uint8_t m_pad04[0x44];
    uint32_t m_nFlags;
    uint8_t m_pad4c[0x84];
    uint32_t m_nFieldD0;
    uint8_t m_padD4[0x306c];
};

class ParentMenu {
public:
    uint8_t m_pad00[0x70];
    SubMenu *m_pSubMenu;

    void RegisterSubMenu(SubMenu *subMenu, int32_t flagA, int32_t flagB);
    void sub_00533c80(int32_t param);
};

void ParentMenu::sub_00533c80(int32_t param) {
    m_pSubMenu = new SubMenu(this, param);
    RegisterSubMenu(m_pSubMenu, 1, 1);
    m_pSubMenu->Activate();
}
