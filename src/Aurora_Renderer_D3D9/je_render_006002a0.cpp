// Function: je_render_006002a0
// Address:  0x006002a0 (1233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:04.665Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006002a0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall vertex-buffer interpolation/blend step (VA 0x006002A0, 1233 bytes, ret 0x8, local frame 0x38). Operates on an Aurora renderer mesh/cloth instance (this in ECX) with geometry metadata pointer m_pGeom at +0x04 (holding a signed 16-bit vertex count m_nVertexCount at m_pGeom+0xEC), source/target vertex position array m_pSrcVerts (Vector3*) at +0x80, and destination/current vertex position array m_pDstVerts (Vector3*) at +0x88. Takes two float stack arguments: fScale ([esp+0x4]) and fDivisor ([esp+0x8]). After caching nCount = m_pGeom->m_nVertexCount into a local int, it checks if (fDivisor > 0.0f). When positive, it iterates i = 0..nCount-1 and updates each vertex via dst = src - ((src - dst) * fScale / fDivisor), which linearly interpolates m_pDstVerts toward m_pSrcVerts (e.g., remaining-time damping/morph blending where fScale = 0 snaps to src and fScale == fDivisor leaves dst unchanged). When fDivisor <= 0.0f (or NaN), it falls through to a simple copy loop assigning m_pDstVerts[i] = m_pSrcVerts[i] for all vertices (a no-op if nCount <= 0). Codegen notes: MSVC .NET 2003 (/O2) automatically 4x-unrolls the floating-point loop with a scalar remainder loop, shrink-wrapping push/pop ebx around the unrolled path and spilling nCount to [esp+0xC]. The inlined 3D vector operator/(float s) guards if (s != 1.0f) before multiplying by 1.0f / s; because fDivisor > 0.0f does not rule out s == 1.0f, the compiler preserves the fucompp/jnp fast-path inside each unrolled iteration instead of hoisting the reciprocal division, and binding dst then src references reproduces the exact esi/edx register assignment and 0x38 stack frame.
 */

#include "je_common.h"

struct MeshVec3 {
    float x, y, z;
    MeshVec3() {}
    MeshVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    MeshVec3 operator-(const MeshVec3 &o) const {
        return MeshVec3(x - o.x, y - o.y, z - o.z);
    }
    MeshVec3 operator*(float s) const {
        return MeshVec3(x * s, y * s, z * s);
    }
    MeshVec3 operator/(float s) const {
        if (s != 1.0f) {
            float inv = 1.0f / s;
            return MeshVec3(x * inv, y * inv, z * inv);
        }
        return *this;
    }
};

struct MeshGeometryInfo {
    uint8_t pad00[0xec];
    int16_t m_nVertexCount;
};

struct AuroraClothMesh {
    uint32_t pad00;
    MeshGeometryInfo *m_pGeom;
    uint8_t pad08[0x78];
    MeshVec3 *m_pSrcVerts;
    uint32_t pad84;
    MeshVec3 *m_pDstVerts;

    void sub_006002a0(float fScale, float fDivisor);
};

void AuroraClothMesh::sub_006002a0(float fScale, float fDivisor) {
    int nCount = m_pGeom->m_nVertexCount;
    if (fDivisor > 0.0f) {
        for (int i = 0; i < nCount; ++i) {
            MeshVec3 &dst = m_pDstVerts[i];
            MeshVec3 &src = m_pSrcVerts[i];
            dst = src - ((src - dst) * fScale / fDivisor);
        }
    } else {
        for (int i = 0; i < nCount; ++i) {
            m_pDstVerts[i] = m_pSrcVerts[i];
        }
    }
}
