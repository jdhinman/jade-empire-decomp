// Function: je_render_005c7d50
// Address:  0x005c7d50 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:31:09.269Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7d50
/*
 * Notes:
 * UnpackColorARGBToFloat4 converts a packed 32-bit Direct3D ARGB color value (0xAARRGGBB) into a four-component normalized floating-point RGBA vector in the range [0.0f, 1.0f]. Using the __cdecl calling convention, it accepts two parameters: pOutRGBA (a pointer to four consecutive 32-bit floats representing R, G, B, A at offsets +0x00, +0x04, +0x08, and +0x0C) and nColorARGB (an unsigned 32-bit packed ARGB color).
 * 
 * The function extracts each 8-bit channel—red via (nColorARGB >> 16) & 0xFF, green via (nColorARGB >> 8) & 0xFF, blue via nColorARGB & 0xFF, and alpha via nColorARGB >> 24—converts each unsigned value to single-precision float, multiplies by 1.0f / 255.0f (0.00392156886f), and writes the resulting R, G, B, and A floats sequentially into pOutRGBA[0..3]. There are no null checks or side effects outside the 16-byte output buffer.
 * 
 * Under MSVC 7.1 /O2, casting an unsigned 32-bit expression to float emits the standard unsigned-to-float correction sequence (test reg, reg; mov [esp+0x8], reg; fild [esp+0x8]; jge; fadd 4294967296.0f) for each channel, reusing the dead nColorARGB parameter slot [esp+0x8] as the x87 integer-load scratch location with zero local stack frame allocation.
 */

void __cdecl UnpackColorARGBToFloat4(float* pOutRGBA, unsigned int nColorARGB) {
    const float fInv255 = 1.0f / 255.0f;
    pOutRGBA[0] = (float)((nColorARGB >> 16) & 0xff) * fInv255;
    pOutRGBA[1] = (float)((nColorARGB >> 8) & 0xff) * fInv255;
    pOutRGBA[2] = (float)(nColorARGB & 0xff) * fInv255;
    pOutRGBA[3] = (float)(nColorARGB >> 24) * fInv255;
}
