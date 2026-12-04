// Function: je_render_005c2690
// Address:  0x005c2690 (365 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:02:15.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2690
/*
 * Notes:
 * Aurora Engine swept-sphere (capsule) vs. bounding-sphere intersection test (`IntersectSweepSphere`) in `Aurora_Renderer_D3D9.cpp` (365 bytes, `__cdecl`, called by `TestSweepAABB` at `0x005c55c0`). Takes a line segment `[pStart, pEnd]`, its pre-normalized unit direction vector `pDir`, the sweep radius `fSweepRadius`, and a target sphere `(pCenter, fRadius)`. Computes the scalar projection `fProj = dot(pCenter - pStart, pDir)` and clamps the closest point on the segment to `pStart` if `fProj < 0.0f`, to `pEnd` if `|pDir * fProj|^2 > |pEnd - pStart|^2`, or otherwise to `pStart + pDir * fProj`.
 * 
 * Finally compares the squared distance `|vClosest - pCenter|^2` against `(fSweepRadius + fRadius)^2`, returning `0` if strictly greater (no overlap) and `1` if touching or overlapping (inclusive `<=` test). Precondition: `pDir` must be a unit vector aligned with `pEnd - pStart` so `|pDir * fProj|^2` accurately measures distance along the segment; non-unit `pDir` will skew the closest-point clamp. Compiler quirk: declaring `CVector vClosest;` before assigning `vClosest = (*pDir) * fProj;` disables RVO and matches MSVC 7.1's exact temporary-copy stack layout.
 */

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

static inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
static inline CVector operator*(const CVector& a, float s) {
    return CVector(a.x * s, a.y * s, a.z * s);
}

int __cdecl IntersectSweepSphere(const CVector* pStart, const CVector* pEnd, const CVector* pDir, float fSweepRadius, const CVector* pCenter, float fRadius)
{
    CVector vSeg = *pEnd - *pStart;
    CVector vToCenter = *pCenter - *pStart;
    float fProj = vToCenter.x * pDir->x + vToCenter.y * pDir->y + vToCenter.z * pDir->z;
    CVector vClosest;
    vClosest = (*pDir) * fProj;
    if (fProj < 0.0f) {
        vClosest = *pStart;
    } else if (vClosest.x * vClosest.x + vClosest.y * vClosest.y + vClosest.z * vClosest.z > vSeg.x * vSeg.x + vSeg.y * vSeg.y + vSeg.z * vSeg.z) {
        vClosest = *pEnd;
    } else {
        vClosest = vClosest + *pStart;
    }
    CVector vDiff = vClosest - *pCenter;
    float fSumR = fSweepRadius + fRadius;
    if (vDiff.x * vDiff.x + vDiff.y * vDiff.y + vDiff.z * vDiff.z > fSumR * fSumR) {
        return 0;
    }
    return 1;
}
