// Function: je_render_0062fb50
// Address:  0x0062fb50 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:40.711Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb50
/*
 * Notes:
 * Purpose: State-flag setter method in Aurora_Renderer_D3D9.cpp (sub_0062fb50 / je_render_0062fb50), called by je_render_005baa00 to assert bit 0x40 on the D3D9 renderer object. Struct offsets: CAuroraRendererD3D9 has 0x1e5 (485) bytes of preceding fields followed by a single-byte flags field (uint8_t m_nRenderFlags) at offset +0x1e5; bitwise OR with 0x40 sets bit 6 while preserving bits 0-5 and 7 as well as adjacent bytes. ABI & codegen rationale: Declared as a non-static C++ member function to obtain implicit __thiscall (this in ECX, 0 stack arguments, plain ret) without using the reserved __thiscall keyword. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the compiler emits a direct read-modify-write `or BYTE PTR [ecx+0x1e5], 0x40` and `ret` with no prologue or epilogue. Edge cases: Operation is idempotent when bit 0x40 is already set, non-atomic across threads, and assumes a valid non-null renderer this pointer in ECX.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_reserved_000[0x1e5];
    uint8_t m_nRenderFlags;

    void sub_0062fb50();
};

void CAuroraRendererD3D9::sub_0062fb50() {
    m_nRenderFlags |= 0x40;
}
