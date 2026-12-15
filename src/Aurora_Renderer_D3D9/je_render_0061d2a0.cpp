// Function: je_render_0061d2a0
// Address:  0x0061d2a0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:31:00.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d2a0
/*
 * Notes:
 * `HasCombinedD3D9HardwareCap()` (`Aurora_Renderer_D3D9.cpp`, 93 B, `__cdecl`, no stack args, no SEH). Lazy-evaluated D3D9 renderer hardware capability query called by four rendering paths (`0x5cb6e0`, `0x5f9dc0`, `0x5ff4f0`, `0x62e080`).
 * 
 * Global state and bitmasks:
 * - `g_nCachedCombinedCap` (`0x75f3a0`, initialized to `-1`): cached boolean result (`0` or `1`) of the combined capability check.
 * - `g_nCachedPrimaryCap` (`0x75f39c`, initialized to `-1`): cached boolean result for `g_nPrimaryCapMask` (`0x75f38c`, value `0x00200000`).
 * - `g_nCachedSecondaryCap` (`0x75f398`, initialized to `-1`): cached boolean result for `g_nSecondaryCapMask` (`0x75f354`, value `0x00000080`).
 * - `g_nD3D9HardwareCaps` (`0x7ed6a4`): global bitfield of detected D3D9 device capabilities.
 * 
 * Algorithm & side effects:
 * - Fast path: if `g_nCachedCombinedCap != -1`, returns the cached value immediately without saving any callee-saved registers.
 * - Cold path: evaluates both `CheckPrimaryHardwareCap(g_nPrimaryCapMask)` and `CheckSecondaryHardwareCap(g_nSecondaryCapMask)` (each lazily testing `(g_nD3D9HardwareCaps & mask) == mask` when its cache sentinel is `-1`), combines them via bitwise OR (`or eax, esi`), stores the result into `g_nCachedCombinedCap`, and returns it in `eax`.
 * 
 * Compiler codegen details:
 * - Passing the bitmask parameter to the inline helpers orders `g_nD3D9HardwareCaps` (`ecx`) before `nMask` (`eax`) in `and`/`cmp`, while using `if` for the primary check and ternary for the secondary check yields the exact shrink-wrapped `push esi`/`push ebx` and `mov esi, ebx; mov ds:<addr>, esi` sequence (32/32 instructions).
 */

extern unsigned int g_nD3D9HardwareCaps;
extern unsigned int g_nSecondaryCapMask;
extern unsigned int g_nPrimaryCapMask;
extern int g_nCachedSecondaryCap;
extern int g_nCachedPrimaryCap;
extern int g_nCachedCombinedCap;

static inline int CheckPrimaryHardwareCap(unsigned int nMask) {
    if (g_nCachedPrimaryCap == -1) {
        g_nCachedPrimaryCap = ((g_nD3D9HardwareCaps & nMask) == nMask);
    }
    return g_nCachedPrimaryCap;
}

static inline int CheckSecondaryHardwareCap(unsigned int nMask) {
    return (g_nCachedSecondaryCap == -1)
        ? (g_nCachedSecondaryCap = ((g_nD3D9HardwareCaps & nMask) == nMask))
        : g_nCachedSecondaryCap;
}

int __cdecl HasCombinedD3D9HardwareCap() {
    if (g_nCachedCombinedCap == -1) {
        g_nCachedCombinedCap =
            CheckPrimaryHardwareCap(g_nPrimaryCapMask) |
            CheckSecondaryHardwareCap(g_nSecondaryCapMask);
    }
    return g_nCachedCombinedCap;
}
