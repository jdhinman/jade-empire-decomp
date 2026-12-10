// Function: je_render_00595c80
// Address:  0x00595c80 (282 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:31:54.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595c80
/*
 * Notes:
 * UnswizzleTexture32 converts a 32-bit (4 bytes/pixel) Xbox NV2A Morton-swizzled texture surface into a freshly allocated linear row-major `uint32_t` pixel buffer for Direct3D 9 on PC. It is the 32-bit companion to `UnswizzleTexture16` (`0x595b60`).
 * 
 * Parameters and global state:
 * - `nWidth`, `nHeight` (`uint32_t`, `[esp+0x4]`, `[esp+0x8]`): power-of-two texture dimensions in pixels.
 * - `pSrc` (`const unsigned char*`, `[esp+0xC]`): pointer to the swizzled source byte buffer.
 * - `bSkipMipLevels` (`bool`, `[esp+0x10]`): when true and both dimensions exceed `1`, advances `pSrc` past smaller mip levels using `ComputeMipChainByteSize(nWidth >> 1, nHeight >> 1, 4.0f)` (`0x595990`).
 * - `g_bSwizzleLutInitialized` (`bool`, `0x76ea28`) and `g_aSwizzleLut` (`uint32_t[1024]`, `0x76da28`): lazily initialized Morton interleaving LUT populated by `InitSwizzleLut()` (`0x595910`).
 * 
 * Algorithm and side effects:
 * 1. Initializes `g_aSwizzleLut` on first call if `!g_bSwizzleLutInitialized`.
 * 2. Optionally skips trailing mip levels by adding `ComputeMipChainByteSize(nWidth >> 1, nHeight >> 1, 4.0f)` to `pSrc`.
 * 3. Computes `nMask = min(nWidth, nHeight) - 1` and counts its set bits into `nShift`.
 * 4. Allocates `pDst = new uint32_t[nWidth * nHeight]` (`imul edx, esi; add edx, edx; add edx, edx`) via `operator new[]` (`0x6b27aa`).
 * 5. Unswizzles every 32-bit pixel `(x, y)` using `(((x | y) & ~nMask) << nShift) | g_aSwizzleLut[x & nMask] | (g_aSwizzleLut[y & nMask] * 2)` into `pDst[y * nWidth + x]` and returns `pDst`.
 * 
 * Compiler codegen notes:
 * - Matches the 16-bit sister function's exact register coloring and 12-byte stack frame (`sub esp, 0xc`), scaling allocation size and row stride by 4 bytes per pixel (`lea ecx, [ebp*4]`, `add esi, 4`).
 */

typedef unsigned int uint32_t;

extern bool g_bSwizzleLutInitialized;
extern uint32_t g_aSwizzleLut[1024];

extern "C" {
    void __cdecl InitSwizzleLut();
    uint32_t __cdecl ComputeMipChainByteSize(uint32_t nWidth, uint32_t nHeight, float fBytesPerPixel);
}

uint32_t* __cdecl UnswizzleTexture32(uint32_t nWidth, uint32_t nHeight, const unsigned char* pSrc, bool bSkipMipLevels) {
    if (!g_bSwizzleLutInitialized) {
        InitSwizzleLut();
        g_bSwizzleLutInitialized = true;
    }

    if (bSkipMipLevels && nWidth > 1 && nHeight > 1) {
        pSrc += ComputeMipChainByteSize(nWidth >> 1, nHeight >> 1, 4.0f);
    }

    uint32_t nMask = (nWidth < nHeight ? nWidth : nHeight) - 1;
    uint32_t nBit = 1;
    uint32_t nShift = 0;
    while ((nMask & nBit) != 0) {
        nBit <<= 1;
        nShift++;
    }

    uint32_t* pDst = new uint32_t[nWidth * nHeight];
    for (uint32_t y = 0; y < nHeight; ++y) {
        for (uint32_t x = 0; x < nWidth; ++x) {
            uint32_t nSwizzled = (((x | y) & ~nMask) << nShift) | g_aSwizzleLut[x & nMask] | (g_aSwizzleLut[y & nMask] << 1);
            pDst[y * nWidth + x] = ((const uint32_t*)pSrc)[nSwizzled];
        }
    }

    return pDst;
}
