// Function: je_crt_00474490
// Address:  0x00474490 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:22:57.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00474490
/*
 * Notes:
 * Role: Render color/bloom parameter callback registered for tweened scalar interpolation alongside the renderer's global RGB/intensity parameter pair. Updates only the fourth global render color parameter (intensity/exponent, clamped to >= 1.0f by the underlying setter) while preserving the current RGB channels.
 * 
 * Parameters & stack layout: Takes a single __cdecl float fIntensity at [esp+0x04]. Allocates a 16-byte stack frame containing an uninitialized float fOldIntensity at [esp+0x00] and a 12-byte RenderColorRGB (r, g, b) struct at [esp+0x04..0x0c] whose default constructor zero-initializes all three channels to 0.0f.
 * 
 * Algorithm & side effects: Calls GetRenderColorParams(&color.r, &color.g, &color.b, &fOldIntensity) to read the current RGB channels (discarding the old intensity), then calls SetRenderColorParams(color.r, color.g, color.b, fIntensity), which clamps fIntensity >= 1.0f and sets the renderer's dirty flag.
 * 
 * Compiler codegen: Float 0.0f initialization in the 12-byte struct ctor makes MSVC 7.1 (/O2) place fOldIntensity at [esp+0x00], emit immediate mov DWORD PTR [esp+0x14..0x1c], 0x0 stores after the four lea/push argument setup instructions, and coalesce both __cdecl cleanups and the 0x10-byte frame into one add esp, 0x30.
 */

struct RenderColorRGB {
    float r;
    float g;
    float b;

    RenderColorRGB() : r(0.0f), g(0.0f), b(0.0f) {}
};

extern void GetRenderColorParams(float* pRed, float* pGreen, float* pBlue, float* pIntensity);
extern void SetRenderColorParams(float fRed, float fGreen, float fBlue, float fIntensity);

void SetRenderColorIntensity(float fIntensity)
{
    RenderColorRGB color;
    float fOldIntensity;

    GetRenderColorParams(&color.r, &color.g, &color.b, &fOldIntensity);
    SetRenderColorParams(color.r, color.g, color.b, fIntensity);
}
