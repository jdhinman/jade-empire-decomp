// Function: je_render_004036f0
// Address:  0x004036f0 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:34.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004036f0
/*
 * Notes:
 * Purpose: Allocates per-vertex working arrays for a D3D9 renderer mesh/buffer object in Aurora_Renderer_D3D9.cpp. The method always stores the requested element count at offset +0xa8, and when the guard field at +0x68 is zero (e.g., buffer not yet hardware-backed or initialized), allocates four parallel heap arrays sized to count.
 * 
 * Struct offsets:
 * - +0x68 (int32_t / pointer): Guard/state field; allocations are skipped if non-zero.
 * - +0x70 (uint32_t*): 4-byte-per-element array (count * 4 bytes, allocated fourth).
 * - +0xa8 (int32_t): Element count, written unconditionally from the stack parameter.
 * - +0xac (VertexVec3*): 12-byte-per-element POD array (count * 12 bytes, allocated first; no constructor loop).
 * - +0xb0 (VertexVec3Init*): 12-byte-per-element array (count * 12 bytes, allocated third) whose element type has a non-trivial default constructor and trivial destructor.
 * - +0xb4 (uint32_t*): 4-byte-per-element array (count * 4 bytes, allocated second).
 * 
 * ABI and codegen rationale: This is a __thiscall member function taking one 32-bit stack argument (ret 0x4, this in ecx). Under MSVC .NET 2003 (/O2 /EHsc), new VertexVec3Init[count] allocates exact count * 12 bytes with no 4-byte array-count cookie (because the destructor is trivial), sets up a standard fs:0 SEH unwind frame (state 0 around the constructor call, resetting to -1 afterward) to free the allocation if construction throws, and invokes the 4-argument vector constructor iterator (je_ai_004010d0) when operator new returns non-null. MSVC also reuses count*12 (esi) and count*4 (ebp) across allocations and batches stack cleanup (add esp, 0xc) across the first three operator new calls.
 * 
 * Edge cases and modding notes: Offset +0xa8 is overwritten even if +0x68 is non-zero, so callers must not assume +0xa8 matches the previously allocated capacity when the guard is set. Existing pointers at +0xac, +0xb4, +0xb0, and +0x70 are overwritten without freeing prior buffers, so calling this repeatedly while +0x68 is zero leaks memory. Because MSVC 2003 does not emit multiplication overflow checks in operator new[], very large counts can wrap count * 12 or count * 4.
 */

#include "je_common.h"

struct VertexVec3 {
    float x;
    float y;
    float z;
};

struct VertexVec3Init {
    float x;
    float y;
    float z;
    VertexVec3Init();
};

class RenderMeshBuffer {
public:
    uint8_t pad00[0x68];
    int32_t m_locked;
    uint8_t pad6C[0x04];
    uint32_t* m_indices;
    uint8_t pad74[0x34];
    int32_t m_vertexCount;
    VertexVec3* m_positions;
    VertexVec3Init* m_normals;
    uint32_t* m_colors;

    void sub_004036f0(int32_t count);
};

void RenderMeshBuffer::sub_004036f0(int32_t count) {
    m_vertexCount = count;
    if (m_locked == 0) {
        m_positions = new VertexVec3[count];
        m_colors = new uint32_t[count];
        m_normals = new VertexVec3Init[count];
        m_indices = new uint32_t[count];
    }
}
