// Function: je_game_004d77a0
// Address:  0x004d77a0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:44:34.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d77a0
/*
 * Notes:
 * Returns the float member at +0x1f44 on x87 ST(0) per VC7.1 float ABI. Matched VC7.1 codegen exactly (mov/lea/fld + ret, /Oy, this-in-ECX). This thunk is the canonical single-instruction observer for the field: hooking it intercepts every reader of the offset while writers stay untouched; the getter family captured around this address range maps the persistent game-object layout (offsets 0x520-0x1F44 span the save-state block). Read-only contract; value semantics unchanged by the caller.
 */

#include "je_common.h"

struct O_04d77a0 {
    uint8_t raw[0x2000];
    float sub_4d77a0();
};

float O_04d77a0::sub_4d77a0()
{
    return *(const float *)(raw + 0x1f44);
}
