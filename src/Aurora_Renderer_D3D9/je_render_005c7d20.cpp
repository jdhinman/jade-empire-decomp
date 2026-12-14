// Function: je_render_005c7d20
// Address:  0x005c7d20 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:21:15.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7d20
/*
 * Notes:
 * D3D9 renderer state setter (`SetCurrentRenderColor4fv`) in `Aurora_Renderer_D3D9.cpp` (VA 0x005c7d20, 39 bytes), called by four rendering paths (0x005ec620, 0x005f9bc0, 0x006175d0, and 0x006483f0) to update the active 4-component floating-point render vector/color state from a pointer.
 * 
 * Calling convention & layout: Standard `__cdecl` free function taking one stack parameter `const Vector4* pColor` at `[esp+0x4]` with caller stack cleanup (`ret`). Updates the 16-byte global `Vector4` `g_vCurrentRenderColor` spanning VAs `0x0076f4e8` (`x`), `0x0076f4ec` (`y`), `0x0076f4f0` (`z`), and `0x0076f4f4` (`w`).
 * 
 * Algorithm & side effects: Delegates to an inlined 4-scalar helper `SetCurrentRenderColor4f(pColor->x, pColor->y, pColor->z, pColor->w)` (mirroring the OpenGL `glColor4fv` -> `glColor4f` wrapper idiom used throughout the Aurora D3D9 translation layer). Copies all four 32-bit components from `*pColor` into `g_vCurrentRenderColor` with no return value and no other side effects.
 * 
 * Edge cases & invariants: Assumes `pColor` is a valid non-null pointer to at least 16 readable bytes. Because all four components are loaded before any store occurs, passing `&g_vCurrentRenderColor` as `pColor` is aliasing-safe.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), inlining the 4-float scalar helper forces evaluation of all four arguments prior to storing into the global struct: the compiler pushes `w`, `z`, and `y` (`+0xc`, `+0x8`, `+0x4`) onto the x87 FPU stack via `fld`, moves `x` (`+0x0`) through `EAX`, and then interleaves `fstp` and `mov` to write `y`, `x`, `z`, `w` into `0x0076f4ec`, `0x0076f4e8`, `0x0076f4f0`, and `0x0076f4f4`.
 */

#include "je_common.h"

extern Vector4 g_vCurrentRenderColor;

static inline void SetCurrentRenderColor4f(float fRed, float fGreen, float fBlue, float fAlpha) {
    g_vCurrentRenderColor.x = fRed;
    g_vCurrentRenderColor.y = fGreen;
    g_vCurrentRenderColor.z = fBlue;
    g_vCurrentRenderColor.w = fAlpha;
}

void SetCurrentRenderColor4fv(const Vector4* pColor) {
    SetCurrentRenderColor4f(pColor->x, pColor->y, pColor->z, pColor->w);
}
