// Function: je_render_00619ec0
// Address:  0x00619ec0 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:18:58.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619ec0
/*
 * Notes:
 * ExtractTextureSubRegion (0x00619ec0, 194 bytes) allocates a new pixel buffer and copies a rectangular sub-region from a tightly packed 2D source image.
 * 
 * Parameters:
 * - const unsigned char* pSrcData ([esp+0x4]): Base pointer to the source pixel buffer.
 * - int nSrcWidth ([esp+0x8]): Width of the source image in pixels.
 * - int nSrcHeight ([esp+0xc]): Height of the source image in pixels (unused in bounds calculations).
 * - int nBytesPerPixel ([esp+0x10]): Byte stride per pixel (typically 3 or 4).
 * - int nStartX ([esp+0x14]), int nStartY ([esp+0x18]): Top-left pixel origin of the sub-rectangle in the source image.
 * - int nSubWidth ([esp+0x1c]), int nSubHeight ([esp+0x20]): Dimensions of the extracted sub-image in pixels.
 * 
 * Algorithm and side effects:
 * 1. Computes total buffer size nBytesPerPixel * nSubWidth * nSubHeight and allocates it via operator new (0x006b27aa).
 * 2. Iterates y from 0 to nSubHeight - 1 and x from 0 to nSubWidth - 1, invoking intrinsic memcpy (rep movsd + rep movsb) to copy nBytesPerPixel bytes from source offset ((y + nStartY) * nSrcWidth + (x + nStartX)) * nBytesPerPixel to destination offset (y * nSubWidth + x) * nBytesPerPixel.
 * 3. Returns the newly allocated buffer pointer (caller owns the allocation).
 * 
 * Compiler notes:
 * Writing direct 2D index arithmetic inside the nested loops lets MSVC 7.1 strength-reduction synthesize the exact row-stride induction variables and stack-slot reuse across all 66 instructions with zero stack delta.
 */

#include <string.h>

unsigned char* __cdecl ExtractTextureSubRegion(
    const unsigned char* pSrcData,
    int nSrcWidth,
    int nSrcHeight,
    int nBytesPerPixel,
    int nStartX,
    int nStartY,
    int nSubWidth,
    int nSubHeight)
{
    unsigned char* pDstData = new unsigned char[nBytesPerPixel * nSubWidth * nSubHeight];
    for (int y = 0; y < nSubHeight; ++y) {
        for (int x = 0; x < nSubWidth; ++x) {
            memcpy(
                &pDstData[(y * nSubWidth + x) * nBytesPerPixel],
                &pSrcData[((y + nStartY) * nSrcWidth + (x + nStartX)) * nBytesPerPixel],
                nBytesPerPixel);
        }
    }
    return pDstData;
}
