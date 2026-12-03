// Function: je_game_0068e800
// Address:  0x0068e800 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:17:23.098Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e800
/*
 * Notes:
 * Small frameless method (18 bytes) with EBP omission (/Oy). this in ECX stored to ESI; calls a no-arg helper (call <rel>), writes a global vtable address to *this (mov [esi],<addr>), returns this in EAX. __fastcall with one pointer arg produces identical __thiscall codegen for zero stack args. No stack frame, no EBP usage, consistent with /O2 /Oy optimization.
 */

extern "C" void InitFunc();
extern void* g_vtable;

extern "C" void* __fastcall sub_0068e800(void* self) {
    InitFunc();
    *(void**)self = &g_vtable;
    return self;
}
