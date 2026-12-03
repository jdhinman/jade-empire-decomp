// Function: je_render_005e0190
// Address:  0x005e0190 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:04.598Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0190
/*
 * Notes:
 * Purpose: 8-byte forwarding wrapper in Aurora_Renderer_D3D9.cpp (sub_005e0190) that delegates execution directly to an embedded subobject method. Struct layout and offsets: CAuroraRendererD3D9 contains a 4-byte field at +0x0 (such as a primary vtable pointer or header word) followed by SubObject m_sub at offset +0x4. ABI and codegen rationale: Non-static member functions on x86 MSVC .NET 2003 implicitly use __thiscall with `this` passed in ECX. Under /O2 /Oy, tail-calling m_sub.Forward() adjusts ECX by +0x4 (`add ecx, 0x4`) to pass `&this->m_sub` and emits a sibling tail jump (`jmp <rel>`) rather than `call` plus `ret`. Edge cases: `this` in ECX is assumed non-null prior to pointer adjustment, and the target method must take zero stack arguments so the existing return address and caller stack remain balanced.
 */

#include "je_common.h"

struct SubObject {
    void Forward();
};

class CAuroraRendererD3D9 {
public:
    uint32_t m_vtable;
    SubObject m_sub;
    void sub_005e0190();
};

void CAuroraRendererD3D9::sub_005e0190() {
    m_sub.Forward();
}
