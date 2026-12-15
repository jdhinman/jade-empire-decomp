// Function: je_render_00596c60
// Address:  0x00596c60 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:30:22.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596c60
/*
 * Notes:
 * Direct3D 9 pixel-format helper in Aurora_Renderer_D3D9.cpp that computes the total channel bit depth of a D3DFORMAT value by summing its alpha bit count and color bit count.
 * 
 * Parameters & Return:
 * - eFormat (D3DFORMAT / unsigned int, __cdecl stack argument at [esp+0x4]): Direct3D 9 surface/backbuffer format enum (e.g. D3DFMT_R8G8B8=0x14, D3DFMT_A8R8G8B8=0x15, D3DFMT_A2B10G10R10=0x1F, DXT1..DXT5 FourCCs).
 * - Returns unsigned char in AL: sum of alpha bits (GetFormatAlphaBits, returning 0/1/2/4/8) and color bits (GetFormatColorBits, returning 0/12/15/16/24/30).
 * 
 * Algorithm & Callers:
 * - Calls GetFormatAlphaBits(eFormat) first, saves the 8-bit result in BL, then calls GetFormatColorBits(eFormat), cleans both 4-byte __cdecl arguments in a single add esp, 8, and returns their 8-bit sum.
 * - Invoked by RenderSystem::ApplySettings during adapter/display-mode validation to inspect backbuffer/surface bit depths.
 * 
 * Edge Cases & Codegen:
 * - Unsupported or unknown D3DFORMAT values return 0 from both helpers, yielding 0.
 * - Returning the direct sum `GetFormatAlphaBits(eFormat) + GetFormatColorBits(eFormat)` without an intermediate local variable makes MSVC .NET 2003 (/O2) emit `add ebx, eax; mov al, bl` (operating on the preserved callee-saved accumulator) rather than `add eax, ebx` or `add al, bl`.
 */

typedef unsigned int D3DFORMAT;

extern unsigned char __cdecl GetFormatAlphaBits(D3DFORMAT eFormat);
extern unsigned char __cdecl GetFormatColorBits(D3DFORMAT eFormat);

unsigned char __cdecl GetFormatTotalBits(D3DFORMAT eFormat)
{
    return GetFormatAlphaBits(eFormat) + GetFormatColorBits(eFormat);
}
