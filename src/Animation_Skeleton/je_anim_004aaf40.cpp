// Function: je_anim_004aaf40
// Address:  0x004aaf40 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:48:14.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf40
/*
 * Notes:
 * Purpose: branchless zero-test selector in the Animation_Skeleton TU — vptr load + vcall slot 0x88 (the 34th declared virtual; 3 dummy virtuals d0..d33 pad the vtable so the target lands at 0x88/4), result converted to 0/1 without branches. Codegen (MSVC .NET 2003 /O2): neg eax / sbb eax,eax / neg eax = VC7 branchless bool idiom (CF from neg feeds sbb). thiscall member, 0 stack args, plain ret; receiver vptr walked from ECX. Invariants: result exactly 0 or 1; no null check. Twin of landed je_anim_004aaf10 (slot 0x7c) — one extra declaration shifts the slot and the codegen is byte-identical.
 */

#include "je_common.h"
struct V32o {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual int32_t m88();
};
struct H12 {
    unsigned char raw[4];
    int32_t f();
};
int32_t H12::f() {
    V32o *v = (V32o *)raw;
    int32_t r = v->m88();
    return r != 0;
}
