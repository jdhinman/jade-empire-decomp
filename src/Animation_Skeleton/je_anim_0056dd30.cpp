// Function: je_anim_0056dd30
// Address:  0x0056dd30 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:59:36.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056dd30
/*
 * Notes:
 * Purpose: dual bitfield write in the Animation_Skeleton TU — bit 1 of two dwords at +0xa54 and +0xc44 is set (or cleared) from bit 0 of the argument. Codegen (MSVC .NET 2003 /O2): the shared sub-expression `(a1 & 1) << 1` is computed ONCE into EAX (and eax,1; add eax,eax) and OR-ed into both masked loads; each store pair is `and edx,0xfffffffd` (clear bit1) then `or edx,eax`. Spelling lesson: name the bit value in a local (int32_t b = ...) so C2 CSEs it across both statements; inlining `(a1&1)<<1` twice re-materializes it per store. Bitfield-of-dword idiom: (f & ~mask) | v is the exact and/or spelling. thiscall member, 1 stack arg, ret 0x4. Edge invariants: other bits of both dwords preserved; order is a54 then c44. Landed 100% first attempt.
 */

#include "je_common.h"
struct H46B {
    unsigned char raw[0xa54];
    int32_t a54;
    unsigned char pad[0x1ec];
    int32_t c44;
    void m(int32_t a1);
};
void H46B::m(int32_t a1) {
    int32_t b = (a1 & 1) << 1;
    a54 = (a54 & ~2) | b;
    c44 = (c44 & ~2) | b;
}
