// Function: je_render_0059a120
// Address:  0x0059a120 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:59:50.098Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a120
/*
 * Notes:
 * Computes the total byte size of a 4x4 block-compressed (DXT/S3TC) mipmap chain (`ComputeDxtMipChainSize`, 0x0059a120), summing `((w + 3) / 4) * ((h + 3) / 4) * nBlockBytes` across mip levels and optionally rounding the total up to a 128-byte boundary. Called during D3D9 texture buffer sizing (0x005c8660).
 * 
 * Parameters:
 * - `nWidth`, `nHeight`: base mip level dimensions in texels (`int`).
 * - `nBlockBytes`: bytes per 4x4 texel block (e.g., `8` for DXT1, `16` for DXT3/DXT5).
 * - `nMipCount`: maximum mip levels to include, or `0` to include the full chain down to `1x1`.
 * - `bAlign128`: `bool`; when true, pads the final byte count up to the next multiple of `128`.
 * 
 * Algorithm and edge cases:
 * - Computes level 0 size `((nWidth + 3) / 4) * ((nHeight + 3) / 4) * nBlockBytes` and sets `nLevel = 1`.
 * - Loops while `(nMipCount == 0 || nLevel < nMipCount) && (nWidth > 1 || nHeight > 1)`: halves any dimension greater than `1` via arithmetic right shift (`>>= 1`), adds the level's block size to `nSize`, and increments `nLevel`.
 * - When `bAlign128` is true, adds `(128 - (nSize % 128)) % 128` to `nSize` (adding `0` if already aligned).
 * 
 * Compiler codegen notes:
 * - Signed division by `4` expands to `cdq; and edx, 3; add eax, edx; sar reg, 2`, and the signed `% 128` alignment idiom expands to two `and reg, 0x8000007f; jns; dec; or -128; inc` sequences after popping callee-saved registers, matching all 71 instructions with zero local stack frame.
 */

int ComputeDxtMipChainSize(int nWidth, int nHeight, int nBlockBytes, int nMipCount, bool bAlign128) {
    int nSize = ((nWidth + 3) / 4) * ((nHeight + 3) / 4) * nBlockBytes;
    int nLevel = 1;

    while ((nMipCount == 0 || nLevel < nMipCount) && (nWidth > 1 || nHeight > 1)) {
        if (nWidth > 1) {
            nWidth >>= 1;
        }
        if (nHeight > 1) {
            nHeight >>= 1;
        }
        nSize += ((nWidth + 3) / 4) * ((nHeight + 3) / 4) * nBlockBytes;
        ++nLevel;
    }

    if (bAlign128) {
        nSize += (128 - (nSize % 128)) % 128;
    }
    return nSize;
}
