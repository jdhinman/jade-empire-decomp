// Function: je_crt_004315a0
// Address:  0x004315a0 (373 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:21:54.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004315a0
/*
 * Notes:
 * CCollisionQuery::ComputePointToTriangleDistance (0x004315a0, 373 B) computes the Euclidean distance and closest surface point from an arbitrary 3D query point to a triangle defined by three vertices and its unit face normal. It is a __thiscall member of the collision query/walkmesh helper class (invoked by the enclosing triangle-mesh distance query at 0x004318dc).
 * 
 * Parameters:
 * - this (ecx): CCollisionQuery instance forwarded directly to this->IsPointInTriangle (0x00430760).
 * - pTri (const Vector3*): pointer to an array of 3 triangle vertices (pTri[0], pTri[1], pTri[2], each 12 bytes).
 * - vNormal (const Vector3&): unit face normal of the triangle.
 * - vPoint (const Vector3&): 3D query point.
 * - vOutClosest (Vector3&): output parameter receiving the closest point on or inside the triangle.
 * 
 * Algorithm & Side Effects:
 * 1. Computes signed plane distance fPlaneDist = dot(vPoint - pTri[0], vNormal) and orthogonally projects vPoint onto the triangle's supporting plane: vProj = vPoint - vNormal * fPlaneDist.
 * 2. Tests interiority via this->IsPointInTriangle(pTri, vNormal, vProj). If inside, writes vProj to vOutClosest and returns fabs(fPlaneDist).
 * 3. Otherwise, iterates over the 3 triangle edges (pTri[i], pTri[(i + 1) % 3]) for i = 0..2, calling PointToSegmentDistSq (0x005d5260) on vProj to find the minimum in-plane squared distance fBestDistSq (sentinel -1.0f) and corresponding edge point vBest.
 * 4. Stores vBest into vOutClosest and returns sqrt(fPlaneDist * fPlaneDist + fBestDistSq) by the Pythagorean theorem.
 * 
 * Compiler Codegen Notes:
 * Keeping this (ecx) live until the this->IsPointInTriangle call prevents MSVC 7.1 from allocating ecx to vPoint, forcing edx for vPoint and edi/ebx for pTri and the edge vertex pointer. Using Vector3::operator-, operator*, and a z-y-x VectorDot inline helper reproduces the exact x87 stack layout, fabs/fsqrt inline instructions, and 0x24-byte stack frame.
 */

#include <math.h>

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    Vector3 operator-(const Vector3& rhs) const {
        return Vector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    Vector3 operator*(float fScale) const {
        return Vector3(x * fScale, y * fScale, z * fScale);
    }
};

static inline float VectorDot(const Vector3& a, const Vector3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

extern float PointToSegmentDistSq(const Vector3& vPoint, const Vector3& vSegA, const Vector3& vSegB, Vector3& vOutClosest);

struct CCollisionQuery {
    int IsPointInTriangle(const Vector3* pTri, const Vector3& vNormal, const Vector3& vPoint);
    float ComputePointToTriangleDistance(
        const Vector3* pTri,
        const Vector3& vNormal,
        const Vector3& vPoint,
        Vector3& vOutClosest);
};

float CCollisionQuery::ComputePointToTriangleDistance(
    const Vector3* pTri,
    const Vector3& vNormal,
    const Vector3& vPoint,
    Vector3& vOutClosest) {
    float fPlaneDist = VectorDot(vPoint - pTri[0], vNormal);
    Vector3 vProj = vPoint - vNormal * fPlaneDist;
    if (IsPointInTriangle(pTri, vNormal, vProj)) {
        vOutClosest = vProj;
        return (float)fabs(fPlaneDist);
    }
    Vector3 vBest;
    float fBestDistSq = -1.0f;
    Vector3 vEdgeClosest;
    for (int i = 0; i < 3; i++) {
        float fDistSq = PointToSegmentDistSq(vProj, pTri[i], pTri[(i + 1) % 3], vEdgeClosest);
        if (fBestDistSq < 0.0f || fDistSq < fBestDistSq) {
            fBestDistSq = fDistSq;
            vBest = vEdgeClosest;
        }
    }
    vOutClosest = vBest;
    return (float)sqrt(fPlaneDist * fPlaneDist + fBestDistSq);
}
