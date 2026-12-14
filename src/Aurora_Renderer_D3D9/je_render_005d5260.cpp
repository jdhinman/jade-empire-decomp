// Function: je_render_005d5260
// Address:  0x005d5260 (461 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:12:33.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5260
/*
 * Notes:
 * PointToSegmentDistSq (461 bytes) computes the squared Euclidean distance from a 3D query point `vPoint` to the finite line segment `[vSegA, vSegB]`, optionally writing the closest point on the segment to `pOutClosest`.
 * 
 * Parameters:
 * - `vPoint` (`const CVector3&`, `[esp+0x4]`): 3D query point.
 * - `vSegA` (`const CVector3&`, `[esp+0x8]`): segment start endpoint.
 * - `vSegB` (`const CVector3&`, `[esp+0xc]`): segment end endpoint.
 * - `pOutClosest` (`CVector3*`, `[esp+0x10]`): optional output pointer receiving the clamped closest point on `[vSegA, vSegB]` when non-null.
 * 
 * Algorithm and side effects:
 * 1. Forms the segment vector `vSeg = vSegB - vSegA` and offset `vToPoint = vPoint - vSegA`, and projects `fDot = vToPoint.Dot(vSeg)`.
 * 2. If `fDot <= 0.0f`, the closest point is `vSegA`; optionally writes `*pOutClosest = vSegA` and returns `vToPoint.Dot(vToPoint)`.
 * 3. Computes `fSegLenSq = vSeg.Dot(vSeg)`. If `fDot >= fSegLenSq` (including degenerate zero-length segments where `fSegLenSq == 0`), the closest point is `vSegB`; optionally writes `*pOutClosest = vSegB` and returns `(vPoint - vSegB).Dot(vPoint - vSegB)`.
 * 4. Otherwise projects `fT = fDot / fSegLenSq`, computes `vClosest = vSegA + vSeg * fT`, optionally writes `*pOutClosest = vClosest`, and returns `(vPoint - vClosest).Dot(vPoint - vClosest)`.
 * 
 * Compiler codegen details:
 * - Evaluating `(vPoint - vSegB).Dot(vPoint - vSegB)` and `(vPoint - vClosest).Dot(vPoint - vClosest)` reproduces MSVC 7.1's exact 36-byte (`sub esp, 0x24`) stack frame and duplicate `fst`/`fstp` CSE spills.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    CVector3 operator*(float f) const {
        return CVector3(x * f, y * f, z * f);
    }

    float Dot(const CVector3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

float __cdecl PointToSegmentDistSq(
    const CVector3& vPoint,
    const CVector3& vSegA,
    const CVector3& vSegB,
    CVector3* pOutClosest
) {
    CVector3 vSeg = vSegB - vSegA;
    CVector3 vToPoint = vPoint - vSegA;
    float fDot = vToPoint.Dot(vSeg);
    if (fDot <= 0.0f) {
        float fDistSq = vToPoint.Dot(vToPoint);
        if (pOutClosest) {
            *pOutClosest = vSegA;
        }
        return fDistSq;
    }
    float fSegLenSq = vSeg.Dot(vSeg);
    if (fDot >= fSegLenSq) {
        float fDistSq = (vPoint - vSegB).Dot(vPoint - vSegB);
        if (pOutClosest) {
            *pOutClosest = vSegB;
        }
        return fDistSq;
    }
    float fT = fDot / fSegLenSq;
    CVector3 vClosest = vSegA + vSeg * fT;
    float fDistSq = (vPoint - vClosest).Dot(vPoint - vClosest);
    if (pOutClosest) {
        *pOutClosest = vClosest;
    }
    return fDistSq;
}
