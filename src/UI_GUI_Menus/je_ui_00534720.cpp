// Function: je_ui_00534720
// Address:  0x00534720 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:45:04.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534720
/*
 * Notes:
 * Function sub_00534720 is a UI/menu-class method in UI_GUI_Menus.cpp. It behaves as a slot dispatcher: the caller hands in a pointer to a specific data slot (the member at offset 0x3250) plus a second dword argument that this path never reads (ret 0x8 cleans both). If the slot pointer equals &this->field_0x3250 the method asks the polymorphic helper at this+0x28 for resource id 0x1fc17, otherwise for 0x1fc5a; the helper is called through vtable slot 0 with the id as the only stack argument. The helper's return value goes to ECX for a following direct call, so it is a thiscall/fastcall-style continuation, and the final value is returned in EAX. Constants 0x1fc17/0x1fc5a look like resource or widget type identifiers. Layout used: Outer::pad0[0x28], Inner* inner at 0x28, int field3250 at 0x3250. The unused second parameter is typical for a family of handlers sharing one signature.
 */

#include "je_common.h"

struct Inner {
    virtual int Vfn(int id);
};

struct Outer {
    char pad0[0x28];
    Inner* inner;
    char pad1[0x3250 - 0x2c];
    int field3250;
    int Method(int* p, int unused);
};

extern "C" int __fastcall Helper(int x);

int Outer::Method(int* p, int unused)
{
    if (p == &field3250)
        return Helper(inner->Vfn(0x1fc17));
    return Helper(inner->Vfn(0x1fc5a));
}
