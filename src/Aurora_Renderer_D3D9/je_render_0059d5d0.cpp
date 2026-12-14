// Function: je_render_0059d5d0
// Address:  0x0059d5d0 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:58:53.800Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d5d0
/*
 * Notes:
 * CMeshInstance::TranslateVertices (VA 0x0059d5d0, Aurora_Renderer_D3D9.cpp) is a __thiscall (1 stack arg, ret 0x4) vertex buffer translation helper that shifts every vertex in both per-instance position buffers (e.g., current and previous/cloth simulation positions) by a constant 3D offset vector.
 * 
 * Struct Layout:
 * - this+0x04: CMeshGeometry* m_pMesh (contains short m_nNumVertices at +0xec).
 * - this+0x80: CVector* m_pVertexBufferA (primary vertex position array, 12-byte stride).
 * - this+0x88: CVector* m_pVertexBufferB (secondary/previous vertex position array, 12-byte stride).
 * 
 * Parameters:
 * - vOffset (esp+0x4): const CVector& translation delta added component-wise to every vertex.
 * 
 * Algorithm & Side Effects:
 * Caches m_pMesh into a local pointer and loops i from 0 to pMesh->m_nNumVertices - 1, performing m_pVertexBufferA[i] += vOffset and m_pVertexBufferB[i] += vOffset in place. If m_nNumVertices <= 0, exits immediately without touching either buffer.
 * 
 * Codegen Notes:
 * Caching CMeshGeometry* pMesh = m_pMesh in a local causes MSVC 7.1 (/O2 /G7) to keep pMesh in ebx across the loop rather than reloading [ecx+0x4], matching all 42 instructions with stack_delta=0, including shrink-wrapped push esi and 12-byte induction stride (add esi, 0xc).
 */

struct CVector {
    float x;
    float y;
    float z;

    inline CVector& operator+=(const CVector& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

struct CMeshGeometry {
    unsigned char m_pad00[0xec];
    short m_nNumVertices;
};

class CMeshInstance {
public:
    unsigned char m_pad00[0x04];
    CMeshGeometry* m_pMesh;
    unsigned char m_pad08[0x78];
    CVector* m_pVertexBufferA;
    unsigned char m_pad84[0x04];
    CVector* m_pVertexBufferB;

    void TranslateVertices(const CVector& vOffset);
};

void CMeshInstance::TranslateVertices(const CVector& vOffset) {
    CMeshGeometry* pMesh = m_pMesh;
    for (int i = 0; i < pMesh->m_nNumVertices; ++i) {
        m_pVertexBufferA[i] += vOffset;
        m_pVertexBufferB[i] += vOffset;
    }
}
