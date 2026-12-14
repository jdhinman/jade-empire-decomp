// Function: je_render_0061d270
// Address:  0x0061d270 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:11:48.973Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d270
/*
 * Notes:
 * Subsystem & Role:
 * HasDeviceCapability() is a lazily-cached hardware capability query in Aurora_Renderer_D3D9.cpp. On first call (when its static/global cache is -1), it tests whether all required bits from a D3D9 capability mask (0x100000 at 0x0075f388) are present in the global device capabilities bitmask (at 0x007ed6a4), caches the 0/1 result at 0x0075f390, and returns it.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: __cdecl (0 arguments, 32-bit int boolean 0/1 returned in EAX, plain ret).
 * - Globals referenced:
 *   - g_nCachedCapResult (0x0075f390): int, statically initialized to -1 (uninitialized sentinel).
 *   - g_nRequiredCapMask (0x0075f388): unsigned int, statically initialized to 0x100000.
 *   - g_nDeviceCaps (0x007ed6a4): unsigned int, populated with D3D9 device capability flags.
 * 
 * Algorithm & Side Effects:
 * Checks if g_nCachedCapResult == -1. If already cached, returns it immediately. Otherwise evaluates ((g_nRequiredCapMask & g_nDeviceCaps) == g_nRequiredCapMask), stores 0 or 1 into g_nCachedCapResult, and returns that value.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) loads g_nCachedCapResult into EAX, compares with -1 (0xffffffff), and jumps straight to ret if already initialized. On the cold path, writing (g_nRequiredCapMask & g_nDeviceCaps) == g_nRequiredCapMask causes MSVC to load g_nRequiredCapMask into EAX and g_nDeviceCaps into ECX, mask via and ecx, eax, materialize the boolean via xor edx, edx; cmp ecx, eax; sete dl; mov eax, edx, and store EAX back to g_nCachedCapResult.
 */

extern int g_nCachedCapResult;
extern unsigned int g_nRequiredCapMask;
extern unsigned int g_nDeviceCaps;

int __cdecl HasDeviceCapability() {
    if (g_nCachedCapResult == -1) {
        g_nCachedCapResult = ((g_nRequiredCapMask & g_nDeviceCaps) == g_nRequiredCapMask);
    }
    return g_nCachedCapResult;
}
