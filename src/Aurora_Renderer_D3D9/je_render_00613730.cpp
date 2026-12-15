// Function: je_render_00613730
// Address:  0x00613730 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:28:14.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613730
/*
 * Notes:
 * CAurMeshVertexBuffer::UpdateVertexStrideAndBuild (Aurora_Renderer_D3D9.cpp) computes the per-vertex byte stride from mesh format flags and dispatches to the vertex buffer builder when the mesh has active primitives and is not already marked built/locked.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): Pointer to a mesh vertex buffer object.
 *   - `0x00` (`uint16_t m_nVertexStride`): Vertex stride in bytes (set to 20, 24, or 28).
 *   - `0x02` (`uint8_t m_nFlags`): Bitfield controlling build state and vertex attribute presence (`0x04` = skip/locked, `0x08` = extended 28-byte layout, `0x10` = 24-byte layout).
 *   - `0x0c` (`uint32_t m_nPrimitiveCount`): Number of primitives; zero causes an early return.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns immediately if bit `0x04` is set in `m_nFlags` or `m_nPrimitiveCount == 0`.
 * 2. Evaluates two mutually exclusive boolean flags: `0x08` takes precedence over `0x10`.
 * 3. Initializes `m_nVertexStride` to `0x14` (20 bytes), overriding it to `0x1c` (28 bytes) when bit `0x08` is set, or `0x18` (24 bytes) when bit `0x10` is set.
 * 4. Tail-calls `BuildVertexBuffer()` (`0x00611660`), which allocates and populates the Direct3D 9 vertex buffer using `m_nVertexStride` and `m_nPrimitiveCount`.
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy` `__thiscall` with 0 stack args; saves `ebx` only past the early-return guards and tail-duplicates `pop ebx; jmp BuildVertexBuffer` across the `0x1c` and fallthrough paths.
 */

#include "je_common.h"

class CAurMeshVertexBuffer {
public:
    uint16_t m_nVertexStride;
    uint8_t m_nFlags;
    uint8_t m_pad03;
    uint32_t m_pad04[2];
    uint32_t m_nPrimitiveCount;

    void BuildVertexBuffer();
    void UpdateVertexStrideAndBuild();
};

void CAurMeshVertexBuffer::UpdateVertexStrideAndBuild() {
    if ((m_nFlags & 0x04) != 0 || m_nPrimitiveCount == 0) {
        return;
    }

    bool bHasSecondaryUV = false;
    bool bHasTangentSpace = false;

    if (m_nFlags & 0x08) {
        bHasTangentSpace = true;
    } else if (m_nFlags & 0x10) {
        bHasSecondaryUV = true;
    }

    m_nVertexStride = 0x14;
    if (bHasTangentSpace) {
        m_nVertexStride = 0x1c;
    } else if (bHasSecondaryUV) {
        m_nVertexStride = 0x18;
    }

    BuildVertexBuffer();
}
