// Function: je_anim_00455ba0
// Address:  0x00455ba0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:49:00.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00455ba0
/*
 * Notes:
 * Purpose: frame-local forwarder in the Animation_Skeleton TU — a cdecl free function that allocates a 12-byte stack frame (sub esp,0xc), takes the address of its uninitialized local (lea eax,[esp]), pushes that pointer as the single argument, calls je_anim_00455930, and deallocates. Calling convention: the caller is plain cdecl (no stack args, ret 0); the CALLEE is __stdcall — that is the whole trick: stdcall pops the 4-byte argument itself, so the caller's epilogue is add esp,0xc (frame only). Declaring the callee cdecl instead makes the caller add esp,0x10 (frame + arg) and caps the match at 83.33% with a single differing epilogue line. Edge invariants: the local is never initialized — the callee owns whatever it writes; frame size is exactly 12 bytes (uint32_t[3]); no alignment padding. Landed 100% on the second attempt (first probe had the callee convention wrong).
 */

#include "je_common.h"
extern "C" {
void __stdcall je_anim_00455930(uint32_t *t);
}
void __cdecl sub_00455ba0() {
    uint32_t t[3];
    je_anim_00455930(t);
}
