// Function: je_anim_004ff350
// Address:  0x004ff350 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:56:00.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff350
/*
 * Notes:
 * Purpose: global-object chain forwarder in the Animation_Skeleton TU — zero-extends the uint16 stack argument, this-calls a method on the embedded object at +0x18 of a global manager pointer (je_crt_004050b0) with (a1, 0), then this-calls the result (je_crt_00653f10, fastcall ECX) and returns its int32. Codegen (MSVC .NET 2003 /O2): `movzx eax,WORD [esp+0x4]` — the uint16_t param type is what produces the zero-extending partial load (int32_t param would push an unextended slot); the embedded member spelling (struct G45 { unsigned char raw[0x18]; Obj45 o; }) is what yields `mov ecx,ds:<global>; add ecx,0x18` instead of a pointer deref. stdcall free fn, 1 stack arg, ret 0x4; the second call is a pure tail-on-result thiscall (mov ecx,eax; call). Edge invariants: arg2 of get is literal 0; the chain assumes non-null global and non-null get result. Landed 100% first attempt.
 */

#include "je_common.h"
struct Obj45 { void *get(int32_t a, int32_t b); };
struct G45 { unsigned char raw[0x18]; Obj45 o; };
extern G45 *g45;
extern "C" {
int32_t __fastcall je_crt_00653f10(void *self);
}
int32_t __stdcall sub_004ff350(uint16_t a1) {
    void *r = g45->o.get(a1, 0);
    return je_crt_00653f10(r);
}
