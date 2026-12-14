// Function: je_render_005996e0
// Address:  0x005996e0 (367 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:18:57.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005996e0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora D3D9 renderer procedural heightmap-to-normalmap converter (`ConvertHeightMapToNormalMap`). Allocates a 32-bit BGRA normal-map pixel buffer from an 8-bit grayscale heightmap by computing wrapped finite differences in X and Y, scaling by `fScale`, normalizing the tangent-space normal vector, and packing each component into `[1, 255]` (`* 127 + 128`) with alpha `0xFF`.
 * 
 * Parameters & Stack Layout (`__cdecl`):
 * - `pHeightMap` (`const unsigned char*`, `[esp+0x24]` after 4 pushes): 8-bit source heightfield.
 * - `nWidth`, `nHeight`: output normal-map dimensions in pixels.
 * - `nSrcWidth`, `nSrcHeight`: source heightfield wrap/stride dimensions for periodic `(x + 1) % nSrcWidth` and `(y + 1) % nSrcHeight` sampling.
 * - `fScale` (`float`): bump-height slope multiplier.
 * - Return value (`eax`): newly allocated `unsigned char*` buffer (`nWidth * nHeight * 4` bytes via `operator new[]` at `0x6B27AA`).
 * 
 * Algorithm & Side Effects:
 * 1. Allocates `pOut = new unsigned char[nWidth * nHeight * 4]`.
 * 2. For each pixel `(x, y)` in `[0, nWidth) x [0, nHeight)`:
 *    - Samples `fCenter`, `fRight` (`(x + 1) % nSrcWidth`), and `fDown` (`(y + 1) % nSrcHeight`), converting bytes to `[0, 1]` via `* (1.0f / 255.0f)`.
 *    - Computes `fDx = (fCenter - fRight) * fScale`, `fDy = (fCenter - fDown) * fScale`, and `fInvLen = 1.0f / sqrt(fDy^2 + fDx^2 + 1.0f)`.
 *    - Packs `R = fInvLen * fDy`, `G = -(fInvLen * fDx)`, `B = fInvLen` via `(unsigned char)(int)(v * 127.0f + 128.0f)` into `pDst[2]`, `pDst[1]`, `pDst[0]`, and sets `pDst[3] = 0xFF`.
 * 
 * Compiler Codegen Details:
 * - Holding `fNy = -(fInvLen * fDx)` in a local prevents MSVC from folding `fchs; fmul 127.0f; fadd 128.0f` into `fmul 127.0f; fsubr 128.0f`, while `/Oi` emits inline `fsqrt` and three `__ftol2` (`0x6B32A0`) conversions.
 */

#include <math.h>

unsigned char* ConvertHeightMapToNormalMap(
    const unsigned char* pHeightMap,
    int nWidth,
    int nHeight,
    int nSrcWidth,
    int nSrcHeight,
    float fScale) {
    unsigned char* pOut = new unsigned char[nWidth * nHeight * 4];
    for (int y = 0; y < nHeight; y++) {
        for (int x = 0; x < nWidth; x++) {
            float fCenter = (float)pHeightMap[y * nSrcWidth + x] * 0.0039215689f;
            float fRight = (float)pHeightMap[y * nSrcWidth + ((x + 1) % nSrcWidth)] * 0.0039215689f;
            float fDown = (float)pHeightMap[((y + 1) % nSrcHeight) * nSrcWidth + x] * 0.0039215689f;
            float fDx = (fCenter - fRight) * fScale;
            float fDy = (fCenter - fDown) * fScale;
            float fInvLen = 1.0f / (float)sqrt(fDy * fDy + fDx * fDx + 1.0f);
            unsigned char* pDst = &pOut[(y * nWidth + x) * 4];
            float fNy = -(fInvLen * fDx);
            pDst[2] = (unsigned char)(int)(fInvLen * fDy * 127.0f + 128.0f);
            pDst[1] = (unsigned char)(int)(fNy * 127.0f + 128.0f);
            pDst[0] = (unsigned char)(int)(fInvLen * 127.0f + 128.0f);
            pDst[3] = 0xFF;
        }
    }
    return pOut;
}
