// Function: je_render_005c7cf0
// Address:  0x005c7cf0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:20:57.773Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7cf0
/*
 * Notes:
 * Global 4-component color/vector setter SetRenderColor(float fRed, float fGreen, float fBlue, float fAlpha) in Aurora_Renderer_D3D9.cpp at VA 0x005C7CF0 (39 bytes).
 * 
 * Role & Subsystem:
 * Updates a global 16-byte renderer RGBA/Vector4 state variable (g_vRenderColor at 0x0076F4E8..0x0076F4F7) used across the Aurora D3D9 rendering pipeline (called from multiple renderer helpers including 0x005E4860, 0x005EC620, 0x005F9CF0, 0x005FCEF0, and 0x006483F0).
 * 
 * Parameters & Data Layout:
 * - `fRed` ([esp+0x04]): first 32-bit IEEE-754 float component, written to `g_vRenderColor.x` (0x0076F4E8).
 * - `fGreen` ([esp+0x08]): second 32-bit float component, written to `g_vRenderColor.y` (0x0076F4EC).
 * - `fBlue` ([esp+0x0C]): third 32-bit float component, written to `g_vRenderColor.z` (0x0076F4F0).
 * - `fAlpha` ([esp+0x10]): fourth 32-bit float component, written to `g_vRenderColor.w` (0x0076F4F4).
 * 
 * Algorithm & Side Effects:
 * Uses the `__cdecl` calling convention (caller cleans the 16-byte argument frame). Loads the first three 32-bit arguments from the stack into EAX, ECX, and EDX, writes EAX to `0x0076F4E8`, immediately reuses EAX to load the fourth argument from `[esp+0x10]`, then commits ECX, EDX, and EAX to `0x0076F4EC`, `0x0076F4F0`, and `0x0076F4F4` before returning.
 * 
 * Edge Cases & Codegen Notes:
 * - Performs raw bitwise 32-bit transfers without clamping or normalization, preserving any NaN, negative, or HDR values intact.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), which avoids touching the x87 FPU entirely by moving the four float parameters through integer scratch registers (EAX, ECX, EDX) and emits the compact `mov ds:<addr>, eax` encoding for the first and fourth stores.
 */

#include "je_common.h"

extern Vector4 g_vRenderColor;

void SetRenderColor(float fRed, float fGreen, float fBlue, float fAlpha) {
    g_vRenderColor.x = fRed;
    g_vRenderColor.y = fGreen;
    g_vRenderColor.z = fBlue;
    g_vRenderColor.w = fAlpha;
}
