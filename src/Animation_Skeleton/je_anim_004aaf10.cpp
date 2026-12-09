// Function: je_anim_004aaf10
// Address:  0x004aaf10 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:47:51.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf10
/*
 * Notes:
 * Purpose: branchless zero-test selector in the Animation_Skeleton TU — loads the object vptr, invokes virtual slot 0x7c (the 31st declared virtual, reached by padding 31 dummy virtuals d0..d30 so the target lands at byte offset 0x7c/4), and converts the int32 result to 0/1 WITHOUT branches. Codegen (MSVC .NET 2003 /O2): `neg eax; sbb eax,eax; neg eax` — neg sets CF=(r!=0), sbb eax,eax yields -CF, the second neg restores 0/1; VC7's branchless bool idiom, matched by the plain spelling `return r != 0;` in a value context. Calling convention: __thiscall member, 0 stack args, plain ret; the vcall walks the vptr already in ECX (mov eax,[ecx] then call [eax+off]). Edge invariants: result is exactly 0 or 1 (never the raw value); no null check on the receiver. Family note: siblings je_anim_004aaf20/004aaf30/004aaf40 are byte-identical except the slot offset (0x80/0x84/0x88) — the same source with the target virtual moved one declaration later lands all four (twin mining). Landed 100% on first attempt for slot 0x7c.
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
    virtual int32_t m7c();
};
struct H12 {
    unsigned char raw[4];
    int32_t f();
};
int32_t H12::f() {
    V32o *v = (V32o *)raw;
    int32_t r = v->m7c();
    return r != 0;
}
