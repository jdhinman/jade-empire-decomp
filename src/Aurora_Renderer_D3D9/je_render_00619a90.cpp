// Function: je_render_00619a90
// Address:  0x00619a90 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:58:01.506Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619a90
/*
 * Notes:
 * ComputeAverageTextureAlpha computes the normalized mean alpha value (`0.0f..1.0f`) across all pixels of an uncompressed texture image buffer, used by the Aurora D3D9 texture loader to classify texture opacity.
 * 
 * Parameters:
 * - `pPixels` (`const unsigned char*`, `[esp+0x4]`): pointer to packed pixel data (`RGBA` / `BGRA` with alpha at byte offset `+3` per pixel).
 * - `nWidth` (`int32_t`, `[esp+0x8]`): image width in pixels.
 * - `nHeight` (`int32_t`, `[esp+0xC]`): image height in pixels.
 * - `nBytesPerPixel` (`int32_t`, `[esp+0x10]`): byte stride between consecutive pixels.
 * 
 * Algorithm and side effects:
 * 1. If `nBytesPerPixel < 4` (no alpha channel present, such as 24-bit RGB), returns `1.0f` immediately (fully opaque).
 * 2. Computes `nNumPixels = nWidth * nHeight` and accumulates `fAlphaSum += (float)pPixels[i * nBytesPerPixel + 3] / 255.0f` over `i = 0 .. nNumPixels - 1`.
 * 3. Returns `fAlphaSum / nNumPixels`. Note that callers must supply a non-zero pixel count to avoid floating-point division by zero.
 * 
 * Compiler codegen notes:
 * - Under MSVC 7.1 `/O2`, dividing by the constant `255.0f` is strength-reduced to `fmul DWORD PTR ds:<addr>` by `1.0f / 255.0f` (`0.003921569f`), while dividing by the integer `nNumPixels` emits `fidiv DWORD PTR [esp+0x10]`.
 * - The simple `for` loop triggers MSVC 7.1's automatic 4x loop unroller with four strided byte pointers (`+3`, `+stride+3`, `+2*stride+3`, `+3*stride+3`) stepping by `4 * nBytesPerPixel`, followed by a scalar remainder loop for `nNumPixels % 4` trailing pixels.
 */

typedef signed int int32_t;

float __cdecl ComputeAverageTextureAlpha(const unsigned char* pPixels, int32_t nWidth, int32_t nHeight, int32_t nBytesPerPixel) {
    if (nBytesPerPixel < 4) {
        return 1.0f;
    }

    float fAlphaSum = 0.0f;
    int32_t nNumPixels = nWidth * nHeight;
    for (int32_t i = 0; i < nNumPixels; ++i) {
        fAlphaSum += (float)pPixels[i * nBytesPerPixel + 3] / 255.0f;
    }

    return fAlphaSum / nNumPixels;
}
