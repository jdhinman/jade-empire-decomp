// Function: je_crt_00554930
// Address:  0x00554930 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:37.001Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554930
/*
 * Notes:
 * Purpose: Member function sub_00554930 dispatches a virtual method call on an embedded sub-object based on the second integer argument (mode), while ignoring the first stack parameter. Struct offsets: The outer class embeds SubObj at byte offset +0xd9c (3484). SubObj has a vtable pointer at +0x0 and invokes virtual slot +0x18 (vtable index 6), passing two integer arguments: (13, 1) when mode is -1 or -3, and (25, 1) when mode is 1 or 3. ABI and codegen rationale: Declared as a non-static C++ member function so MSVC 2003 emits __thiscall with callee stack cleanup (ret 0x8) without using the reserved __thiscall keyword. Using chained if/else-if rather than switch prevents MSVC /O2 from emitting a 7-entry jump table across [-3, 3] and triggers sibling tail-call optimization: the compiler adjusts ECX by +0xd9c, overwrites [esp+0x4] and [esp+0x8] in place, and tail-jumps via jmp DWORD PTR [reg+0x18] (using EAX for the 0x19 path and EDX for the 0xd path). Edge cases: Any mode value other than -3, -1, 1, or 3 takes no action and returns cleanly via ret 0x8; the first stack argument is completely unused.
 */

#include "je_common.h"

struct SubObj {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(int a, int b);
};

class TargetClass {
public:
    uint8_t pad[0xd9c];
    SubObj m_sub;

    void sub_00554930(int unused, int mode);
};

void TargetClass::sub_00554930(int unused, int mode) {
    if (mode == -1 || mode == -3) {
        m_sub.vf6(13, 1);
    } else if (mode == 1 || mode == 3) {
        m_sub.vf6(25, 1);
    }
}
