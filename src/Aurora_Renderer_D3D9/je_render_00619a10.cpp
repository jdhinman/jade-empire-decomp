// Function: je_render_00619a10
// Address:  0x00619a10 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:38:12.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619a10
/*
 * Notes:
 * ImageGetPerlinPixel (VA 0x00619a10, 122 bytes, Aurora_Renderer_D3D9) evaluates a multi-octave 2D Perlin noise pixel for procedural texture generation (`PerlinTextureController` / `je_render_0061a400`) by summing centered samples across `nNumOctaves` precomputed octave noise grids at doubling frequencies. Calling convention & ABI: free `__cdecl` function with 6 stack arguments (`ppOctaves` at `[esp+0x4]`, `nX` at `[esp+0x8]`, `nY` at `[esp+0xc]`, `nStartFreq` at `[esp+0x10]`, `nNumOctaves` at `[esp+0x14]`, `nImageSize` at `[esp+0x18]` on entry), caller-cleaned stack (`ret`), returning the final 8-bit pixel value in `AL` (computed via `mov al, bl; ... add eax, 0x7f`). Parameters & relationships: `ppOctaves` is an array of `nNumOctaves` pointers to 2D `unsigned char` noise tables; each iteration calls `SamplePerlinOctave` (`je_render_00619890`, `__cdecl`, 5 args: `pOctave`, `fU * nCurFreq`, `fV * nCurFreq`, `nCurFreq`, `nCurFreq`), subtracts bias `127` (`0x7f`), accumulates into `nAccum` (`ebx`), doubles `nCurFreq` (`add esi, esi`), and restores the `+ 127` bias on return. Edge cases & invariants: When `nNumOctaves <= 0`, the loop is bypassed via `test ebp, ebp; jle` and `127` (neutral mid-gray) is returned; `nImageSize` must be non-zero because `(float)nX / (float)nImageSize` and `(float)nY / (float)nImageSize` are evaluated before the loop guard; accumulation wraps modulo 256 when truncated to `unsigned char` before adding 127. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: Declaring `int nCurFreq = nStartFreq;` BEFORE computing `fU` and `fV` keeps `esi` live ahead of the `jle` guard (preventing `push esi`/`pop esi` from shrink-wrapping past `jle`), reuses dead argument slots `[esp+0x18]` (`nX`), `[esp+0x28]` (`nImageSize`), and `[esp+0x20]` (`nStartFreq`) for `fU`, `fV`, and `fild DWORD PTR [esp+0x20]` without allocating any extra stack frame (`stack_delta = 0`), and emits the exact 47/47 instruction match.
 */

extern unsigned char SamplePerlinOctave(unsigned char* pOctave, float fU, float fV, int nWidth, int nHeight);

unsigned char ImageGetPerlinPixel(unsigned char** ppOctaves, int nX, int nY, int nStartFreq, int nNumOctaves, int nImageSize) {
    int nCurFreq = nStartFreq;
    float fU = (float)nX / (float)nImageSize;
    float fV = (float)nY / (float)nImageSize;
    int nAccum = 0;
    for (int i = 0; i < nNumOctaves; ++i) {
        nAccum += (int)SamplePerlinOctave(ppOctaves[i], fU * (float)nCurFreq, fV * (float)nCurFreq, nCurFreq, nCurFreq) - 127;
        nCurFreq *= 2;
    }
    return (unsigned char)nAccum + 127;
}
