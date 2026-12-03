// Function: je_anim_004faaa0
// Address:  0x004faaa0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:46:48.250Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004faaa0
/*
 * Notes:
 * Address-of getter +0x160. Matched VC7.1 /O2 codegen exactly (single-instruction body, this-in-ECX or cdecl, /Oy frameless). This thunk is the canonical observer for the underlying field/value: hooking it intercepts every reader without touching writers, and it lets a mod redirect or clamp the value per-callsite-group. Value semantics are pass-through; no locking — the engine is single-threaded here, so readers rely on the enclosing update ordering. The accessor family across this address range documents the class save-state layout offset by offset.
 */

#include "je_common.h"

struct A_04faaa0 {
    uint8_t raw[0x4000];
    uint32_t sub_4faaa0();
};

uint32_t A_04faaa0::sub_4faaa0()
{
    return (uint32_t)(raw + 0x160);
}
