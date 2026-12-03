// Function: je_render_005e0440
// Address:  0x005e0440 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:33.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0440
/*
 * Notes:
 * Purpose: Compact 4-byte helper in Aurora_Renderer_D3D9.cpp (VA 0x005e0440) that computes and returns an address 4 bytes prior to the pointer passed in ECX. In BioWare Aurora/Odyssey C++ renderer code, this pattern commonly arises from either a secondary-base-to-derived pointer adjustment (adjustor/getter offsetting past a 4-byte primary vptr) or stepping back one 32-bit element in a buffer or iterator.
 * Struct Layout: Offset -0x04 relative to the incoming ECX pointer corresponds to the preceding 32-bit word or outer object start.
 * Calling Convention: 32-bit x86 __thiscall (modeled as __fastcall with the pointer in ECX and zero stack arguments, returning the adjusted pointer in EAX with plain ret).
 * VC7.1 Codegen Idioms: MSVC .NET 2003 (/O2 /Oy) lowers `cursor - 1` on a 4-byte-element pointer directly into a single 3-byte `lea eax, [ecx-0x4]` instruction rather than `mov eax, ecx; sub eax, 4`, followed by a 1-byte `ret`.
 */

#include "je_common.h"

uint32_t* __fastcall sub_005e0440(uint32_t* cursor) {
    return cursor - 1;
}
