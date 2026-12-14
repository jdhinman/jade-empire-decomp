// Function: je_render_005d4fb0
// Address:  0x005d4fb0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:53:30.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4fb0
/*
 * Notes:
 * GetRenderSurfaceFlag (Aurora_Renderer_D3D9.cpp, 0x005D4FB0, 42B) performs a bounds-checked lookup into a global 2D table of 5-byte renderer surface/capability flag entries, returning a single byte flag (`uint8_t` / `bool` in `al`).
 * 
 * Parameters & Global Data:
 * - `nSurfaceIndex` (`[esp+0x4]`, `int32_t`): zero-based row index into `g_pRenderSurfaceFlags`.
 * - `nFlagIndex` (`[esp+0x8]`, `int32_t`): column/channel byte offset (`0..4`) within the 5-byte `CAurRenderSurfaceFlags` row.
 * - `g_pRenderSurfaceFlags` (`0x0079BB50`): `CAurRenderSurfaceFlags*` pointer to contiguous 5-byte records (`uint8_t m_aFlags[5]`).
 * - `g_nRenderSurfaceFlagCount` (`0x0079BB54`): `int32_t` number of allocated rows in the table.
 * 
 * Algorithm & Callers:
 * 1. Checks that `g_pRenderSurfaceFlags != NULL`, `nSurfaceIndex >= 0`, and `g_nRenderSurfaceFlagCount > nSurfaceIndex`.
 * 2. If valid, computes `g_pRenderSurfaceFlags + nSurfaceIndex * 5 + nFlagIndex` and returns the byte in `al`.
 * 3. Otherwise returns `0` (`xor al, al`).
 * Called by D3D9 renderer capability/surface query paths (0x005E5310, 0x00635390).
 * 
 * Edge Cases & Codegen:
 * `nFlagIndex` is not bounds-checked against `5`; callers must pass a valid column index. Writing `g_nRenderSurfaceFlagCount > nSurfaceIndex` (global on LHS) makes MSVC 7.1 `/O2` emit `cmp DWORD PTR ds:<addr>, eax; jle` rather than `cmp eax, ds:<addr>; jge`, and row stride 5 lowers to `lea ecx, [ecx+eax*4]; add ecx, eax`.
 */

#include "je_common.h"

struct CAurRenderSurfaceFlags {
    uint8_t m_aFlags[5];
};

extern CAurRenderSurfaceFlags* g_pRenderSurfaceFlags;
extern int32_t g_nRenderSurfaceFlagCount;

uint8_t GetRenderSurfaceFlag(int32_t nSurfaceIndex, int32_t nFlagIndex) {
    if (g_pRenderSurfaceFlags != 0 && nSurfaceIndex >= 0 && g_nRenderSurfaceFlagCount > nSurfaceIndex) {
        return g_pRenderSurfaceFlags[nSurfaceIndex].m_aFlags[nFlagIndex];
    }
    return 0;
}
