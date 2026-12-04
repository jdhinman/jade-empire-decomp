// Function: je_render_005a0640
// Address:  0x005a0640 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T20:12:35.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0640
/*
 * Notes:
 * Computes an axis-aligned bounding sphere for an Aurora D3D9 render node (RenderNode::GetBoundingSphere, __thiscall, 4 stack parameters, ret 0x10). Reads the node's mesh geometry descriptor pointer at +0x04, which stores the local-space AABB extents vMin (+0x48) and vMax (+0x54). Rejects degenerate meshes when VectorsEqual(vMin, vMax) (0x005c2930) returns non-zero or when the node visibility/alpha scalar at +0x6c falls below the double-precision threshold, returning 0 to skip rendering/culling contribution. Otherwise measures the AABB diagonal length via VectorMagnitude(vMax - vMin) (0x005c09a0), computes the sphere center via (vMin + vMax) / 2.0f (0x004185c0) into *pCenter, and writes the scaled half-diagonal radius (fLen * 0.5f) * g_fRadiusScale into *pRadius before returning 3 (bounding sphere primitive type). Modders adjusting mesh bounding boxes or visibility fade cutoffs can hook or inspect +0x48/+0x54 on the mesh data object or +0x6c on the render node to tune frustum culling pop-in and sphere-test tolerances.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
CVector __cdecl operator/(const CVector& v, float s);
int __cdecl VectorsEqual(const CVector& a, const CVector& b);
float __cdecl VectorMagnitude(const CVector& v);

struct AABBData {
    uint8_t pad0[0x48];
    CVector vMin;
    CVector vMax;
};

struct RenderNode {
    uint8_t pad0[0x04];
    AABBData* m_pData;
    uint8_t pad1[0x6c - 0x08];
    float m_fAlpha;
    int GetBoundingSphere(CVector* pCenter, int nUnused1, float* pRadius, int nUnused2);
};

extern float g_fRadiusScale;

int RenderNode::GetBoundingSphere(CVector* pCenter, int nUnused1, float* pRadius, int nUnused2) {
    AABBData* pData = m_pData;
    if (VectorsEqual(pData->vMin, pData->vMax) || m_fAlpha < 0.0001) {
        return 0;
    }
    float fLen = VectorMagnitude(pData->vMax - pData->vMin);
    *pCenter = (pData->vMin + pData->vMax) / 2.0f;
    *pRadius = (fLen * 0.5f) * g_fRadiusScale;
    return 3;
}
