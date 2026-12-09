// Function: je_anim_004a7100
// Address:  0x004a7100 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:01:12.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7100
/*
 * Notes:
 * Purpose: guarded query in the Animation_Skeleton TU — when the member at +0x94 is zero the function returns 0; otherwise it takes the address of a local initialized to -1 (parked in the push-ecx anchor slot: push ecx; mov [esp],-1 BEFORE the branch), this-calls a declared-only member with that address, and returns the branchless 0/1 selector (neg; sbb eax,eax; neg) of the result. Codegen (MSVC .NET 2003 /O2): zero path = xor eax,eax; pop ecx; ret 0x4; hot path = lea eax,[esp]; push eax; call; neg/sbb/neg. The 1 stack arg (unused) is what makes the epilogue ret 0x4 instead of ret — a 0-arg spelling costs both ret lines. thiscall member, 1 stack arg, ret 0x4. Edge invariants: &x always points at the -1 sentinel; m94==0 short-circuits without touching the callee. Landed 100% on attempt 5.
 */

#include "je_common.h"
struct H42 {
    unsigned char raw[0x94];
    int32_t m94;
    int32_t g(int32_t *p);
    int32_t m(int32_t a1);
};
int32_t H42::m(int32_t a1) {
    int32_t x = -1;
    if (m94 == 0) return 0;
    int32_t r = g(&x);
    return r != 0;
}
