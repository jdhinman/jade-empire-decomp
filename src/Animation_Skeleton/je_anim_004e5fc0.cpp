// Function: je_anim_004e5fc0
// Address:  0x004e5fc0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:45:17.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e5fc0
/*
 * Notes:
 * Purpose: 16-bit field forwarder in the Animation_Skeleton TU — loads the uint16 member at +0x2f0 (twin +0x2f2) and forwards it with two zero args to je_game_00669280. Codegen (MSVC .NET 2003 /O2): `mov ax,WORD PTR [ecx+0x2f0]` — a RAW 16-bit partial load with NO movzx/movsx: the uint16_t by-value param lets VC7 pass the un-extended half register because the callee's 16-bit consumer never reads the upper half; declaring the param int32_t forces movzx eax,WORD (71%). The callee is __stdcall (pops its 12 bytes): the caller has NO `add esp,0xc` after the call — a cdecl declaration adds it and costs the match. Thiscall member, 0 stack args, plain ret; ECX (this) is only the load base. Edge invariants: args 2/3 are literal 0; the partial load is intentional (don't 'fix' it with a cast). Twin pair je_anim_004e5fa0/004e5fc0 differ only in member offset; both land with this source.
 */

#include "je_common.h"
extern "C" {
void __stdcall je_game_00669280(uint16_t a, int32_t b, int32_t c);
}
struct H18 {
    unsigned char raw[0x2f2];
    uint16_t w;
    void m();
};
void H18::m() {
    je_game_00669280(w, 0, 0);
}
