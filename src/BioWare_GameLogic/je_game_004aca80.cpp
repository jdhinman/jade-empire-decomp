// Function: je_game_004aca80
// Address:  0x004aca80 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:53.429Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004aca80
/*
 * Notes:
 * stdcall thunk that forwards/returns the first float parameter (second dword unused). Typical float-conversion passthrough emitted for an inlined conversion wrapper; every call site pays a call instead of an fld — hooking it lets mods rescale that class of float arguments globally.
 */

#include "je_common.h"

float __stdcall sub_004aca80(float a, uint32_t b)
{
    return a;
}
