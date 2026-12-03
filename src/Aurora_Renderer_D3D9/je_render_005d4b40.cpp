// Function: je_render_005d4b40
// Address:  0x005d4b40 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:54.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4b40
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl void(void) flag-setter helper (VA 0x005d4b40, 8 bytes, 0 callee-popped args), called by je_game_00409300. Unconditionally sets a 1-byte global boolean/state flag at ds:<addr> to 0x1 (true) and returns immediately with zero stack frame overhead. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), assigning true to an extern bool lowers directly to `mov BYTE PTR ds:<addr>, 0x1` (7 bytes) followed by `ret` (1 byte), totaling 8 bytes without /GS cookie or callee cleanup. Edge cases: takes no arguments, returns void, has no branches or side effects beyond the single-byte global write, and is idempotent across repeated calls.
 */

#include "je_common.h"

extern bool g_bRendererStateFlag;

void __cdecl sub_005d4b40(void) {
    g_bRendererStateFlag = true;
}
