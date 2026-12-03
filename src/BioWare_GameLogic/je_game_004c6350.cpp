// Function: je_game_004c6350
// Address:  0x004c6350 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:44:26.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6350
/*
 * Notes:
 * Address-of getter returning &this->member at +0x1e8 (lea eax,ecx+0x1e8). Matched VC7.1 codegen exactly (mov/lea/fld + ret, /Oy, this-in-ECX). This thunk is the canonical single-instruction observer for the field: hooking it intercepts every reader of the offset while writers stay untouched; the getter family captured around this address range maps the persistent game-object layout (offsets 0x520-0x1F44 span the save-state block). Read-only contract; value semantics unchanged by the caller.
 */

#include "je_common.h"

struct O_04c6350 {
    uint8_t raw[0x2000];
    uint32_t sub_4c6350();
};

uint32_t O_04c6350::sub_4c6350()
{
    return (uint32_t)(raw + 0x1e8);
}
