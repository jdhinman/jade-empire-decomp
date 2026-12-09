// Function: je_anim_005381c0
// Address:  0x005381c0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:59:31.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_005381c0
/*
 * Notes:
 * Purpose: reentrancy guard in the Animation_Skeleton TU — a free __stdcall function that saves a module global into ESI (push esi / mov esi,ds:<addr>), zeroes a second global for the duration of a stdcall callee (je_crt_0051c9c0, arg pushed cdecl-style right-to-left), restores the saved global after the call (mov ds:<addr>,esi), and returns the callee result unchanged in EAX. Codegen (MSVC .NET 2003 /O2): the save/restore pair brackets the call with no frame at all — the global is the only state; pop esi restores the pin, ret 0x4 cleans the caller's single stack arg. Edge invariants: the zeroed global is a reentrancy flag (0 = inside-call); the saved global is whatever the caller left; the callee sees the argument unmodified. Landed 100% first attempt.
 */

#include "je_common.h"
extern "C" {
int32_t __stdcall je_crt_0051c9c0(int32_t a);
}
extern int32_t g5381_g1;
extern int32_t g5381_g2;
int32_t __stdcall sub_005381c0(int32_t a1) {
    int32_t t = g5381_g1;
    g5381_g2 = 0;
    int32_t r = je_crt_0051c9c0(a1);
    g5381_g2 = t;
    return r;
}
