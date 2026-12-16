// Function: je_render_00619bb0
// Address:  0x00619bb0 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:33:44.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619bb0
/*
 * Notes:
 * ImageGetByteMean (Aurora_Renderer_D3D9.cpp, VA 0x00619bb0, 204 bytes, recovered from unstripped BioWare symbol ImageGetByteMean(unsigned char*, int, int, int, int)) computes the normalized [0.0, 1.0] mean byte value across a 2D raw image buffer. It is called by CTextureResource::FinalizeSurface (je_render_0059aa80) to populate m_fAvgLuminance (+0x18) when synthesizing fallback textures.
 * 
 * Calling Convention & Stack Layout: Standard __cdecl free function taking five 32-bit stack arguments: pPixels ([esp+0x04]), nWidth ([esp+0x08]), nHeight ([esp+0x0C]), nChannels ([esp+0x10]), and nRowStride ([esp+0x14]), returning a 32-bit float on the x87 FPU stack (st(0)). Inside the loop body, edx holds nRowBytes = nWidth * nChannels, edi holds the downward row counter initialized from nHeight, ecx holds the strength-reduced row pointer, ebx holds nRowStride, and eax holds the inner byte index x.
 * 
 * Algorithm & Edge Cases: Computes nRowBytes = nWidth * nChannels, then iterates y from 0 to nHeight - 1. For each row, accumulates each unsigned byte into fRowSum, scales fRowSum by 1.0f / 255.0f (0.003921569f) to avoid intermediate precision loss on large images, and adds it to fTotal. Finally returns fTotal / (float)(nRowBytes * nHeight) via fidiv over the recycled stack argument slot. If nHeight <= 0, the loop is skipped and 0.0f / (nRowBytes * nHeight) is returned (or NaN/Inf if nRowBytes * nHeight == 0).
 * 
 * MSVC .NET 2003 Codegen Rationale: Two idioms are essential for a 100% byte-identical match under /O2 /Ob2 /Oi /Oy /GS /EHsc /G7. First, binding the cast to a local float temporary (float fVal = (float)pPixels[...]; fRowSum += fVal;) triggers MSVC 7.1's 4x inner loop unrolling with interleaved movzx/fild/faddp scheduling. Second, indexing via pPixels[y * nRowStride + x] rather than manually advancing pPixels += nRowStride lets c2.dll's loop strength reducer synthesize the row pointer IV in ecx after the inner counter eax, ordering the auto-unroll epilogue SIB operands as movzx esi, BYTE PTR [ecx+eax*1] instead of [eax+ecx*1].
 */

float ImageGetByteMean(unsigned char* pPixels, int nWidth, int nHeight, int nChannels, int nRowStride) {
    float fTotal = 0.0f;
    int nRowBytes = nWidth * nChannels;
    for (int y = 0; y < nHeight; ++y) {
        float fRowSum = 0.0f;
        for (int x = 0; x < nRowBytes; ++x) {
            float fVal = (float)pPixels[y * nRowStride + x];
            fRowSum += fVal;
        }
        fTotal += fRowSum * (1.0f / 255.0f);
    }
    return fTotal / (float)(nRowBytes * nHeight);
}
