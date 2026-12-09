// Function: je_render_0059da60
// Address:  0x0059da60 (949 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:31:21.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059da60
/*
 * Notes:
 * CMeshInstance::TransformVertices applies a rigid-body transform (rotation qRot followed by translation vOffset) in-place to all vertex positions, vertex normals, and previous-frame vertex positions of an Aurora Engine mesh instance.
 * 
 * Classes & Parameters (__thiscall):
 * - CMeshInstance: CMeshGeometryData* m_pMeshData at +0x04; GameVec3* m_pPositions at +0x80; GameVec3* m_pNormals at +0x84; GameVec3* m_pPrevPositions at +0x88.
 * - CMeshGeometryData: signed 16-bit vertex count short m_nVertCount at +0xEC.
 * - vOffset (const GameVec3&): translation offset added to current and previous vertex positions.
 * - qRot (const GameQuat&): unit rotation quaternion (float w, x, y, z) applied to positions, normals, and previous positions.
 * 
 * Algorithm & Side Effects:
 * - Caches pMeshData = m_pMeshData and iterates i = 0 .. pMeshData->m_nVertCount - 1 (early-exiting immediately when m_nVertCount <= 0).
 * - For each vertex i:
 *   1. m_pPositions[i] = RotateByQuat(qRot, m_pPositions[i]) + vOffset
 *   2. m_pNormals[i] = RotateByQuat(qRot, m_pNormals[i]) (rotation only, no translation)
 *   3. m_pPrevPositions[i] = RotateByQuat(qRot, m_pPrevPositions[i]) + vOffset
 * - Each inline RotateByQuat fast-paths identity rotations (q.w == 1.0f or -1.0f) via integer dword comparisons against 0x3f800000 and 0xbf800000, avoiding all x87 arithmetic when unrotated.
 * - Zero external function calls; modifies the three vertex arrays in-place.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x50-byte stack frame with lazy pushes of ebx/ebp/esi inside the non-empty loop guard and ret 0x8.
 * - Caching CMeshGeometryData* pMeshData = m_pMeshData forces MSVC to spill both this and pMeshData alongside the loop counter, matching the exact 0x50 frame, byte-offset induction variable (edi += 0xC), and all 314 instructions (949 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline GameVec3 operator+(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct GameQuat {
    float w;
    float x;
    float y;
    float z;
};

__forceinline GameVec3 RotateByQuat(const GameQuat& q, const GameVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float fXX = q.x * q.x;
    float fYY = q.y * q.y;
    float fZZ = q.z * q.z;
    float fXY = q.y * q.x;
    float fXZ = q.z * q.x;
    float fWX = q.x * q.w;
    float fYZ = q.z * q.y;
    float fWY = q.y * q.w;
    float fWZ = q.z * q.w;

    return GameVec3(
        v.x + 2.0f * ((fXY - fWZ) * v.y + (fWY + fXZ) * v.z - (fYY + fZZ) * v.x),
        v.y + 2.0f * ((fYZ - fWX) * v.z - (fXX + fZZ) * v.y + (fXY + fWZ) * v.x),
        v.z + 2.0f * ((fYZ + fWX) * v.y - (fXX + fYY) * v.z + (fXZ - fWY) * v.x)
    );
}

struct CMeshGeometryData {
    unsigned int m_pad00[59];
    short m_nVertCount;
};

class CMeshInstance {
public:
    unsigned int m_pad00;
    CMeshGeometryData* m_pMeshData;
    unsigned int m_pad08[30];
    GameVec3* m_pPositions;
    GameVec3* m_pNormals;
    GameVec3* m_pPrevPositions;

    void TransformVertices(const GameVec3& vOffset, const GameQuat& qRot);
};

void CMeshInstance::TransformVertices(const GameVec3& vOffset, const GameQuat& qRot) {
    CMeshGeometryData* pMeshData = m_pMeshData;
    for (int i = 0; i < pMeshData->m_nVertCount; ++i) {
        m_pPositions[i] = RotateByQuat(qRot, m_pPositions[i]) + vOffset;
        m_pNormals[i] = RotateByQuat(qRot, m_pNormals[i]);
        m_pPrevPositions[i] = RotateByQuat(qRot, m_pPrevPositions[i]) + vOffset;
    }
}
