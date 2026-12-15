// Function: je_render_00594150
// Address:  0x00594150 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:14:28.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594150
/*
 * Notes:
 * CLtiVertexStream44::CLtiVertexStream44() (Aurora_Renderer_D3D9.cpp / Lti immediate renderer subsystem, __thiscall, 24 bytes) constructs a 44-byte-stride (`0x2c`) derived vertex stream object inheriting from `CLtiVertexStreamBase`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CLtiVertexStream44*`, passed in `ecx`, returned in `eax`):
 *   - `+0x00`: vtable pointer (set to `0x00702eec` for `CLtiVertexStream44`).
 *   - `+0x04`: `void* m_pBuffer` (base class field, zero-initialized).
 *   - `+0x08`: `int m_nCount` (base class field, zero-initialized).
 *   - `+0x0c`: `int m_nVertexStride` (derived field, initialized to `0x2c` = 44 bytes).
 * 
 * Algorithm & Side Effects:
 * Inlines the `CLtiVertexStreamBase` default constructor to clear `m_pBuffer` and `m_nCount`, writes the `CLtiVertexStream44` vtable pointer, assigns `m_nVertexStride = 0x2c`, and returns `this`.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the base-class vtable store is eliminated as a dead write; `ecx` is copied to `eax` for return, `ecx` is zeroed to clear `+0x4` and `+0x8`, the derived vtable and `0x2c` stride are written directly, and the function returns with no stack frame.
 */

class CLtiVertexStreamBase {
public:
    void* m_pBuffer;
    int m_nCount;

    virtual ~CLtiVertexStreamBase();

    CLtiVertexStreamBase() : m_pBuffer(0), m_nCount(0) {}
};

class CLtiVertexStream44 : public CLtiVertexStreamBase {
public:
    int m_nVertexStride;

    CLtiVertexStream44();
};

CLtiVertexStream44::CLtiVertexStream44() {
    m_nVertexStride = 0x2c;
}
