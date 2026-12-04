// Function: je_render_005c1610
// Address:  0x005c1610 (811 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:20:23.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1610
/*
 * Notes:
 * Aurora Engine back-face-culled 3D line-segment vs. convex polygon intersection test (`IntersectSegmentPoly`) in `Aurora_Renderer_D3D9.cpp` (811 bytes, `__cdecl`, taking `pVerts`, `nNumVerts`, `pNormal`, `pfPlaneD`, `pStart`, `pEnd`, and optional `pOutHit`). Evaluates signed plane distances `d0 = dot(*pNormal, *pStart) + *pfPlaneD` and `d1 = dot(*pNormal, *pEnd) + *pfPlaneD`. Rejects immediately unless the segment travels from the front half-space to the back half-space (`d0 >= 0.0f && d1 <= 0.0f && d0 != d1`).
 * 
 * Computes the plane intersection point `vHit = (1 - t) * pStart + t * pEnd` where `t = d0 / (d0 - d1)`, then iterates over polygon edges `(pVerts[(i+1)%nNumVerts] - pVerts[i])`. Counts degenerate edges whose squared length is `< 1e-6f` and tests edge-halfspace containment via `dot(cross(vEdge, vHit - pVerts[i]), *pNormal) >= -1e-5f`, terminating early if outside. Rejects the polygon if `nDegenerate >= nNumVerts - 2` (fewer than 3 non-degenerate edges), otherwise writes `vHit` to `*pOutHit` if non-null and returns `1`. Called by AABB mesh traversers (`0x005a4040`, `0x005a4670`). Note: uses three function-local static vectors (`vHit`, `vEdge`, `vCross`), making it non-reentrant.
 */

namespace {
struct CVector {
    float x, y, z;
    CVector() { x = 0.0f; y = 0.0f; z = 0.0f; }
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};
inline CVector operator+(const CVector& a, const CVector& b) { return CVector(a.x + b.x, a.y + b.y, a.z + b.z); }
inline CVector operator-(const CVector& a, const CVector& b) { return CVector(a.x - b.x, a.y - b.y, a.z - b.z); }
inline CVector operator*(const CVector& a, float s) { return CVector(a.x * s, a.y * s, a.z * s); }
inline CVector Cross(const CVector& a, const CVector& b) { return CVector(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
inline float Dot(const CVector& a, const CVector& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
}

int __cdecl IntersectSegmentPoly(const float* pVertsRaw, int nNumVerts, const float* pNormalRaw, const float* pfPlaneD, const float* pStartRaw, const float* pEndRaw, float* pOutHitRaw)
{
    float d0 = Dot(*((const CVector*)pNormalRaw), *((const CVector*)pStartRaw)) + *pfPlaneD;
    float d1 = Dot(*((const CVector*)pNormalRaw), *((const CVector*)pEndRaw)) + *pfPlaneD;
    if (d0 < 0.0f) return 0;
    if (d1 > 0.0f) return 0;
    if (d0 == d1) return 0;

    static CVector vHit;
    static CVector vEdge;
    static CVector vCross;

    float t = d0 / (d0 - d1);
    vHit = (*(const CVector*)pStartRaw) * (1.0f - t) + (*(const CVector*)pEndRaw) * t;

    int bInside = 1;
    int nDegenerate = 0;
    int i = 0;
    while (bInside && i < nNumVerts) {
        int j = (i + 1) % nNumVerts;
        vEdge = ((const CVector*)pVertsRaw)[j] - ((const CVector*)pVertsRaw)[i];
        if (vEdge.x * vEdge.x + vEdge.y * vEdge.y + vEdge.z * vEdge.z < 1e-6f) {
            ++nDegenerate;
        }
        vCross = Cross(vEdge, vHit - ((const CVector*)pVertsRaw)[i]);
        float fDot = Dot(vCross, *((const CVector*)pNormalRaw));
        if (fDot >= -1e-5f) {
            bInside = 1;
        } else {
            bInside = 0;
        }
        ++i;
    }
    if (nDegenerate < nNumVerts - 2) {
        if (bInside && pOutHitRaw) {
            *(CVector*)pOutHitRaw = vHit;
        }
        return bInside;
    }
    return 0;
}
