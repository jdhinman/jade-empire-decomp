// Function: je_anim_004fae00
// Address:  0x004fae00 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:52:12.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fae00
/*
 * Notes:
 * Purpose: teardown-then-notify method in the Animation_Skeleton TU — calls a free fastcall helper (je_crt_004d8a20, ECX=this, no stack args), then if the pointer member at +0x1b8 is non-null, addresses the +0x58 sub-object INSIDE the pointed-to struct and this-calls its method passing `this` as the single stack argument. Codegen (MSVC .NET 2003 /O2): the member pointer is held in EAX across the test (this is pinned in ESI from the entry), and the sub-object address is materialized with `lea ecx,[eax+0x58]` — spelling it as an embedded member (`struct H29S { unsigned char raw[0x58]; F58 f; };`) forces exactly that lea; declaring F58 at offset 0 and casting `(F58*)((char*)p+0x58)` instead let C2 pick ECX as the pointer holder (72.73%). thiscall member, 0 stack args, plain ret; the stack arg pushed before the sub-object call is the outer `this`. Edge invariants: null member skips only the notify; the helper runs unconditionally. Landed 100% on attempt 2.
 */

#include "je_common.h"
extern "C" {
void __fastcall je_crt_004d8a20(void *self);
}
struct F58 { void f(void *owner); };
struct H29S { unsigned char raw[0x58]; F58 f; };
struct H29 {
    unsigned char raw[0x1b8];
    H29S *p;
    void m();
};
void H29::m() {
    je_crt_004d8a20(this);
    H29S *s = p;
    if (s != 0) s->f.f(this);
}
