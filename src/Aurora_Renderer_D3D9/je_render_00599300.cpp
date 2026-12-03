// Function: je_render_00599300
// Address:  0x00599300 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:56.061Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599300
/*
 * Notes:
 * Purpose: Non-static member accessor in Aurora_Renderer_D3D9.cpp that reads a signed 16-bit renderer state or index field and returns it widened to a 32-bit signed integer.
 * 
 * Struct Offsets: On AuroraRendererD3D9, 0x96 (150) bytes of preceding fields sit before the 2-byte int16_t member at offset +0x96 (2-byte aligned, no extra padding required).
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 (cl.exe 13.10.3077) with /TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, defining sub_00599300 as a zero-argument class member function uses the implicit __thiscall convention (this in ECX, 0 stack arguments, plain ret). Returning int32_t from an int16_t field causes the compiler to emit movsx eax, WORD PTR [ecx+0x96] followed by ret (8 bytes total).
 * 
 * Edge Cases: Because movsx sign-extends rather than zero-extends, values in [-32768, -1] (such as -1 invalid/sentinel IDs or flags) remain negative when promoted to 32-bit EAX. Callers and hooks must pass a valid renderer instance in ECX and preserve the 16-bit signed width at +0x96.
 */

#include "je_common.h"

struct AuroraRendererD3D9 {
    uint8_t pad_00[0x96];
    int16_t m_value;
    int32_t sub_00599300();
};

int32_t AuroraRendererD3D9::sub_00599300() {
    return this->m_value;
}
