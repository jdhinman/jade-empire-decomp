// Function: je_ui_0052b8d0
// Address:  0x0052b8d0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T13:49:03.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052b8d0
/*
 * Notes:
 * sub_0052b8d0 in UI_GUI_Menus.cpp is a UI menu setter-and-forward thunk (27 bytes). It takes an int from the caller, stores it at this+0xC8 (likely the selected value or control id for the menu object), then derives a 0/1 flag from bit 1 of the dword at this+0x48 via (m48 >> 1) & 1 and tail-calls the virtual at vtable+0x3C with that flag, reusing the incoming stack slot for the outgoing argument. No return value, no frame, no error paths; the single caller at 005653b0 passes the value through. For modders: hooking the vtable slot at +0x3C on this menu class intercepts every change with the derived flag, while patching the store at +0xC8 changes persisted state without affecting the forwarded flag. The shift must stay unsigned (shr, not sar) and the virtual must remain the 16th slot (index 15); moving vtable entries breaks the jmp target. Tail-call keeps stack balanced because the callee virtual cleans the reused slot.
 */

struct UIMenuProxy {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(int bit);
    char _pad04[0x48 - 4];
    unsigned int m48;
    char _pad4C[0xC8 - 0x4C];
    int mc8;
};
void __fastcall sub_0052b8d0(UIMenuProxy *self, int, int v) {
    self->mc8 = v;
    int bit = (self->m48 >> 1) & 1;
    self->v15(bit);
}
