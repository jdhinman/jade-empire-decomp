// Function: je_render_005940f0
// Address:  0x005940f0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:15:24.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005940f0
/*
 * Notes:
 * Default constructor (`CLtiImmBuffer20::CLtiImmBuffer20`) for a 20-byte-stride immediate-mode vertex buffer class in the Lti immediate renderer (`.\Lti\ImmRender.cpp` / `Aurora_Renderer_D3D9.cpp`), sister class to the 24-byte-stride buffer (`CLtiImmBuffer24`). Inherits from the polymorphic immediate buffer base class (`CLtiImmBufferBase`).
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Pointer to the 16-byte buffer descriptor instance.
 * - `+0x00` (`vftable`): Virtual function table pointer (`0x00702EC8`) for the 20-byte vertex format specialization.
 * - `+0x04` (`m_nVertexCount`, `uint32_t`): Base-class vertex count, zero-initialized.
 * - `+0x08` (`m_pVertexData`, `void*`): Base-class backing vertex buffer pointer, initialized to `NULL`.
 * - `+0x0C` (`m_nVertexStride`, `uint32_t`): Derived-class vertex stride in bytes, initialized to `0x14` (20 bytes per vertex).
 * 
 * Algorithm and Side Effects:
 * - Preserves `this` in `EAX` per MSVC constructor ABI.
 * - Executes the inlined `CLtiImmBufferBase` constructor to zero `+0x04` and `+0x08` using a shared `xor ecx, ecx` register.
 * - Writes the derived class `vftable` pointer at `[eax]` (dead-store-eliminating the base vtable store), initializes `m_nVertexStride` to `0x14`, and returns `this`.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), inlining the polymorphic base constructor places the two zero-stores (`+0x04`, `+0x08`) ahead of the derived `vftable` write at `+0x00`, yielding an exact 7-instruction, 24-byte match with zero stack delta.
 */

#include "je_common.h"

struct CLtiImmBufferBase {
    uint32_t m_nVertexCount;
    void* m_pVertexData;

    CLtiImmBufferBase() : m_nVertexCount(0), m_pVertexData(0) {}
    virtual void Release();
};

struct CLtiImmBuffer20 : public CLtiImmBufferBase {
    uint32_t m_nVertexStride;

    CLtiImmBuffer20();
    virtual void Release();
};

CLtiImmBuffer20::CLtiImmBuffer20() {
    m_nVertexStride = 0x14;
}
