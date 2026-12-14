// Function: je_render_005c92b0
// Address:  0x005c92b0 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:03:24.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c92b0
/*
 * Notes:
 * AurGetBloomParams (0x005C92B0, Aurora_Renderer_D3D9.cpp) is a __cdecl getter in the D3D9 renderer that reads four contiguous global post-processing/bloom floating-point parameters into caller-supplied output pointers.
 * 
 * Parameters & Globals:
 * - [esp+0x04]: float* pfThreshold — receives g_fBloomThreshold (0x0075EBFC, default 0.92f).
 * - [esp+0x08]: float* pfIntensity — receives g_fBloomIntensity (0x0075EC00, default 0.85f).
 * - [esp+0x0C]: float* pfSpread — receives g_fBloomSpread (0x0075EC04, default 0.85f).
 * - [esp+0x10]: float* pfScale — receives g_fBloomScale (0x0075EC08, default 2.0f).
 * - The paired setter immediately above (0x005C9280) updates these four globals and sets a dirty flag byte at 0x0075EC0C.
 * 
 * Behavior & Edge Cases:
 * - Unconditionally dereferences all four output pointers without null checks; callers (0x00468820, 0x00474440) must provide valid writable float pointers.
 * - Pure read of renderer global state with no side effects beyond writing the four output floats.
 * 
 * Codegen Notes:
 * - Under MSVC 7.1 /O2, copying mutable global floats through output pointers emits interleaved x87 fld/fstp pairs while prefetching the four stack pointer arguments into EAX, ECX, EDX, and reused EAX, returning via plain __cdecl ret.
 */

extern float g_fBloomThreshold;
extern float g_fBloomIntensity;
extern float g_fBloomSpread;
extern float g_fBloomScale;

void AurGetBloomParams(float* pfThreshold, float* pfIntensity, float* pfSpread, float* pfScale) {
    *pfThreshold = g_fBloomThreshold;
    *pfIntensity = g_fBloomIntensity;
    *pfSpread = g_fBloomSpread;
    *pfScale = g_fBloomScale;
}
