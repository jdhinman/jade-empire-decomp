// Function: je_anim_004fa990
// Address:  0x004fa990 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:10:53.723Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fa990
/*
 * Notes:
 * Purpose: lazy-init getter in the Animation_Skeleton TU — when the member pointer at +0x1c is null, a 3-arg member call on the global manager's +0x8 object runs with the CONSTANT as arg1 (push order puts it on top: f(0xNNN, &ga, &gb)), then the function returns the member at the varying offset (0xa0/0xa4/0xa8/0xb0 per sibling); when non-null it returns the same field directly. Codegen (MSVC .NET 2003 /O2): both paths end in `mov ecx,[esi+0x1c]; mov eax,[ecx+OFF]` — the member is RELOADED after the call on the init path (the call may have created it), which is why the guard cannot cache it in a local. thiscall member, 0 stack args, plain ret; this pinned in ESI. Quadruplet family differs only in const and field offset. Landed 100% on attempt 2 (arg-order fix).
 */

#include "je_common.h"
struct Obj47 { void f(int32_t c, void *a, void *b); };
extern struct G8 { unsigned char raw[0x8]; Obj47 *o8; } *g47;
extern int32_t g_a47;
extern int32_t g_b47;
struct SubA { unsigned char pad[0xb0]; int32_t fA; };
struct H59 {
    unsigned char raw[0x1c];
    SubA *m1c;
    int32_t m();
};
int32_t H59::m() {
    if (m1c == 0) {
        g47->o8->f(0x164, &g_a47, &g_b47);
    }
    return m1c->fA;
}
