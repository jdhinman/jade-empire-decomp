// Function: je_render_00594110
// Address:  0x00594110 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:13:40.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594110
/*
 * Notes:
 * CLtiVertexStream28::CLtiVertexStream28() (Aurora_Renderer_D3D9.cpp / Lti immediate renderer subsystem, __thiscall, 24 bytes) constructs a 28-byte-stride (`0x1c`) derived vertex stream / buffer object inheriting from `CLtiVertexStreamBase`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CLtiVertexStream28*`, passed in `ecx`, returned in `eax`):
 *   - `+0x00`: vtable pointer (set to `0x00702ed4` for `CLtiVertexStream28`).
 *   - `+0x04`: `void* m_pBuffer` (base class field, zero-initialized).
 *   - `+0x08`: `int m_nCount` (base class field, zero-initialized).
 *   - `+0x0c`: `int m_nVertexStride` (derived field, initialized to `0x1c` = 28 bytes).
 * 
 * Algorithm & Side Effects:
 * Inlines the `CLtiVertexStreamBase` default constructor to clear `m_pBuffer` and `m_nCount` to zero, installs the derived class vtable pointer, sets `m_nVertexStride = 0x1c`, and returns `this`.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the compiler eliminates the dead base-class vtable store, preserves `this` in `eax`, zeroes `ecx` (`xor ecx, ecx`) to clear `+0x4` and `+0x8`, writes the derived vtable to `[eax]` and `0x1c` to `[eax+0xc]`, and returns without touching the stack.
 */

class CLtiVertexStreamBase {
public:
    void* m_pBuffer;
    int m_nCount;

    virtual ~CLtiVertexStreamBase();

    CLtiVertexStreamBase() : m_pBuffer(0), m_nCount(0) {}
};

class CLtiVertexStream28 : public CLtiVertexStreamBase {
public:
    int m_nVertexStride;

    CLtiVertexStream28();
};

CLtiVertexStream28::CLtiVertexStream28() {
    m_nVertexStride = 0x1c;
}
