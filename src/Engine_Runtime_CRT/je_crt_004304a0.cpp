// Function: je_crt_004304a0
// Address:  0x004304a0 (415 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:51:01.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004304a0
/*
 * Notes:
 * Tests whether a 3D point lies on the line segment defined by endpoints `pStart` and `pEnd` within a relative epsilon tolerance (`IsPointOnSegment`, `0x004304a0`).
 * 
 * Parameters & Helper Routines:
 * - `pStart`, `pEnd`, `pPoint` (`const CGeomVec3*`, `__cdecl`): Three 12-byte 3D vectors (`float x, y, z`) representing the segment endpoints and test point.
 * - `VectorMagnitude(const CGeomVec3*)` (`0x005c09a0`, `__cdecl`): Computes Euclidean length of a 3D vector.
 * - `VectorsEqual(const CGeomVec3*, const CGeomVec3*)` (`0x005c2930`, `__cdecl`): Degenerate fallback when the segment has zero length.
 * - `DivideVector(CGeomVec3* out, const CGeomVec3* in, float fDiv)` (`0x004185c0`, `__cdecl`): Computes unit direction vector `(pEnd - pStart) / fLen`.
 * 
 * Algorithm & Edge Cases:
 * 1. Computes `fLen = VectorMagnitude(*pEnd - *pStart)`. If `fLen == 0.0f`, returns `VectorsEqual(pPoint, pStart)`.
 * 2. Normalizes `vDir = (*pEnd - *pStart) / fLen` and projects `fProj = Dot(*pPoint - *pStart, vDir) / fLen`.
 * 3. Rejects points outside the segment span (`fProj < 0.0f || fProj > 1.0f`), returning `0`.
 * 4. Reconstructs the closest point `vClosest = *pStart + (vDir * fProj) * fLen` and returns `1` if `VectorMagnitude(vClosest - *pPoint) < VectorMagnitude(pPoint) * 1.0e-6f`, else `0`.
 */

#include "je_common.h"

struct CGeomVec3 {
    float x, y, z;
    inline CGeomVec3() {}
    inline CGeomVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    inline CGeomVec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    inline CGeomVec3& operator+=(const CGeomVec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    inline CGeomVec3& operator=(const CGeomVec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

inline CGeomVec3 operator*(const CGeomVec3& a, float s) {
    return CGeomVec3(a.x * s, a.y * s, a.z * s);
}

inline CGeomVec3 operator-(const CGeomVec3& a, const CGeomVec3& b) {
    return CGeomVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline float DotVec3(const CGeomVec3& a, const CGeomVec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

extern float __cdecl VectorMagnitude(const CGeomVec3& v);
extern int __cdecl VectorsEqual(const CGeomVec3& a, const CGeomVec3& b);
extern CGeomVec3 __cdecl operator/(const CGeomVec3& v, float fDiv);

int __cdecl IsPointOnSegment(const CGeomVec3& vStart, const CGeomVec3& vEnd, const CGeomVec3& vPoint) {
    float fLen = VectorMagnitude(vEnd - vStart);
    if (fLen == 0.0f) {
        return VectorsEqual(vPoint, vStart);
    } else {
        CGeomVec3 vDir = (vEnd - vStart) / fLen;

        float fProj = DotVec3(vPoint - vStart, vDir) / fLen;
        if (fProj < 0.0f || 1.0f < fProj) {
            return 0;
        }

        vDir = vDir * fProj;
        vDir *= fLen;
        vDir += vStart;
        float fPointMag = VectorMagnitude(vPoint);
        float fDist = VectorMagnitude(vDir - vPoint);
        if (fDist < fPointMag * 1.0e-6f) {
            return 1;
        }
        return 0;
    }
}
