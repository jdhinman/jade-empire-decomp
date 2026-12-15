// Function: je_render_005940d0
// Address:  0x005940d0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:14:42.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005940d0
/*
 * Notes:
 * Default constructor (`CLtiImmBuffer24::CLtiImmBuffer24`) for a 24-byte-stride immediate-mode vertex buffer class in the Lti immediate renderer (`.\Lti\ImmRender.cpp` / `Aurora_Renderer_D3D9.cpp`). Inherits from the polymorphic immediate buffer base class (`CLtiImmBufferBase`).
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Pointer to the 16-byte buffer descriptor instance.
 * - `+0x00` (`vftable`): Virtual function table pointer (`0x00702EBC`) for the 24-byte vertex format specialization.
 * - `+0x04` (`m_nVertexCount`, `uint32_t`): Base-class vertex count, zero-initialized.
 * - `+0x08` (`m_pVertexData`, `void*`): Base-class backing vertex buffer pointer, initialized to `NULL`.
 * - `+0x0C` (`m_nVertexStride`, `uint32_t`): Derived-class vertex stride in bytes, initialized to `0x18` (24 bytes per vertex).
 * 
 * Algorithm and Side Effects:
 * - Preserves `this` in `EAX` per MSVC constructor ABI.
 * - Executes the inlined `CLtiImmBufferBase` constructor to zero `+0x04` and `+0x08` using a shared `xor ecx, ecx` register.
 * - Writes the derived class `vftable` pointer at `[eax]` (dead-store-eliminating the base vtable store), initializes `m_nVertexStride` to `0x18`, and returns `this`.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), inlining the polymorphic base constructor naturally places the two zero-stores (`+0x04`, `+0x08`) before the derived `vftable` write at `+0x00`, matching all 7 instructions (24 bytes) with zero stack delta.
 */

#include "je_common.h"

struct CLtiImmBufferBase {
    uint32_t m_nVertexCount;
    void* m_pVertexData;

    CLtiImmBufferBase() : m_nVertexCount(0), m_pVertexData(0) {}
    virtual void Release();
};

struct CLtiImmBuffer24 : public CLtiImmBufferBase {
    uint32_t m_nVertexStride;

    CLtiImmBuffer24();
    virtual void Release();
};

CLtiImmBuffer24::CLtiImmBuffer24() {
    m_nVertexStride = 0x18;
}
