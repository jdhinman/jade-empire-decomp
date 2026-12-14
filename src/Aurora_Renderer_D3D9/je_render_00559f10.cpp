// Function: je_render_00559f10
// Address:  0x00559f10 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:32:44.463Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00559f10
/*
 * Notes:
 * Unpacks a global 32-bit packed RGBA color value in the Aurora D3D9 renderer into a 4-component normalized floating-point color vector in [0.0, 1.0].
 * 
 * Parameters & Struct Layout:
 * - pOutColor (Vector4*): output pointer receiving the four normalized channel floats (x at +0x0, y at +0x4, z at +0x8, w at +0xc).
 * - g_dwPackedColor (global uint32_t): packed 8-bit-per-channel color dword (byte 0 -> x, byte 1 -> y, byte 2 -> z, byte 3 -> w).
 * 
 * Algorithm & Side Effects:
 * - Extracts each 8-bit channel via (g_dwPackedColor >> (8 * k)) & 0xff, converts it to float, and divides by 255.0f (strength-reduced to multiplication by 1.0f / 255.0f).
 * - Writes the four resulting floats into pOutColor->x, pOutColor->y, pOutColor->z, and pOutColor->w.
 * 
 * Compiler Codegen:
 * - For channel 0, MSVC 7.1 masks the 32-bit unsigned value with 0xff and emits the standard unsigned-int-to-float conversion guard (test eax, eax; fild; jge; fadd 2^32).
 * - For channels 1..3, MSVC folds the right-shift and 0xff mask into direct byte loads (movzx reg, BYTE PTR [g_dwPackedColor + k]) and reuses the stack argument slot [esp+0x8] as the fild temporary.
 */

#include "je_common.h"

extern uint32_t g_dwPackedColor;

void UnpackGlobalColor(Vector4* pOutColor) {
    pOutColor->x = (float)(g_dwPackedColor & 0xff) / 255.0f;
    pOutColor->y = (float)((g_dwPackedColor >> 8) & 0xff) / 255.0f;
    pOutColor->z = (float)((g_dwPackedColor >> 16) & 0xff) / 255.0f;
    pOutColor->w = (float)((g_dwPackedColor >> 24) & 0xff) / 255.0f;
}
