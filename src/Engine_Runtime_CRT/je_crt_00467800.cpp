// Function: je_crt_00467800
// Address:  0x00467800 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:19:34.374Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467800
/*
 * Notes:
 * Free function SetAmbientColorRGBA(float fR, float fG, float fB, float fA) in the lighting/rendering color subsystem (0x00467800, 205 bytes, __cdecl, 4-byte scratch stack slot via push ecx, 0 calls, 0 branches).
 * 
 * Role and Algorithm:
 * Converts four normalized floating-point RGBA color channels in [0.0, 1.0] into a packed 32-bit Direct3D ARGB color value and stores it into the global g_dwAmbientColor (0x0076f880, initial value 0xFF8A7850).
 * Each channel is multiplied by 255.0f (0x006e8c04), truncated toward zero to an integer, masked to 8 bits (& 0xFF), and packed in D3DCOLOR_ARGB byte order: (nA << 24) | (nR << 16) | (nG << 8) | nB.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 expands each float-to-int conversion inline using the x87 control-word truncation sequence (fnstcw / or ah, 0x0C / fldcw / fistp / fldcw) without calling _ftol2, evaluating channels in R, A, G, B order and accumulating into ecx via left-shifts by 8 and bitwise ORs while reusing the dead stack argument slots [esp+0x8] and [esp+0x14].
 */

extern unsigned int g_dwAmbientColor;

void SetAmbientColorRGBA(float fR, float fG, float fB, float fA) {
    unsigned int nR = (unsigned int)(int)(fR * 255.0f) & 0xff;
    unsigned int nA = (unsigned int)(int)(fA * 255.0f) & 0xff;
    unsigned int nG = (unsigned int)(int)(fG * 255.0f) & 0xff;
    unsigned int nB = (unsigned int)(int)(fB * 255.0f) & 0xff;
    g_dwAmbientColor = (nA << 24) | (nR << 16) | (nG << 8) | nB;
}
