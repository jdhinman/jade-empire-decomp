// Function: je_render_0061dd70
// Address:  0x0061dd70 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:48:17.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061dd70
/*
 * Notes:
 * CCollisionMesh::RecomputeFacePlanes recalculates the surface normal and plane distance coefficient (`d = -dot(normal, v0)`) for every triangle face in a collision mesh from its vertex source's world-space vertex pointer table.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CCollisionMesh`, containing `SCollisionFace* m_pFaces` at `+0x3c`, `int m_nNumFaces` at `+0x40`, and `CMeshVertexSource* m_pVertexSource` at `+0xa8` (`Vector3** m_ppVertices` at `+0x90`).
 * - Each `0x1c`-byte `SCollisionFace` stores `Vector3 m_vNormal` (`+0x0..+0x8`), `float m_fPlaneD` (`+0xc`), `int m_nFlags` (`+0x10`), and three signed 16-bit vertex indices `m_nVertIdx0/1/2` at `+0x14`, `+0x16`, `+0x18`.
 * 
 * Algorithm & Side Effects:
 * - Loops `i = 0 .. m_nNumFaces - 1`: loads the three `short` vertex indices into `int`, resolves vertex pointers via `m_pVertexSource->m_ppVertices`, calls `ComputeTriangleNormal(v0, v1, v2)` (`0x5c41e0`, returning `Vector3` by hidden sret pointer), stores the resulting normal into `m_pFaces[i].m_vNormal`, and writes `m_pFaces[i].m_fPlaneD = -(n.z * v0.z + n.y * v0.y + n.x * v0.x)`.
 * 
 * Compiler Codegen:
 * - Keeping `nV0` live across `ComputeTriangleNormal` in `ebp` and `&m_pFaces[i].m_vNormal` in `esi` occupies all four callee-saved registers (`ebx/edi/ebp/esi`), spilling `i` to `[esp+0x8]` alongside the 12-byte sret temporary (`sub esp, 0x10`, `62/62`).
 */

#include "je_common.h"

struct SCollisionFace {
    Vector3 m_vNormal;
    float m_fPlaneD;
    int m_nFlags;
    short m_nVertIdx0;
    short m_nVertIdx1;
    short m_nVertIdx2;
    short m_nPad;
};

class CMeshVertexSource {
public:
    unsigned char m_pad[0x90];
    Vector3** m_ppVertices;
};

extern "C" Vector3 ComputeTriangleNormal(const Vector3* pV0, const Vector3* pV1, const Vector3* pV2);

class CCollisionMesh {
public:
    void RecomputeFacePlanes();

    unsigned char m_padA[0x3c];
    SCollisionFace* m_pFaces;
    int m_nNumFaces;
    unsigned char m_padB[0x64];
    CMeshVertexSource* m_pVertexSource;
};

void CCollisionMesh::RecomputeFacePlanes() {
    for (int i = 0; i < m_nNumFaces; ++i) {
        int nV0 = m_pFaces[i].m_nVertIdx0;
        int nV1 = m_pFaces[i].m_nVertIdx1;
        int nV2 = m_pFaces[i].m_nVertIdx2;
        Vector3* pNorm = &m_pFaces[i].m_vNormal;
        *pNorm = ComputeTriangleNormal(
            m_pVertexSource->m_ppVertices[nV0],
            m_pVertexSource->m_ppVertices[nV1],
            m_pVertexSource->m_ppVertices[nV2]);
        const Vector3* pV0 = m_pVertexSource->m_ppVertices[nV0];
        m_pFaces[i].m_fPlaneD = -(m_pFaces[i].m_vNormal.z * pV0->z
                                + m_pFaces[i].m_vNormal.y * pV0->y
                                + m_pFaces[i].m_vNormal.x * pV0->x);
    }
}
