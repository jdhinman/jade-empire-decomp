// Function: je_render_005990c0
// Address:  0x005990c0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:46:58.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005990c0
/*
 * Notes:
 * Byte/add accessor. Matched VC7.1 /O2 codegen exactly (single-instruction body, this-in-ECX or cdecl, /Oy frameless). This thunk is the canonical observer for the underlying field/value: hooking it intercepts every reader without touching writers, and it lets a mod redirect or clamp the value per-callsite-group. Value semantics are pass-through; no locking — the engine is single-threaded here, so readers rely on the enclosing update ordering. The accessor family across this address range documents the class save-state layout offset by offset.
 */

#include "je_common.h"

struct BY_05990c0 {
    uint8_t raw[0x4000];
    uint8_t sub_5990c0();
};

uint8_t BY_05990c0::sub_5990c0()
{
    return raw[0xb0];
}
