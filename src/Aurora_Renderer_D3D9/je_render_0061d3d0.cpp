// Function: je_render_0061d3d0
// Address:  0x0061d3d0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:52:22.672Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d3d0
/*
 * Notes:
 * IsRendererFeatureSupported() is a lazily-cached capability query in the Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`, called from `0x5f8960`) that checks whether both hardware capability bits and shader profile support are present.
 * 
 * Globals and state:
 * - `g_nCachedShaderFeature` (`0x75f3b0`, `int`, sentinel `-1`): cached combined boolean result (`0` or `1`).
 * - `g_nCachedHardwareCaps` (`0x75f394`, `int`, sentinel `-1`): cached result of the inlined `CheckHardwareCaps()` helper.
 * - `g_nRequiredCapsMask` (`0x75f33c`, `unsigned int`, default `0x2`): required hardware capability bitmask.
 * - `g_nDeviceCapsFlags` (`0x7ed6a4`, `unsigned int`): active device capability flags.
 * - `IsShaderProfileSupported()` (`0x64e060`): external zero-argument capability check returning `0` or `1`.
 * 
 * Algorithm and codegen details:
 * 1. If `g_nCachedShaderFeature != -1`, returns the cached value immediately without saving any registers.
 * 2. Otherwise evaluates the inlined `CheckHardwareCaps()` helper: if `g_nCachedHardwareCaps == -1`, computes `((g_nRequiredCapsMask & g_nDeviceCapsFlags) == g_nRequiredCapsMask)` via `and ecx, eax; xor edx, edx; cmp ecx, eax; sete dl` and caches it.
 * 3. Saves the caps result in `ESI` (shrink-wrapped `push esi`/`pop esi` inside the uncached branch), calls `IsShaderProfileSupported()`, combines the two with bitwise `&`, stores into `g_nCachedShaderFeature`, and returns the result in `EAX`.
 */

extern int g_nCachedShaderFeature;
extern int g_nCachedHardwareCaps;
extern unsigned int g_nRequiredCapsMask;
extern unsigned int g_nDeviceCapsFlags;

extern int IsShaderProfileSupported();

static inline int CheckHardwareCaps()
{
    if (g_nCachedHardwareCaps == -1)
    {
        g_nCachedHardwareCaps = ((g_nRequiredCapsMask & g_nDeviceCapsFlags) == g_nRequiredCapsMask);
    }
    return g_nCachedHardwareCaps;
}

int IsRendererFeatureSupported()
{
    if (g_nCachedShaderFeature == -1)
    {
        g_nCachedShaderFeature = CheckHardwareCaps() & IsShaderProfileSupported();
    }
    return g_nCachedShaderFeature;
}
