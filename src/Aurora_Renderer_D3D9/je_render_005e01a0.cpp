// Function: je_render_005e01a0
// Address:  0x005e01a0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:06.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e01a0
/*
 * Notes:
 * Purpose: Non-virtual forwarding wrapper in Aurora_Renderer_D3D9.cpp (sub_005e01a0, 8 bytes at VA 0x005e01a0) that delegates directly to a member function on an embedded subobject located at byte offset +4 of the enclosing D3D9 renderer object.
 * 
 * Struct Offsets: Offset +0x00 holds a 4-byte header or vtable pointer (m_flags), and offset +0x04 holds the embedded subobject (m_sub of type SubRenderer).
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 (/TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), a non-static __thiscall member function receives `this` in ECX with zero stack arguments (stack_delta = 0). Invoking m_sub.Reset() adjusts ECX by +4 (add ecx, 0x4) to point to &this->m_sub and optimizes the terminal call into a sibling tail-call jump (jmp <rel>).
 * 
 * Edge Cases: Because control transfers directly via jmp, any stack arguments or return value conventions are handled by the target callee, and callers must pass a valid non-null `this` pointer so the +4 offset remains valid.
 */

#include "je_common.h"

struct SubRenderer {
    void Reset();
};

struct AuroraRendererD3D9 {
    uint32_t m_flags;
    SubRenderer m_sub;
    void sub_005e01a0();
};

void AuroraRendererD3D9::sub_005e01a0() {
    m_sub.Reset();
}
