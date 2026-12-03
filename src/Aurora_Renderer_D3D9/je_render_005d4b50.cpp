// Function: je_render_005d4b50
// Address:  0x005d4b50 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:20.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4b50
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper function (VA 0x005D4B50, 8 bytes, 0 callee-popped stack arguments) that unconditionally clears a single global 1-byte boolean state flag to false (0x00) and returns immediately. Because it writes directly to a global byte address (`mov BYTE PTR ds:<addr>, 0x0; ret`) without touching ECX, stack parameters, or any struct member offsets, no object pointer or stack frame setup is generated under MSVC .NET 2003 (/O2 /Oy). Invoked from je_game_00409300 and je_crt_0040c5c0 (e.g., renderer state teardown, device reset, or CRT exit cleanup); the write is idempotent and has no failure or null-pointer edge cases.
 */

#include "je_common.h"

extern bool g_bRendererFlag;

void __cdecl sub_005d4b50() {
    g_bRendererFlag = false;
}
