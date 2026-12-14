// Function: je_render_00403910
// Address:  0x00403910 (490 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:48:35.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403910
/*
 * Notes:
 * Computes or retrieves the cached axis-aligned bounding box (AABB) of a geometry mesh from its vertex array (CAuroraGeometryMesh::GetBoundingBox, Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX, `Vec3* pMin` at [esp+0x4], and `Vec3* pMax` at [esp+0x8] (`ret 0x8`), returning 1 if valid bounds were produced or 0 if no vertices exist.
 * 
 * Key Struct Offsets:
 * - +0x50: Vec3 m_vBoundsMin (cached AABB minimum corner, 12 bytes)
 * - +0x5c: Vec3 m_vBoundsMax (cached AABB maximum corner, 12 bytes)
 * - +0xa0: int m_nVertexCount (number of 3D vertices in m_pVertices)
 * - +0xa4: Vec3* m_pVertices (contiguous array of 12-byte vertex positions)
 * 
 * Algorithm & Edge Cases:
 * 1. Fast-path cache check: tests whether both m_vBoundsMin and m_vBoundsMax are non-zero via inline Vec3::IsNonZero() (x != 0 || y != 0 || z != 0). If both are non-zero, copies them to *pMin and *pMax and returns 1 immediately.
 * 2. If m_pVertices is NULL, returns 0 without modifying *pMin or *pMax.
 * 3. Iterates over all m_nVertexCount vertices, initializing both *pMax and *pMin from the first vertex and expanding per-axis extrema via x87 fcomp comparisons on subsequent vertices.
 * 4. Stores the computed *pMax and *pMin back into m_vBoundsMax and m_vBoundsMin and returns bFound (1 if m_nVertexCount > 0, else 0).
 * 
 * Codegen Notes:
 * - Inlining Vec3::IsNonZero() preserves the `lea edx, [ecx+0x50]` / `lea esi, [ecx+0x5c]` base-pointer addressing and keeps the fast-path return inline before the vertex loop, matching all 166/166 instructions.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    int IsNonZero() const {
        return x != 0.0f || y != 0.0f || z != 0.0f;
    }
};

class CAuroraGeometryMesh {
public:
    unsigned char m_pad00[0x50];
    Vec3 m_vBoundsMin;
    Vec3 m_vBoundsMax;
    unsigned char m_pad68[0x38];
    int m_nVertexCount;
    Vec3* m_pVertices;

    int GetBoundingBox(Vec3* pMin, Vec3* pMax);
};

int CAuroraGeometryMesh::GetBoundingBox(Vec3* pMin, Vec3* pMax) {
    if (m_vBoundsMin.IsNonZero() && m_vBoundsMax.IsNonZero()) {
        *pMin = m_vBoundsMin;
        *pMax = m_vBoundsMax;
        return 1;
    }
    int bFound = 0;
    if (m_pVertices == 0) {
        return 0;
    }
    for (int i = 0; i < m_nVertexCount; i++) {
        Vec3 v = m_pVertices[i];
        if (!bFound) {
            *pMax = v;
            *pMin = v;
            bFound = 1;
        } else {
            if (v.x > pMax->x) {
                pMax->x = v.x;
            }
            if (v.x < pMin->x) {
                pMin->x = v.x;
            }
            if (v.y > pMax->y) {
                pMax->y = v.y;
            }
            if (v.y < pMin->y) {
                pMin->y = v.y;
            }
            if (v.z > pMax->z) {
                pMax->z = v.z;
            }
            if (v.z < pMin->z) {
                pMin->z = v.z;
            }
        }
    }
    m_vBoundsMax = *pMax;
    m_vBoundsMin = *pMin;
    return bFound;
}
