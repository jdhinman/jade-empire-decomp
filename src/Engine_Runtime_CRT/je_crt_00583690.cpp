// Function: je_crt_00583690
// Address:  0x00583690 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:07.104Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583690
/*
 * Notes:
 * Purpose: Dispatches based on the second integer stack parameter (b), forwarding a mapped code (13 / 0xd when b is -1 or -3; 25 / 0x19 when b is 1 or 3) along with constant argument 1 to an embedded sub-object's virtual method. Struct offsets: The outer class embeds a polymorphic SubObj at offset +0x1684 (m_sub); its vtable pointer is loaded from [ecx+0x1684], ECX is adjusted by +0x1684, and slot 6 at vtable offset +0x18 (7th virtual function) is invoked. ABI & codegen rationale: Non-static __thiscall member method taking two 32-bit stack arguments (ret 0x8) and returning void. Under /O2 /Ob2, MSVC emits sibling tail-call optimization for m_sub.v6(...), overwriting [esp+0x4] and [esp+0x8] in-place and jumping directly via jmp DWORD PTR [reg+0x18]. Using an if/else-if chain avoids the switch jump table generated for range [-3, 3] and reproduces the exact cmp/je ordering, block layout, and eax/edx register selection. Edge cases: Values outside {-3, -1, 1, 3} skip the virtual call and return cleanly via ret 0x8 without dereferencing m_sub; the first parameter (a) is unused on all paths.
 */

#include "je_common.h"

struct SubObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(int a, int b);
};

class Outer {
public:
    uint8_t pad[0x1684];
    SubObj m_sub;
    void sub_00583690(int a, int b);
};

void Outer::sub_00583690(int a, int b) {
    if (b == -1 || b == -3) {
        m_sub.v6(13, 1);
    } else if (b == 1 || b == 3) {
        m_sub.v6(25, 1);
    }
}
