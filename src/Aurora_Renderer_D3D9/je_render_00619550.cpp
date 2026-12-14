// Function: je_render_00619550
// Address:  0x00619550 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:32:23.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619550
/*
 * Notes:
 * Applies in-place gamma correction to an interleaved 8-bit unsigned pixel buffer in the Aurora texture loader/renderer subsystem.
 * 
 * Parameters & Struct Layout:
 * - nWidth (int): image width in pixels.
 * - nHeight (int): image height in pixels.
 * - nChannels (int): number of 8-bit color channels per pixel (bytes per pixel).
 * - pPixels (unsigned char*): pointer to the pixel data buffer modified in place.
 * - fGamma (float): gamma exponent; a value of 1.0f is treated as a no-op.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately when fGamma == 1.0f (tested via x87 fucompp + test ah, 0x44 + jnp).
 * - Computes nTotalBytes = nWidth * nHeight * nChannels.
 * - For each byte index i in [0, nTotalBytes), normalizes pPixels[i] by 1.0f / 255.0f, raises it to the power (1.0f / fGamma) via CRT intrinsic pow (__CIpow), rescales by 255.0f, and truncates back to unsigned char (__ftol2).
 * 
 * Compiler Codegen:
 * - Writing 1.0f / fGamma directly inside the pow() call causes MSVC 7.1 (/O2 /G7) to LICM-hoist the division into the nTotalBytes > 0 loop preheader, reusing the fGamma argument stack slot as the fild scratch slot for zero-extended byte loads.
 */

#include "je_common.h"
#include <math.h>

void ApplyTextureGamma(int nWidth, int nHeight, int nChannels, unsigned char* pPixels, float fGamma) {
    if (fGamma == 1.0f) {
        return;
    }
    int nTotalBytes = nWidth * nHeight * nChannels;
    for (int i = 0; i < nTotalBytes; i++) {
        pPixels[i] = (unsigned char)(pow((float)pPixels[i] / 255.0f, 1.0f / fGamma) * 255.0f);
    }
}
