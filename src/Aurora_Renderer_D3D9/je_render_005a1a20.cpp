// Function: je_render_005a1a20
// Address:  0x005a1a20 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:32.419Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1a20
/*
 * Notes:
 * Simple 32-bit float field getter in Aurora_Renderer_D3D9.cpp (VA 0x005a1a20, 4 bytes). Purpose: Reads and returns a single-precision IEEE-754 floating-point member stored at offset +0x08 of a D3D9 renderer state or parameter object (such as a Z coordinate, scale, alpha, or timing value). Calling convention: BioWare Aurora/Odyssey __thiscall with zero stack arguments (this passed in ECX, float return value pushed onto x87 ST(0), plain RET with no stack cleanup), modeled here as __fastcall for direct free-function symbol matching. Struct layout: offset 0x00..0x07 opaque header/fields (e.g., vtable + 4-byte field or two floats); offset 0x08 (4 bytes) float m_value. VC7.1 codegen idiom: Under MSVC .NET 2003 (/O2 /Oy), returning a 32-bit float member compiles to a single x87 load (fld DWORD PTR [ecx+0x8]) followed by ret.
 */

#include "je_common.h"

struct AuroraRendererFloatState {
    uint8_t pad00[0x8];
    float m_value;
};

float __fastcall sub_005a1a20(const AuroraRendererFloatState* state) {
    return state->m_value;
}
