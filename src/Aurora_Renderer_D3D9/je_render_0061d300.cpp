// Function: je_render_0061d300
// Address:  0x0061d300 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:21:43.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d300
/*
 * Notes:
 * Role & Subsystem: Lazy-cached D3D9 hardware capability predicate in Aurora_Renderer_D3D9.cpp, called across six renderer material/shader setup paths (0x598f70, 0x59b030, 0x59cce0, 0x5f58c0, 0x5f5980, 0x5f81e0) to query whether the active graphics device supports a required two-flag feature combination.
 * 
 * Parameters & Struct Layout: Free __cdecl function taking zero arguments and returning an integer boolean (0 or 1) in EAX via plain ret. Operates solely on four global variables: g_nCachedFeatureSupported (0x75f3a4, initialized to -1), g_nShaderCapFlagA (0x75f33c = 0x2), g_nShaderCapFlagB (0x75f348 = 0x10), and g_nActiveRenderCaps (0x7ed6a4).
 * 
 * Algorithm & Side Effects: Checks g_nCachedFeatureSupported against the uninitialized sentinel -1. On the first call, computes nRequired = g_nShaderCapFlagA | g_nShaderCapFlagB (0x12), tests whether all bits in nRequired are present in g_nActiveRenderCaps, stores the resulting 1 or 0 in g_nCachedFeatureSupported, and returns it. Subsequent calls return the cached value directly without re-evaluating device caps.
 * 
 * Edge Cases & Invariants: Because caching is one-shot and never invalidated internally, g_nActiveRenderCaps must already be populated before the first call; device capability changes afterward are not reflected unless 0x75f3a4 is reset to -1 externally. Not thread-safe on first initialization, though the renderer runs single-threaded.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) loads the cache once into EAX, short-circuits immediately on jne if != -1, computes the bitmask in EAX, masks g_nActiveRenderCaps in ECX, materializes the boolean via xor edx, edx / cmp ecx, eax / sete dl / mov eax, edx, and stores EAX back to the static cache with no stack frame.
 */

#include "je_common.h"

extern uint32_t g_nShaderCapFlagA;
extern uint32_t g_nShaderCapFlagB;
extern uint32_t g_nActiveRenderCaps;
static int g_nCachedFeatureSupported = -1;

int __cdecl IsRenderFeatureSupported() {
    if (g_nCachedFeatureSupported == -1) {
        uint32_t nRequired = g_nShaderCapFlagA | g_nShaderCapFlagB;
        g_nCachedFeatureSupported = ((g_nActiveRenderCaps & nRequired) == nRequired) ? 1 : 0;
    }
    return g_nCachedFeatureSupported;
}
