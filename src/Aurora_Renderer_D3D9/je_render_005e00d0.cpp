// Function: je_render_005e00d0
// Address:  0x005e00d0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:31:02.055Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e00d0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall forwarding thunk (VA 0x005E00D0, 8 bytes) on a wrapper object whose 4-byte header or vptr occupies offset +0x00 and an embedded subobject begins at offset +0x04. Because both the outer method and the inner zero-argument __thiscall target take only ECX and zero stack parameters, MSVC 2003 (/O2 /Ob2 /Oy) optimizes the call into an in-place ECX adjustment (add ecx, 0x4) followed by a sibling tail jump (jmp <rel>) without allocating a stack frame or emitting ret. Modders inspecting callers should note that ECX is shifted to point at +0x04 before entering the callee, and the thunk itself does not validate a null outer pointer (a null ECX becomes 0x4 before the jump).
 */

#include "je_common.h"

struct SubRenderer {
    void Release();
};

struct D3D9Wrapper {
    uint32_t m_nHeader;
    SubRenderer m_subRenderer;

    void sub_005e00d0();
};

void D3D9Wrapper::sub_005e00d0() {
    m_subRenderer.Release();
}
