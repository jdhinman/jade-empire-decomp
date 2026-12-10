// Function: je_render_005e4540
// Address:  0x005e4540 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:44:01.055Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4540
/*
 * Notes:
 * Role & Subsystem:
 * ParseParticleColorPair (VA 0x005e4540, 255 bytes, Aurora_Renderer_D3D9.cpp) parses a text property string containing either one RGBA color (4 floats) or a start/end RGBA color pair (up to 8 floats) into two global 16-byte `CColor4` rendering globals, defaulting both to opaque white `(1.0f, 1.0f, 1.0f, 1.0f)` and mirroring start to end when fewer than 5 values are supplied.
 * 
 * Parameters & Key Globals:
 * - `szValue` (`const char*`, `__cdecl` arg0 at `[esp+0x14]`): null-terminated ASCII string holding space-separated floating-point color components.
 * - `g_vDefaultColorStart` (`CColor4`, 16 bytes at `0x0075ed14..0x0075ed20`): primary/start RGBA color (`r`, `g`, `b`, `a`).
 * - `g_vDefaultColorEnd` (`CColor4`, 16 bytes at `0x0075ed24..0x0075ed30`): secondary/end RGBA color (`r`, `g`, `b`, `a`).
 * - Format string at `0x0070b0d8`: `"%f %f %f %f %f %f %f %f"`, parsed via CRT `sscanf` (`0x006b29db`).
 * 
 * Algorithm & Side Effects:
 * Assigns `CColor4(1.0f, 1.0f, 1.0f, 1.0f)` to both `g_vDefaultColorStart` and `g_vDefaultColorEnd`, then invokes `sscanf(szValue, "%f %f %f %f %f %f %f %f", &start.r, &start.g, &start.b, &start.a, &end.r, &end.g, &end.b, &end.a)`. If `sscanf` returns fewer than 5 parsed fields (meaning no components of the second color were provided), it copies all four floats of `g_vDefaultColorStart` into `g_vDefaultColorEnd`.
 * 
 * Edge Cases & Codegen Details:
 * Constructing the two `CColor4(1.0f, 1.0f, 1.0f, 1.0f)` temporaries causes MSVC 7.1 to allocate a single reused `0x10`-byte stack temporary (`sub esp, 0x10`), write `0x3f800000` into each field, reload through GPRs into the global structs, and interleave the argument `push` instructions for `sscanf` before cleaning `0x28` bytes (10 arguments) from the stack.
 */

#include "je_common.h"

struct CColor4 {
    float r;
    float g;
    float b;
    float a;

    CColor4(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

extern CColor4 g_vDefaultColorStart;
extern CColor4 g_vDefaultColorEnd;
extern "C" int sscanf(const char* szBuffer, const char* szFormat, ...);

void ParseParticleColorPair(const char* szValue) {
    g_vDefaultColorStart = CColor4(1.0f, 1.0f, 1.0f, 1.0f);
    g_vDefaultColorEnd = CColor4(1.0f, 1.0f, 1.0f, 1.0f);

    if (sscanf(szValue, "%f %f %f %f %f %f %f %f",
               &g_vDefaultColorStart.r, &g_vDefaultColorStart.g, &g_vDefaultColorStart.b, &g_vDefaultColorStart.a,
               &g_vDefaultColorEnd.r, &g_vDefaultColorEnd.g, &g_vDefaultColorEnd.b, &g_vDefaultColorEnd.a) < 5) {
        g_vDefaultColorEnd = g_vDefaultColorStart;
    }
}
