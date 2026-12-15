// Function: je_render_00619500
// Address:  0x00619500 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:00:03.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619500
/*
 * Notes:
 * In-place RGB/BGR pixel channel swap utility (`SwapImageRedBlueChannels`) in the D3D9 Aurora renderer subsystem, used when converting raw uncompressed 24-bit RGB or 32-bit RGBA texture/image buffers to or from Direct3D BGR/BGRA byte order.
 * 
 * Parameters (`__cdecl`):
 * - `pPixels` (`[esp+0x4]` on entry): pointer to tightly packed interleaved pixel buffer.
 * - `nWidth` (`[esp+0x8]`): image width in pixels.
 * - `nHeight` (`[esp+0xc]`): image height in pixels.
 * - `nBytesPerPixel` (`[esp+0x10]`): byte stride per pixel (e.g., 3 for RGB/BGR, 4 for RGBA/BGRA).
 * 
 * Algorithm & Edge Cases:
 * - Immediately returns without touching `pPixels` if `nBytesPerPixel < 3` (e.g., 8-bit luminance/alpha or 16-bit formats).
 * - Computes `nTotalBytes = nWidth * nHeight * nBytesPerPixel`; if `nTotalBytes <= 0`, returns immediately without entering the loop.
 * - Walks `pCur` from `pPixels` in steps of `nBytesPerPixel` while `pCur - pPixels < nTotalBytes`, swapping byte 0 (red/blue) and byte 2 (blue/red) of each pixel in place while leaving green (byte 1) and any alpha/padding bytes untouched.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` strength-reduces the pointer-difference loop by keeping `eax = pCur + 2` and precomputing `esi = -2 - pPixels`, so each iteration accesses `[eax-2]` and `[eax]`, advances `eax += edi`, and evaluates `pCur - pPixels` via `lea edx, [esi + eax]`.
 */

#include "je_common.h"

void SwapImageRedBlueChannels(unsigned char* pPixels, int nWidth, int nHeight, int nBytesPerPixel) {
    if (nBytesPerPixel < 3) {
        return;
    }

    int nTotalBytes = nWidth * nHeight * nBytesPerPixel;
    for (unsigned char* pCur = pPixels; pCur - pPixels < nTotalBytes; pCur += nBytesPerPixel) {
        unsigned char nTemp = pCur[0];
        pCur[0] = pCur[2];
        pCur[2] = nTemp;
    }
}
