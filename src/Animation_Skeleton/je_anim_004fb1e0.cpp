// Function: je_anim_004fb1e0
// Address:  0x004fb1e0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:40:45.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb1e0
/*
 * Notes:
 * Purpose: guarded sub-object address getter in the Animation_Skeleton TU — loads the pointer member at +0x1b8 and returns the address of the +0x58 sub-object inside it, or null when the pointer is null. Codegen (MSVC .NET 2003 /O2) is the zero-first single-exit form: `mov ecx,[ecx+0x1b8]; xor eax,eax; test ecx,ecx; je ret; lea eax,[ecx+0x58]; ret` — the holder lives in ECX (the this-call register, reloaded from the member) because the result register EAX is pre-zeroed and the lea addresses off ECX. Spelling lesson: `if (s == 0) return 0; return &s->in;` gives eax-holder + jne + add (16.67%); the zero-initialized local assigned under the guard (`Inner58 *r = 0; S58 *s = p; if (s != 0) r = (Inner58*)((char*)s + 0x58); return r;`) is the ONLY form that reproduces xor-first + ecx-holder + lea. Edge invariants: no alignment trick — 0x58 is a raw byte offset into the pointed-to object; null member is the only failure mode. Landed 100% on attempt 4.
 */

#include "je_common.h"
struct Inner58 { unsigned char raw[0x58]; };
struct S58 { Inner58 in; };
struct H16 {
    unsigned char raw[0x1b8];
    S58 *p;
    Inner58 *get();
};
Inner58 *H16::get() {
    Inner58 *r = 0;
    S58 *s = p;
    if (s != 0) r = (Inner58 *)((char *)s + 0x58);
    return r;
}
