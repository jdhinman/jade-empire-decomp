// Function: je_render_00594130
// Address:  0x00594130 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:14:04.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594130
/*
 * Notes:
 * CLtiVertexStream36::CLtiVertexStream36() (Aurora_Renderer_D3D9.cpp / Lti immediate renderer subsystem, __thiscall, 24 bytes) constructs a 36-byte-stride (`0x24`) derived vertex stream object inheriting from `CLtiVertexStreamBase`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CLtiVertexStream36*`, passed in `ecx`, returned in `eax`):
 *   - `+0x00`: vtable pointer (set to `0x00702ee0` for `CLtiVertexStream36`).
 *   - `+0x04`: `void* m_pBuffer` (base class field, zero-initialized).
 *   - `+0x08`: `int m_nCount` (base class field, zero-initialized).
 *   - `+0x0c`: `int m_nVertexStride` (derived field, initialized to `0x24` = 36 bytes).
 * 
 * Algorithm & Side Effects:
 * Inlines the `CLtiVertexStreamBase` default constructor to zero `m_pBuffer` and `m_nCount`, installs the `CLtiVertexStream36` vtable pointer, assigns `m_nVertexStride = 0x24`, and returns `this`.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the dead base-class vtable write is eliminated; the compiler moves `ecx` to `eax`, zeroes `ecx` (`xor ecx, ecx`) to clear `+0x4` and `+0x8`, writes the derived vtable to `[eax]` and `0x24` to `[eax+0xc]`, and returns with zero stack usage.
 */

class CLtiVertexStreamBase {
public:
    void* m_pBuffer;
    int m_nCount;

    virtual ~CLtiVertexStreamBase();

    CLtiVertexStreamBase() : m_pBuffer(0), m_nCount(0) {}
};

class CLtiVertexStream36 : public CLtiVertexStreamBase {
public:
    int m_nVertexStride;

    CLtiVertexStream36();
};

CLtiVertexStream36::CLtiVertexStream36() {
    m_nVertexStride = 0x24;
}
