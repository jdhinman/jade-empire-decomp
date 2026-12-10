// Function: je_render_00403800
// Address:  0x00403800 (271 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:18:41.733Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403800
/*
 * Notes:
 * CWalkMesh::ComputeFacePlanes (VA 0x00403800, 271 bytes) iterates over all triangular faces of a walkmesh (__thiscall, 0 stack arguments), computes each triangle's unit normal vector, and stores the plane normal and signed plane distance constant `D = -dot(N, v0)`.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CWalkMesh*`:
 *   - `+0x68`: `int32_t m_bSkipPlanes` (if non-zero, returns immediately without modifying face planes)
 *   - `+0xa4`: `Vector3* m_pVertices` (array of 12-byte vertex positions)
 *   - `+0xa8`: `int32_t m_nFaceCount` (number of triangle faces)
 *   - `+0xac`: `STriangleFace* m_pFaces` (array of 12-byte vertex-index triples `{m_nVert0, m_nVert1, m_nVert2}`)
 *   - `+0xb0`: `Vector3* m_pFaceNormals` (output array of 12-byte face normals)
 *   - `+0xb4`: `float* m_pFacePlaneD` (output array of plane equation constants `-dot(vNormal, v0)`)
 * - Callee: `ComputeTriangleNormal(Vector3* pOutNormal, const Vector3& v0, const Vector3& v1, const Vector3& v2)` (VA 0x005c41e0, `__cdecl`, `add esp, 0x10`).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if `m_bSkipPlanes != 0` or `m_nFaceCount <= 0`.
 * 2. For each face `i` in `0 .. m_nFaceCount - 1`, copies the three indexed vertices `v0`, `v1`, `v2` from `m_pVertices`, computes `vNormal` via `ComputeTriangleNormal(&vNormal, v0, v1, v2)`, writes `m_pFaceNormals[i] = vNormal`, and computes `m_pFacePlaneD[i] = -(vNormal.x * v0.x + vNormal.y * v0.y + vNormal.z * v0.z)`.
 * 
 * Compiler Codegen Notes:
 * - Passing `Vector3* pOutNormal` as an explicit output parameter (rather than by-value return) keeps the frame at 0x30 bytes (four 12-byte `Vector3` locals: `v0`, `vNormal`, `v2`, `v1`).
 * - Writing `-(vNormal.x * v0.x + vNormal.y * v0.y + vNormal.z * v0.z)` aligns both stack-slot allocation (`v0` at `[esp+0x10]`, `vNormal` at `[esp+0x1c]`) and x87 evaluation order (`z`, `y`, `x`, `fchs`), matching all 84 instructions.
 */

#include "je_common.h"

extern void ComputeTriangleNormal(Vector3* pOutNormal, const Vector3& v0, const Vector3& v1, const Vector3& v2);

struct STriangleFace {
    int32_t m_nVert0;
    int32_t m_nVert1;
    int32_t m_nVert2;
};

struct CWalkMesh {
    uint8_t m_pad00[0x68];
    int32_t m_bSkipPlanes;
    uint8_t m_pad6C[0x38];
    Vector3* m_pVertices;
    int32_t m_nFaceCount;
    STriangleFace* m_pFaces;
    Vector3* m_pFaceNormals;
    float* m_pFacePlaneD;

    void ComputeFacePlanes();
};

void CWalkMesh::ComputeFacePlanes() {
    if (m_bSkipPlanes) {
        return;
    }

    for (int32_t i = 0; i < m_nFaceCount; ++i) {
        Vector3 v0 = m_pVertices[m_pFaces[i].m_nVert0];
        Vector3 v1 = m_pVertices[m_pFaces[i].m_nVert1];
        Vector3 v2 = m_pVertices[m_pFaces[i].m_nVert2];
        Vector3 vNormal;
        ComputeTriangleNormal(&vNormal, v0, v1, v2);
        m_pFaceNormals[i] = vNormal;
        m_pFacePlaneD[i] = -(vNormal.x * v0.x + vNormal.y * v0.y + vNormal.z * v0.z);
    }
}
