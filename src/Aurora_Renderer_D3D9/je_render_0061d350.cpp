// Function: je_render_0061d350
// Address:  0x0061d350 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:11:53.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d350
/*
 * Notes:
 * HasShaderCapability (VA 0x0061d350, Aurora_Renderer_D3D9.cpp) is a __cdecl lazy-cached GPU shader capability predicate that checks whether the D3D9 device supports a required combination of five primary capability bitmasks, falling back to an alternate capability bitmask before reporting missing shader support.
 * 
 * Globals:
 * - g_nCachedShaderCap (0x0075f3ac, int, init -1): cached result (1 = supported, 0 = unsupported).
 * - g_nCachedAltShaderCap (0x0075f39c, int, init -1): cached result of the alternate capability check.
 * - g_nDeviceCapFlags (0x007ed6a4, unsigned int): hardware device capability bitfield.
 * - g_nCapFlagA..E (0x0075f354, 0x0075f348, 0x0075f344, 0x0075f33c, 0x0075f338): primary required capability bits (0x80 | 0x10 | 0x08 | 0x02 | 0x01).
 * - g_nCapFlagF (0x0075f38c): alternate capability bit (0x200000).
 * 
 * Algorithm & Side Effects:
 * 1. If g_nCachedShaderCap != -1, returns it immediately.
 * 2. Computes nMask = g_nCapFlagA | ... | g_nCapFlagE and sets g_nCachedShaderCap = ((g_nDeviceCapFlags & nMask) == nMask).
 * 3. If primary caps failed, lazily evaluates HasAltShaderCap() against g_nCapFlagF; if supported, caches 1, else invokes ReportMissingShaderCaps() (VA 0x0061d270) and caches 0.
 * 
 * Codegen Notes:
 * Holding g_nCapFlagF in a local unsigned int m before computing (g_nDeviceCapFlags & m) == m matches MSVC 7.1's exact in-place and ecx, eax; xor edx, edx; cmp ecx, eax; sete dl across all 39 instructions (stack_delta=0).
 */

extern int g_nCachedShaderCap;
extern int g_nCachedAltShaderCap;
extern unsigned int g_nDeviceCapFlags;
extern unsigned int g_nCapFlagA;
extern unsigned int g_nCapFlagB;
extern unsigned int g_nCapFlagC;
extern unsigned int g_nCapFlagD;
extern unsigned int g_nCapFlagE;
extern unsigned int g_nCapFlagF;
extern void ReportMissingShaderCaps();

static inline int HasAltShaderCap() {
    if (g_nCachedAltShaderCap == -1) {
        unsigned int m = g_nCapFlagF;
        g_nCachedAltShaderCap = ((g_nDeviceCapFlags & m) == m);
    }
    return g_nCachedAltShaderCap;
}

int HasShaderCapability() {
    if (g_nCachedShaderCap == -1) {
        unsigned int nMask = g_nCapFlagA | g_nCapFlagB | g_nCapFlagC | g_nCapFlagD | g_nCapFlagE;
        g_nCachedShaderCap = ((g_nDeviceCapFlags & nMask) == nMask);
        if (g_nCachedShaderCap == 0) {
            if (HasAltShaderCap() != 0) {
                g_nCachedShaderCap = 1;
            } else {
                ReportMissingShaderCaps();
                g_nCachedShaderCap = 0;
            }
        }
    }
    return g_nCachedShaderCap;
}
