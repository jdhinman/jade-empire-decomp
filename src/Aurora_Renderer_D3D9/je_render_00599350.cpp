// Function: je_render_00599350
// Address:  0x00599350 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:16.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599350
/*
 * Notes:
 * Purpose: Simple read-only accessor method in Aurora_Renderer_D3D9.cpp (sub_00599350) that reads a signed 16-bit field and returns it widened to a 32-bit signed integer (int32_t). Struct offsets: The receiver object (this in ECX) contains 0x94 bytes of preceding state followed by an int16_t field at byte offset 0x94 ([ecx+0x94]). ABI and codegen rationale: As a non-static C++ member function in MSVC .NET 2003, it uses __thiscall implicitly (explicit __thiscall raises C4234) with 0 stack arguments, producing a plain ret. Returning int32_t from an int16_t member under /O2 /Oy causes cl.exe to emit movsx eax, WORD PTR [ecx+0x94] with no frame pointer setup. Edge cases: Sign extension preserves negative 16-bit values (bit 15 set) across the full 32-bit EAX register, and no null check is performed on this before dereferencing ECX+0x94.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad00[0x94];
    int16_t m_nValue;

    int32_t sub_00599350();
};

int32_t CAuroraRendererD3D9::sub_00599350() {
    return m_nValue;
}
