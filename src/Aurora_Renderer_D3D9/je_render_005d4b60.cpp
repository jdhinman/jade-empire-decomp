// Function: je_render_005d4b60
// Address:  0x005d4b60 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:29.250Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4b60
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp free __cdecl setter function (VA 0x005D4B60, 8 bytes, 0 callee-popped arguments), invoked by je_game_00497910. Purpose: unconditionally marks a global 1-byte renderer state/dirty boolean flag as enabled (1 / true) without accessing any struct or class instance offsets. ABI and codegen rationale: takes no parameters, uses no ECX this-pointer, and returns void, compiling under MSVC .NET 2003 (/O2 /Oy) directly to a 7-byte absolute memory store (`mov BYTE PTR ds:<addr>, 0x1`) followed by a 1-byte near return (`ret`), matching the 8-byte footprint and 0-byte stack delta. Edge cases: the write is unconditional, idempotent across repeated calls, and performs a single non-atomic byte store with no thread synchronization or pre-check.
 */

#include "je_common.h"

extern bool g_bRendererStateFlag;

void __cdecl sub_005d4b60() {
    g_bRendererStateFlag = true;
}
