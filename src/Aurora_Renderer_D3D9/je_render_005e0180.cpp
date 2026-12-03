// Function: je_render_005e0180
// Address:  0x005e0180 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:31:39.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0180
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp member forwarding thunk (VA 0x005E0180, 8 bytes). Under MSVC .NET 2003 (/O2 /Ob2 /Oy), this __thiscall method receives the parent object pointer in ECX, advances ECX by +0x04 bytes (past the 4-byte leading header or primary base vtable pointer at +0x00) to obtain the address of an embedded subobject or secondary base class at offset +0x04, and performs a sibling tail call (jmp <rel>) to the external target method without creating a stack frame. The callee is responsible for any stack cleanup if parameters exist, though this thunk forwards 0 stack arguments. Note that if the caller invokes sub_005e0180 with a null or invalid `this` pointer, adding +0x04 yields a non-null offset pointer (0x00000004) before jumping, so null checks must occur prior to invocation or inside the target callee.
 */

#include "je_common.h"

struct RendererSubObject {
    void Cleanup();
};

struct AuroraRendererD3D9 {
    uint32_t m_nHeader;
    RendererSubObject m_subObject;

    void sub_005e0180();
};

void AuroraRendererD3D9::sub_005e0180() {
    m_subObject.Cleanup();
}
