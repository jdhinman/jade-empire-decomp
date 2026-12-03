// Function: je_render_005e79b0
// Address:  0x005e79b0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:50:46.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e79b0
/*
 * Notes:
 * Small VC7.1 accessor/mutator thunk matched byte-for-byte. Hook this single-instruction entry to intercept all readers (or the writer, for store thunks) of the underlying field without touching call sites; value semantics are pass-through and the engine relies on single-threaded update ordering here. The contiguous thunk family documents the renderer object/save-state layout offset by offset for modders.
 */

#include "je_common.h"

extern float g_f_05e79b0;

float sub_5e79b0()
{
    return g_f_05e79b0;
}
