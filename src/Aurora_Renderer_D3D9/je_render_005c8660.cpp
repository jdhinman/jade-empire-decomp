// Function: je_render_005c8660
// Address:  0x005c8660 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:56:57.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8660
/*
 * Notes:
 * Computes the total byte size of a D3D9 2D or cubemap texture including mipmap chain and 128-byte per-face alignment (`ComputeTextureMemorySize`, `Aurora_Renderer_D3D9.cpp`, `__cdecl`, called by `0x005cb090`).
 * 
 * Parameters (`__cdecl`):
 * - `nFaces`: Number of texture faces (e.g. `1` for 2D textures, `6` for cubemaps).
 * - `nWidth`, `nHeight`: Base mip dimensions in pixels.
 * - `nBytesPerPixel`: Uncompressed bytes per pixel (`4` also selects 16-byte DXT3/DXT5 blocks vs 8-byte DXT1 blocks when `bCompressed` is true).
 * - `nMipLevels`: Number of mip levels; `0` requests auto-counting the full chain down to `0x0`.
 * - `bCompressed`: `true` for DXT block-compressed formats, `false` for uncompressed formats.
 * 
 * Algorithm & side effects:
 * 1. If `bCompressed` is true, selects `nBlockBytes = (nBytesPerPixel == 4) ? 16 : 8` and delegates to `ComputeCompressedSurfaceSize(nWidth, nHeight, nBlockBytes, nMipLevels, 1)` (`0x0059a120`).
 * 2. Otherwise:
 *    - If `nMipLevels == 0`, loops while `nWidth > 0 || nHeight > 0`, dividing `nWidth` and `nHeight` by 2 and incrementing `nMipLevels` (note: original engine quirk divides the parameter variables in place rather than local copies).
 *    - Sums `nWidth * nHeight * nBytesPerPixel` across `nMipLevels` iterations, halving `nWidth` and `nHeight` each step and clamping each dimension to at least `1`.
 *    - Pads `nFaceSize` to a 128-byte boundary via `nFaceSize += (128 - (nFaceSize % 128)) % 128`.
 * 3. Returns `nFaceSize * nFaces`.
 * 
 * Compiler codegen notes:
 * - Signed `% 128` emits MSVC 7.1's exact `and 0x8000007f; jns; dec; or 0xffffff80; inc` sequence twice, and sharing `return nFaceSize * nFaces;` after the `if`/`else` produces the exact tail-duplicated `imul` in the compressed branch across all 92 instructions.
 */

int ComputeCompressedSurfaceSize(int nWidth, int nHeight, int nBlockBytes, int nMipLevels, int nDepth);

int ComputeTextureMemorySize(
    int nFaces,
    int nWidth,
    int nHeight,
    int nBytesPerPixel,
    int nMipLevels,
    bool bCompressed)
{
    int nFaceSize = 0;

    if (bCompressed) {
        int nBlockBytes = (nBytesPerPixel == 4) ? 16 : 8;
        nFaceSize = ComputeCompressedSurfaceSize(nWidth, nHeight, nBlockBytes, nMipLevels, 1);
    } else {
        if (nMipLevels == 0) {
            while (nWidth > 0 || nHeight > 0) {
                nWidth /= 2;
                nHeight /= 2;
                nMipLevels++;
            }
        }

        for (int i = 0; i < nMipLevels; i++) {
            nFaceSize += nWidth * nHeight * nBytesPerPixel;
            nWidth /= 2;
            nHeight /= 2;
            if (nWidth < 1) {
                nWidth = 1;
            }
            if (nHeight < 1) {
                nHeight = 1;
            }
        }

        nFaceSize += (128 - (nFaceSize % 128)) % 128;
    }

    return nFaceSize * nFaces;
}
