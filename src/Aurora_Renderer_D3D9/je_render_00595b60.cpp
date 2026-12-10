// Function: je_render_00595b60
// Address:  0x00595b60 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:31:34.648Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595b60
/*
 * Notes:
 * UnswizzleTexture16 converts a 16-bit (2 bytes/pixel) Xbox NV2A Morton-swizzled texture surface into a freshly allocated linear row-major `uint16_t` pixel buffer for Direct3D 9 on PC.
 * 
 * Parameters and global state:
 * - `nWidth`, `nHeight` (`uint32_t`, `[esp+0x4]`, `[esp+0x8]`): power-of-two texture dimensions in pixels.
 * - `pSrc` (`const unsigned char*`, `[esp+0xC]`): pointer to the swizzled source byte buffer.
 * - `bSkipMipLevels` (`bool`, `[esp+0x10]`): when true and both dimensions exceed `1`, advances `pSrc` past smaller mip levels using `ComputeMipChainByteSize(nWidth >> 1, nHeight >> 1, 2.0f)` (`0x595990`).
 * - `g_bSwizzleLutInitialized` (`bool`, `0x76ea28`) and `g_aSwizzleLut` (`uint32_t[1024]`, `0x76da28`): lazily initialized bit-interleaving lookup table built by `InitSwizzleLut()` (`0x595910`).
 * 
 * Algorithm and side effects:
 * 1. Initializes `g_aSwizzleLut` once if `!g_bSwizzleLutInitialized`.
 * 2. Optionally offsets `pSrc` past the mip tail when `bSkipMipLevels && nWidth > 1 && nHeight > 1`.
 * 3. Computes `nMask = min(nWidth, nHeight) - 1` and counts its trailing set bits (`nShift = log2(min(nWidth, nHeight))`).
 * 4. Allocates `pDst = new uint16_t[nWidth * nHeight]` via `operator new[]` (`0x6b27aa`).
 * 5. For each pixel `(x, y)`, computes the Morton index `(((x | y) & ~nMask) << nShift) | g_aSwizzleLut[x & nMask] | (g_aSwizzleLut[y & nMask] * 2)` and copies the 16-bit texel into `pDst[y * nWidth + x]`. Caller owns and must free the returned buffer.
 * 
 * Compiler codegen notes:
 * - Writing `g_aSwizzleLut[y & nMask] * 2` emits `add ecx, ecx`, and caching `pDstRow` across the outer `y` loop reproduces the exact `sub esp, 0xc` frame and dead-arg overlay `[esp+0x2c]` for `pDstRow`.
 */

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

extern bool g_bSwizzleLutInitialized;
extern uint32_t g_aSwizzleLut[1024];

extern "C" {
    void __cdecl InitSwizzleLut();
    uint32_t __cdecl ComputeMipChainByteSize(uint32_t nWidth, uint32_t nHeight, float fBytesPerPixel);
}

uint16_t* __cdecl UnswizzleTexture16(uint32_t nWidth, uint32_t nHeight, const unsigned char* pSrc, bool bSkipMipLevels) {
    if (!g_bSwizzleLutInitialized) {
        InitSwizzleLut();
        g_bSwizzleLutInitialized = true;
    }

    if (bSkipMipLevels && nWidth > 1 && nHeight > 1) {
        pSrc += ComputeMipChainByteSize(nWidth >> 1, nHeight >> 1, 2.0f);
    }

    uint32_t nMask = (nWidth < nHeight ? nWidth : nHeight) - 1;
    uint32_t nBit = 1;
    uint32_t nShift = 0;
    while ((nMask & nBit) != 0) {
        nBit <<= 1;
        nShift++;
    }

    uint16_t* pDst = new uint16_t[nWidth * nHeight];
    for (uint32_t y = 0; y < nHeight; ++y) {
        for (uint32_t x = 0; x < nWidth; ++x) {
            uint32_t nSwizzled = (((x | y) & ~nMask) << nShift) | g_aSwizzleLut[x & nMask] | (g_aSwizzleLut[y & nMask] << 1);
            pDst[y * nWidth + x] = ((const uint16_t*)pSrc)[nSwizzled];
        }
    }

    return pDst;
}
