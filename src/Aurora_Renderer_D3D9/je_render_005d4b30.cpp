// Function: je_render_005d4b30
// Address:  0x005d4b30 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:41.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4b30
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp global boolean state reset helper at VA 0x005d4b30 (8 bytes). Purpose: unconditionally clears a single global byte-sized renderer flag (`g_bRendererStateFlag` at `ds:<addr>`) to `false` (0x00). Struct offsets: none accessed; this is a standalone free function rather than a class method, operating directly on static/global storage with zero stack or `this`-pointer dereferences. ABI and codegen rationale: uses `__cdecl` with zero parameters and zero callee-popped bytes (plain `ret`). Under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`), assigning `false` to an `extern bool` compiles directly to `mov BYTE PTR ds:<addr>, 0x0` (7 bytes with 32-bit absolute relocation) followed by `ret` (1 byte), without frame setup or register preservation. Edge cases: the write is idempotent and unconditional regardless of prior flag value, thread-unsafe without external synchronization, and safe to invoke from CRT/game teardown or state-reset callers (`je_crt_0040c5c0`, `je_game_00484800`, `je_game_00497f70`, `je_game_00511ff0`).
 */

#include "je_common.h"

extern bool g_bRendererStateFlag;

void __cdecl sub_005d4b30() {
    g_bRendererStateFlag = false;
}
