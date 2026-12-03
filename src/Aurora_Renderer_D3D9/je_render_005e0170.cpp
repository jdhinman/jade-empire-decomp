// Function: je_render_005e0170
// Address:  0x005e0170 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:31:51.284Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0170
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall forwarding wrapper (VA 0x005E0170, 8 bytes, 0 callee-popped stack arguments) on a D3D9 renderer wrapper class (`D3D9ResourceWrapper`). The outer object reserves a 4-byte field at offset +0x00 (`m_pad00`, typically a vtable pointer or handle header) followed by an embedded subobject (`m_inner`) at offset +0x04. Calling `m_inner.Cleanup()` under MSVC .NET 2003 /O2 /Ob2 triggers sibling tail-call optimization: the compiler increments `ecx` (`this`) by `0x4` (`add ecx, 0x4`) to form `&this->m_inner` and jumps directly (`jmp <rel>`) to the out-of-line `__thiscall` target method without allocating a stack frame or modifying stack alignment. Edge cases: assumes a non-null outer `this` pointer; any return value in `eax` or x87 `st(0)` from the target is passed through transparently to the caller.
 */

#include "je_common.h"

struct InnerObject {
    void Cleanup();
};

struct D3D9ResourceWrapper {
    uint32_t m_pad00;
    InnerObject m_inner;

    void sub_005e0170();
};

void D3D9ResourceWrapper::sub_005e0170() {
    m_inner.Cleanup();
}
