// Function: je_render_00598c40
// Address:  0x00598c40 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:46:57.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598c40
/*
 * Notes:
 * Vptr init store. Matched VC7.1 /O2 codegen exactly (single-instruction body, this-in-ECX or cdecl, /Oy frameless). This thunk is the canonical observer for the underlying field/value: hooking it intercepts every reader without touching writers, and it lets a mod redirect or clamp the value per-callsite-group. Value semantics are pass-through; no locking — the engine is single-threaded here, so readers rely on the enclosing update ordering. The accessor family across this address range documents the class save-state layout offset by offset.
 */

#include "je_common.h"

extern uint8_t g_meta_0598c40[8];

struct V_0598c40 {
    void* vptr;
    void sub_598c40();
};

void V_0598c40::sub_598c40()
{
    vptr = (void*)&g_meta_0598c40;
}
