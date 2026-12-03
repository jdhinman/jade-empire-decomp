// Function: je_render_0064b4b0
// Address:  0x0064b4b0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:40.767Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b4b0
/*
 * Notes:
 * Purpose: Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0064b4b0, 87 bytes, ret 0x14) that writes a 16-byte Vector4 (x, y, z, w) at a given index in a dynamic array, expanding the array size to index + 1 when index >= num. Struct offsets: on the renderer object (ecx/esi), +0x38 stores the embedded Vec4Array (element* at +0x38, int32_t num at +0x3c, int32_t array_size at +0x40), with 16-byte Vector4 stride (shl edi, 4). ABI/codegen rationale: 5 stack parameters (int32_t index, float x, y, z, w) cleaned by ret 0x14. Calling an inline SetNum(index + 1) method inside if (index >= m_arr.num) triggers MSVC 2003 (/O2 /Ob2) to shrink-wrap push/pop ebp inside the cold branch and cache &m_arr (esi+0x38) in ebp across je_render_0064a2c0(index + 1) before storing num at [ebp+0x4]. Direct per-component assignments reload [esi+0x38] four times and emit x87 fld/fstp stores at +0x0..+0xc. Edge cases: signed jl check assumes index >= 0; growing skips initialization of skipped slots between old num and index.
 */

#include "je_common.h"

struct Vec4Array {
    Vector4 *element;
    int32_t num;
    int32_t array_size;
    void je_render_0064a2c0(int32_t n);
    void SetNum(int32_t n) {
        je_render_0064a2c0(n);
        num = n;
    }
};

struct Renderer {
    uint8_t pad00[0x38];
    Vec4Array m_arr;

    void sub_0064b4b0(int32_t index, float x, float y, float z, float w);
};

void Renderer::sub_0064b4b0(int32_t index, float x, float y, float z, float w) {
    if (index >= m_arr.num) {
        m_arr.SetNum(index + 1);
    }
    m_arr.element[index].x = x;
    m_arr.element[index].y = y;
    m_arr.element[index].z = z;
    m_arr.element[index].w = w;
}
