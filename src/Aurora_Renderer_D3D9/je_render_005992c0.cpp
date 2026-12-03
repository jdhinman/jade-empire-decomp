// Function: je_render_005992c0
// Address:  0x005992c0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:04.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005992c0
/*
 * Notes:
 * Simple 32-bit field getter in Aurora_Renderer_D3D9.cpp (VA 0x005992c0, 4 bytes). Purpose: Reads and returns a 32-bit unsigned integer or pointer-sized handle stored at offset +0x5C of a D3D9 renderer resource/object instance. Calling convention: BioWare Aurora/Odyssey __thiscall with zero stack arguments (this passed in ECX, return value in EAX, plain RET with no stack cleanup), represented here via __fastcall for exact free-function symbol binding. Struct layout: offset 0x00..0x5B opaque object fields; offset 0x5C (4 bytes) m_handle/value field. VC7.1 codegen idiom: Under MSVC .NET 2003 (/O2 /Oy), a leaf getter reading a single 32-bit member at offset +0x5C compiles directly to a two-instruction sequence (mov eax, DWORD PTR [ecx+0x5c]; ret) with frame pointer omission.
 */

#include "je_common.h"

struct AuroraRendererResource {
    uint8_t pad00[0x5c];
    uint32_t m_handle;
};

uint32_t __fastcall sub_005992c0(const AuroraRendererResource* resource) {
    return resource->m_handle;
}
