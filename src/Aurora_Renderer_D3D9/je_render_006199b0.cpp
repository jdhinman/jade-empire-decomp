// Function: je_render_006199b0
// Address:  0x006199b0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:27.349Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006199b0
/*
 * Notes:
 * Procedural 8-bit 2D noise texture generator in Aurora_Renderer_D3D9.cpp (VA 0x006199B0, 91 bytes, called by je_render_0061a400). Takes a square texture dimension (size, int32_t) and amplitude multiplier (scale, float) via __cdecl stack arguments ([esp+0x10] and [esp+0x14] after pushing ebx/esi/edi, returning via plain ret). Allocates size * size bytes on the heap via operator new[] (je_crt_006b27aa) and returns the raw uint8_t* buffer in EAX. For each texel i in [0, size*size), it calls CRT rand() (je_crt_006b2cc3), computes signed modulo 128 (producing MSVC's and 0x8000007f / jns / dec / or 0xffffff80 / inc sequence), subtracts 64 to center around zero ([-64, 63]), converts to float via fild using the dead size parameter slot [esp+0x10] (avoiding any local stack frame), multiplies by scale, adds the 127.0f mid-gray bias, and truncates via __ftol2 (je_crt_006b32a0) to uint8_t. Edge cases: size == 0 skips the loop (jle) and returns an empty 0-byte allocation; extreme scale values wrap modulo 256 on uint8_t truncation without clamping, and negative size still yields positive size*size unless overflowing 32-bit int.
 */

#include "je_common.h"
#include <stdlib.h>

uint8_t* __cdecl sub_006199b0(int32_t size, float scale) {
    int32_t total = size * size;
    uint8_t* buf = new uint8_t[total];
    for (int32_t i = 0; i < total; ++i) {
        buf[i] = (uint8_t)((float)(rand() % 128 - 64) * scale + 127.0f);
    }
    return buf;
}
