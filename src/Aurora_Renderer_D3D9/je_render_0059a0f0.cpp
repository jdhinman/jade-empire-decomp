// Function: je_render_0059a0f0
// Address:  0x0059a0f0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:30.308Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a0f0
/*
 * Notes:
 * Purpose: sub_0059a0f0 (VA 0x0059a0f0, 8 bytes in Aurora_Renderer_D3D9.cpp, called by je_render_005f2d30) resets a single-byte global boolean state flag (modeled here as g_bRendererStateFlag) to false (0x0) and returns immediately. Struct offsets & storage: accesses no struct fields or stack arguments; writes directly to a static 1-byte global address in ds:. ABI & codegen rationale: uses __cdecl with zero parameters and void return (plain ret, 0 callee-popped bytes). Under /O2 /Oy, assigning false to a global bool emits the exact 7-byte mov BYTE PTR ds:<addr>, 0x0 plus 1-byte ret without stack frame setup or security cookies. Edge cases: unconditional non-atomic byte write with no callee calls or branches; safe to call from any state, though not synchronized across threads, and any mod hooking je_render_005f2d30 should preserve this flag reset.
 */

#include "je_common.h"

bool g_bRendererStateFlag = true;

void __cdecl sub_0059a0f0() {
    g_bRendererStateFlag = false;
}
