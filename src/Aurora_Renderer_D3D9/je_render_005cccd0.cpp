// Function: je_render_005cccd0
// Address:  0x005cccd0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:02:43.710Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cccd0
/*
 * Notes:
 * Updates the global D3D9 renderer color-ramp scale factor, rebuilds the RGB color lookup tables, and clears the ramp dirty flag (`SetColorRampScale`, VA `0x005cccd0`, 77 bytes, `Aurora_Renderer_D3D9.cpp`).
 * 
 * Parameters & Globals:
 * - `__cdecl` (`float fScale` at `[esp+0x4]`, caller-cleaned).
 * - `g_fColorRampScale` (`0x75d0f0`): global `float` storing the clamped color-ramp scale factor (initialized to `1.0f`).
 * - `g_aColorRampR` (`0x76f3d0`), `g_aColorRampG` (`0x76f500`), `g_aColorRampB` (`0x76f618`): global per-channel color lookup table buffers passed to `BuildColorLookupTables` (`0x5c9300`).
 * - `g_bColorRampDirty` (`0x76f748`): global `int` flag reset to `0` once the lookup tables have been regenerated.
 * 
 * Algorithm & Side Effects:
 * 1. Clamps `fScale` against `0.0f`: if `0.0f > fScale`, stores `0.0f` into `g_fColorRampScale`; otherwise stores `fScale` verbatim.
 * 2. Invokes `BuildColorLookupTables(g_aColorRampR, g_aColorRampG, g_aColorRampB, 1.0f)` (`0x5c9300`) with gamma/weight `1.0f` (`0x3f800000`).
 * 3. Clears `g_bColorRampDirty = 0`.
 * 
 * Edge Cases & Codegen:
 * - Negative scale values are clamped to `0.0f`; `NaN` evaluates `0.0f > NaN` as false (taking the `else` branch).
 * - Writing `0.0f > fScale` (likely originating from a `MAX(0.0f, fScale)` macro) causes MSVC 7.1 `/O2` to emit `fld DWORD PTR ds:<0.0f>; fcomp DWORD PTR [esp+0x4]; fnstsw ax; test ah, 0x41; jne`, matching all 17 instructions identically.
 */

#include "je_common.h"

extern float g_fColorRampScale;
extern int g_bColorRampDirty;
extern unsigned char g_aColorRampR[256];
extern unsigned char g_aColorRampG[256];
extern unsigned char g_aColorRampB[256];

extern void BuildColorLookupTables(void* pRedTable, void* pGreenTable, void* pBlueTable, float fGamma);

void SetColorRampScale(float fScale) {
    if (0.0f > fScale) {
        g_fColorRampScale = 0.0f;
    } else {
        g_fColorRampScale = fScale;
    }

    BuildColorLookupTables(g_aColorRampR, g_aColorRampG, g_aColorRampB, 1.0f);
    g_bColorRampDirty = 0;
}
