// Function: je_render_0059a100
// Address:  0x0059a100 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:54.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a100
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl zero-argument void setter function (VA 0x0059A100, 8 bytes, called by je_render_005f2d30). Purpose: sets an external 1-byte global boolean state flag (`g_bRenderStateDirty`) to `true` (`0x1`) with no struct/class `this` pointer or member offsets involved (direct `ds:<addr>` absolute byte store). ABI & codegen rationale: compiled with MSVC .NET 2003 `/O2 /Ob2 /Oy` (frame pointer omitted), a free `__cdecl` void function assigning `true` to an `extern bool` emits `mov BYTE PTR ds:<addr>, 0x1` (7 bytes) followed by a plain `ret` (1 byte) with zero stack adjustment or prologue/epilogue overhead. Edge cases: unconditional write—idempotent if the flag is already `1`, performs no synchronization or bounds checks, and leaves all caller-saved registers unmodified.
 */

#include "je_common.h"

extern bool g_bRenderStateDirty;

void __cdecl sub_0059a100() {
    g_bRenderStateDirty = true;
}
