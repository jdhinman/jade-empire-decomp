// Function: je_render_004035d0
// Address:  0x004035d0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:12:28.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004035d0
/*
 * Notes:
 * Bounds-checked 3D vector element accessor `CAuroraMeshGeometry::GetVertexPosition(int nIndex, Vector3* pOutVertex) const` in the Aurora D3D9 renderer subsystem (`Aurora_Renderer_D3D9.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to the renderer mesh/geometry object.
 *   - Offset `+0xA0`: `int m_nVertexCount` — signed upper bound on the number of valid `Vector3` entries stored in the array.
 *   - Offset `+0xA4`: `Vector3* m_pVertices` — pointer to a contiguous array of 12-byte (`3 x float`) `Vector3` elements, or `NULL` if unallocated.
 * - `nIndex` (`[esp+0x4]`): zero-based signed element index into `m_pVertices`.
 * - `pOutVertex` (`[esp+0x8]`): caller-provided destination pointer receiving the copied `Vector3` (left untouched if the bounds or null check fails). Both stack arguments are callee-cleaned via `ret 0x8`.
 * 
 * Algorithm and edge cases:
 * 1. Checks that `m_pVertices != NULL` (`mov edx, [ecx+0xa4]; test edx, edx; je`).
 * 2. Checks that `nIndex < m_nVertexCount` using a signed comparison (`cmp eax, [ecx+0xa0]; jge`). Note that negative indices are not separately guarded; callers are expected to pass non-negative indices.
 * 3. Computes the 12-byte scaled element address `&m_pVertices[nIndex]` via `lea eax, [eax+eax*2]` followed by `lea ecx, [edx+eax*4]`.
 * 4. Performs an unrolled 3-DWORD struct copy of `x`, `y`, and `z` into `*pOutVertex`.
 * 
 * Compiler codegen notes:
 * Compiled with MSVC .NET 2003 (`/O2 /Oy`), the function is a leaf routine with no stack frame or callee-saved register spills, using only volatile registers (`eax`, `ecx`, `edx`) to perform the guard checks, address calculation, and 12-byte `Vector3` copy.
 */

#include "je_common.h"

class CAuroraMeshGeometry {
public:
    unsigned char m_pad00[0xA0];
    int m_nVertexCount;
    Vector3* m_pVertices;

    void GetVertexPosition(int nIndex, Vector3* pOutVertex) const;
};

void CAuroraMeshGeometry::GetVertexPosition(int nIndex, Vector3* pOutVertex) const {
    if (m_pVertices != 0 && nIndex < m_nVertexCount) {
        *pOutVertex = m_pVertices[nIndex];
    }
}
