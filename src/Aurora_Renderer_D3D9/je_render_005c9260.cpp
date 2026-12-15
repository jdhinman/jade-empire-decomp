// Function: je_render_005c9260
// Address:  0x005c9260 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:51:04.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9260
/*
 * Notes:
 * Subsystem & Role: D3D9 post-processing / bloom parameter setter in Aurora_Renderer_D3D9.cpp (VA 0x005c9260, 70 bytes, __cdecl). Updates the renderer's global RGB color tint and exponent/power factor for bloom/glow rendering and marks the cached shader state dirty so subsequent frames upload the new constants.
 * 
 * Parameters & Globals: Takes four 32-bit IEEE floats on the stack: fRed ([esp+0x4]), fGreen ([esp+0x8]), fBlue ([esp+0xc]), and fPower ([esp+0x10]). Writes them to four consecutive 4-byte static globals (initialized to 0.92f, 0.85f, 0.85f, and 2.0f at 0x0075ebfc..0x0075ec08) followed by a 1-byte dirty flag (at 0x0075ec0c, initialized to 1) set to true (0x1). Paired with its companion getter at 0x005c92b0 and invoked by area/environment lighting setters (0x00468820, 0x00474440).
 * 
 * Algorithm & Edge Cases: Copies the three RGB channels directly without clamping, clamps fPower below 1.0f up to 1.0f to prevent invalid or sub-unity power curves in the shader pass, stores the clamped power, and sets the dirty byte to 1 unconditionally.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) copies fRed, fGreen, and fBlue via integer registers (eax, ecx, edx) interleaved with x87 loads of fPower and 1.0f. Writing (1.0f > fPower) emits fld 1.0f + fcomp st(1) + fnstsw ax + test ah, 0x41 + jne, reloading 1.0f only when fPower < 1.0f.
 */

#include "je_common.h"

static float g_fBloomColorR = 0.92f;
static float g_fBloomColorG = 0.85f;
static float g_fBloomColorB = 0.85f;
static float g_fBloomPower = 2.0f;
static bool g_bBloomParamsDirty = true;

void SetBloomParams(float fRed, float fGreen, float fBlue, float fPower) {
    g_fBloomColorR = fRed;
    g_fBloomColorG = fGreen;
    g_fBloomColorB = fBlue;
    if (1.0f > fPower) {
        fPower = 1.0f;
    }
    g_fBloomPower = fPower;
    g_bBloomParamsDirty = true;
}
