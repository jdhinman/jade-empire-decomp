// Function: je_render_00595990
// Address:  0x00595990 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:09.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595990
/*
 * Notes:
 * ComputeMipChainBytes (0x00595990, 164 B) recursively computes the total byte size of a 2D texture mipmap chain given its base dimensions and floating-point bytes-per-pixel factor.
 * 
 * Subsystem & Role:
 * Part of the Aurora D3D9 texture memory management / mipmap sizing utilities. Sums `(int)((float)(nWidth * nHeight) * fBytesPerPixel)` across each mip level by halving both dimensions (`nWidth >> 1`, `nHeight >> 1`) until either dimension reaches `1`.
 * 
 * Parameters & Key Offsets:
 * - `nWidth` (`[esp+0x0c]` -> `esi`): unsigned texture width in pixels at the current mip level.
 * - `nHeight` (`[esp+0x14]` -> `edi`): unsigned texture height in pixels at the current mip level.
 * - `fBytesPerPixel` (`[esp+0x18]`): `float` bytes-per-pixel multiplier (supports fractional values such as `0.5f` for DXT1).
 * 
 * Algorithm & Side Effects:
 * 1. Base case: if `nWidth == 1 || nHeight == 1`, returns `(int)((float)(nWidth * nHeight) * fBytesPerPixel)`.
 * 2. Recursive step: calls `ComputeMipChainBytes(nWidth >> 1, nHeight >> 1, fBytesPerPixel)` and adds `(int)((float)(nWidth * nHeight) * fBytesPerPixel)`. Pure computation with no side effects.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /G7` emits `unsigned int` -> `float` conversion (`fild` + conditional `fadd 4294967296.0f`) followed by inline `fnstcw/or ah, 0xc/fldcw/fistp/fldcw` truncation in both the base-case and recursive-return paths.
 */

int ComputeMipChainBytes(unsigned int nWidth, unsigned int nHeight, float fBytesPerPixel) {
    if (nWidth == 1 || nHeight == 1) {
        return (int)((float)(nWidth * nHeight) * fBytesPerPixel);
    }
    return ComputeMipChainBytes(nWidth >> 1, nHeight >> 1, fBytesPerPixel) + (int)((float)(nWidth * nHeight) * fBytesPerPixel);
}
