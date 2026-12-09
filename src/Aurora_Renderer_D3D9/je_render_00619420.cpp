// Function: je_render_00619420
// Address:  0x00619420 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:46:38.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619420
/*
 * Notes:
 * Flips a raw 2D pixel buffer vertically in place (`FlipImageVertical`) by copying rows in reverse vertical order into a temporary heap buffer and copying the result back.
 * 
 * Subsystem & Signature:
 * - Part of the Aurora D3D9 image/texture loading pipeline (`Aurora_Renderer_D3D9.cpp`), called by `0x0061a160`.
 * - `__cdecl void FlipImageVertical(uint8_t* pPixels, int nWidth, int nHeight, int nBytesPerPixel)`.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nTotalBytes = nWidth * nHeight * nBytesPerPixel` and allocates a temporary scratch buffer of that size via `malloc` / `operator new[]` (`0x006b27aa`).
 * 2. Iterates `y` from `0` to `nHeight - 1` and `x` from `0` to `nWidth - 1`, copying each pixel (`nBytesPerPixel` bytes) from `pPixels + (y * nWidth + x) * nBytesPerPixel` to `pScratch + ((nHeight - 1 - y) * nWidth + x) * nBytesPerPixel` using intrinsic `memcpy`.
 * 3. Copies `nTotalBytes` back from `pScratch` into `pPixels` and releases `pScratch` via `free` / `operator delete[]` (`0x006b2306`).
 * 
 * Edge Cases & Compiler Codegen:
 * - Non-positive `nHeight` skips the outer loop (still allocating, copying `nTotalBytes`, and freeing); non-positive `nWidth` skips the inner loop per row.
 * - MSVC 7.1 `/O2 /Oi` strength-reduces the 2D indexing into row pointers advancing by `+nWidth * nBytesPerPixel` (source) and `-nWidth * nBytesPerPixel` (destination), expands `memcpy` inline to `rep movsd` + `rep movsb`, and allocates a 0x18-byte local spill frame.
 */

#include "je_common.h"
#include <string.h>

extern "C" {
    void* malloc(size_t size);
    void free(void* ptr);
}

void FlipImageVertical(uint8_t* pPixels, int nWidth, int nHeight, int nBytesPerPixel) {
    int nTotalBytes = nWidth * nHeight * nBytesPerPixel;
    uint8_t* pScratch = (uint8_t*)malloc(nTotalBytes);
    for (int y = 0; y < nHeight; ++y) {
        for (int x = 0; x < nWidth; ++x) {
            memcpy(
                pScratch + ((nHeight - 1 - y) * nWidth + x) * nBytesPerPixel,
                pPixels + (y * nWidth + x) * nBytesPerPixel,
                nBytesPerPixel
            );
        }
    }
    memcpy(pPixels, pScratch, nTotalBytes);
    free(pScratch);
}
