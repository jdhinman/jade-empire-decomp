// Function: je_anim_004fee70
// Address:  0x004fee70 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:49:24.053Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fee70
/*
 * Notes:
 * Purpose: guarded virtual dispatch through a member interface pointer in the Animation_Skeleton TU — when the pointer member at +0x40 is non-null, its vtable slot 0x8c (the 35th declared virtual, reached by padding d0..d34) is called with (a1, 3); when null the call is skipped and the function returns void. Codegen (MSVC .NET 2003 /O2): the null test is a MEMORY compare (`cmp DWORD PTR [ecx+0x40],0; je epilogue`) — VC7 tests the member in place; binding it to a local first (`V35o *o = m40;`) collapses the test to `test ecx,ecx` after a register load (77.78%) because the local lets C2 keep the value in ECX. The taken path then reloads the member into ECX as the thiscall base and walks its vptr (`mov ecx,[ecx+0x40]; mov eax,[ecx]`) with args pushed right-to-left (push 3 then push edx=a1). thiscall member, 1 stack arg, ret 0x4. Edge invariants: null member is the only skip condition; slot index is positional (pad count decides), arg2 is the literal 3. Landed 100% on attempt 3.
 */

#include "je_common.h"
struct V35o {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34();
    virtual void f(int32_t a, int32_t b);
};
struct H27C {
    unsigned char raw[0x40];
    V35o *m40;
    void m(int32_t a1);
};
void H27C::m(int32_t a1) {
    if (m40 != 0) m40->f(a1, 3);
}
