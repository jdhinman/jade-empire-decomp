// Function: je_render_005d4b70
// Address:  0x005d4b70 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:42.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4b70
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl void helper (VA 0x005D4B70, 8 bytes, 0 stack arguments) that resets a single-byte global renderer flag (`g_bRendererFlag`) to false (0x00) and returns immediately. Because MSVC .NET 2003 represents C++ `bool` as a 1-byte value (`0x00` for false) and the target takes no parameters, uses no `this` pointer, and allocates no stack frame under `/O2 /Oy`, the compiler emits a direct memory immediate store `mov BYTE PTR ds:<addr>, 0x0` (7 bytes including opcode, ModR/M, and 32-bit global address) followed by `ret` (1 byte), totaling 8 bytes. Referenced by callers `je_crt_0040c5c0` and `je_game_00497910`, it accesses no struct offsets, contains no conditional branches or exception-handling frames, and has no runtime edge cases beyond clearing the single global byte.
 */

#include "je_common.h"

extern bool g_bRendererFlag;

void __cdecl sub_005d4b70() {
    g_bRendererFlag = false;
}
