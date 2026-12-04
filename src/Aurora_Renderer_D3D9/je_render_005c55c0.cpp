// Function: je_render_005c55c0
// Address:  0x005c55c0 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:57:17.556Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c55c0
/*
 * Notes:
 * Aurora Engine conservative AABB bounding-sphere sweep test (`TestSweepAABB`) in `Aurora_Renderer_D3D9.cpp` (168 bytes, `__cdecl`, called by `AABBMesh::TraverseAABB` at `0x005ac160`). Approximates the axis-aligned bounding box `[pBoxMin, pBoxMax]` by its circumscribed bounding sphere: computes the box diagonal vector `pBoxMax - pBoxMin`, takes half its Euclidean length via the TU-local `FastSqrt` (`0x005c0320`) as the sphere radius `fHalfDiag = 0.5f * sqrt(dz*dz + dx*dx + dy*dy)`, and computes the box midpoint `vCenter = (pBoxMin + pBoxMax) / 2.0f` via `VecScaleDiv` (`0x004185c0`).
 * 
 * Delegates the swept-sphere vs. bounding-sphere intersection test to `IntersectSweepSphere` (`0x005c2690`), passing `(pStart, pEnd, fSweepRadius, pOutHit, &vCenter, fHalfDiag)` and normalizing the return value to `0` or `1` (`!= 0`). Note for modders: this is a fast broad-phase cull before recursing into AABB child nodes; because `FastSqrt` is defined in the same TU, MSVC 7.1 preserves `pBoxMax` in `edx` across `call 0x005c0320`.
 */

struct CVector {
    float v[3];
};

extern CVector* __cdecl VecScaleDiv(CVector* pOut, const CVector* pIn, float fDiv);
extern int __cdecl IntersectSweepSphere(const CVector* pStart, const CVector* pEnd, float fSweepRadius, void* pOutHit, const CVector* pCenter, float fRadius);

double __cdecl FastSqrt(double dValue)
{
    double x = dValue;
    unsigned int* p = (unsigned int*)&x;
    double xhalf = 0.5 * dValue;
    p[1] = (0xbfcd4600u - p[1]) >> 1;
    x = x * (1.5 - xhalf * x * x);
    x = x * (1.5 - xhalf * x * x);
    x = x * (1.5 - xhalf * x * x);
    return dValue * (x * (1.5 - xhalf * x * x));
}

int __cdecl TestSweepAABB(const CVector* pStart, const CVector* pEnd, float fSweepRadius, void* pOutHit, const CVector* pBoxMin, const CVector* pBoxMax)
{
    float dx = pBoxMax->v[0] - pBoxMin->v[0];
    float dy = pBoxMax->v[1] - pBoxMin->v[1];
    float dz = pBoxMax->v[2] - pBoxMin->v[2];
    float fHalfDiag = (float)FastSqrt((double)((dz * dz + dx * dx) + dy * dy)) * 0.5f;
    CVector vSum;
    for (int i = 0; i < 3; ++i) {
        vSum.v[i] = pBoxMin->v[i] + pBoxMax->v[i];
    }
    CVector vCenter;
    VecScaleDiv(&vCenter, &vSum, 2.0f);
    return IntersectSweepSphere(pStart, pEnd, fSweepRadius, pOutHit, &vCenter, fHalfDiag) != 0;
}
