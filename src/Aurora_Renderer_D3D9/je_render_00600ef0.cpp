// Function: je_render_00600ef0
// Address:  0x00600ef0 (405 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:14:16.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00600ef0
/*
 * Notes:
 * TestOrbitSphereQuadCollision (405 bytes) tests whether a sphere positioned along a circular orbit at angle `fAngle` (radius `fOrbitRadius` in the basis `(pAxisU, pAxisV)` around `pCenter`) intersects a 4-sided convex quad using precomputed plane and edge projection coefficients.
 * 
 * Parameters (`__cdecl`, 14 arguments):
 * - `fAngle` (`float`): angular parameter along the orbit.
 * - `pEdgeBaseDists` (`const float[4]`), `pEdgeCosCoeffs` (`const float[4]`), `pEdgeSinCoeffs` (`const float[4]`): precomputed per-edge signed-distance constant, cos, and sin coefficients.
 * - `fPlaneBaseDist`, `fPlaneCosCoeff`, `fPlaneSinCoeff` (`float`): precomputed quad plane distance coefficients.
 * - `fOrbitRadius`, `fSphereRadius`, `fSphereRadiusSq` (`float`): orbit radius, sphere radius, and squared sphere radius.
 * - `pCenter`, `pVertices` (`const CVector3[4]`), `pAxisU`, `pAxisV`: orbit center, four quad corner vertices, and orthonormal orbit axes.
 * 
 * Algorithm and side effects:
 * 1. Evaluates `fCos = cos(fAngle)` and `fSin = sin(fAngle)` via x87 `fcos`/`fsin`.
 * 2. Computes signed distance `fPlaneDist` to the quad plane; if `fabs(fPlaneDist) >= fSphereRadius`, returns `false`.
 * 3. For each of the 4 edges (`i = 0..3`), computes signed outside distance `aEdgeDists[i]`; if `aEdgeDists[i] >= 0` and `aEdgeDists[i]^2 + fPlaneDist^2 >= fSphereRadiusSq`, returns `false`.
 * 4. For each adjacent edge pair `(j, (j+1)&3)`, if both edge distances are non-negative (sphere lies in the Voronoi region of corner `pVertices[(j+1)&3]`), computes the 3D squared distance from the sphere center to that corner and returns `false` if `>= fSphereRadiusSq`.
 * 5. Returns `true` if all plane, edge, and corner checks pass.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2 /Oi` emits inline `fcos`/`fsin`/`fabs`, keeps `aEdgeDists[4]` in a 16-byte stack array (`sub esp, 0x14`), and strength-reduces the first loop via pointer differences (`sub esi, ecx; sub edi, ecx; sub ebx, ecx`).
 */

#include <math.h>

struct CVector3 {
    float x;
    float y;
    float z;
};

bool __cdecl TestOrbitSphereQuadCollision(
    float fAngle,
    const float* pEdgeBaseDists,
    float fPlaneBaseDist,
    const float* pEdgeCosCoeffs,
    float fPlaneCosCoeff,
    const float* pEdgeSinCoeffs,
    float fPlaneSinCoeff,
    float fOrbitRadius,
    float fSphereRadius,
    float fSphereRadiusSq,
    const CVector3* pCenter,
    const CVector3* pVertices,
    const CVector3* pAxisU,
    const CVector3* pAxisV
) {
    float fCos = (float)cos(fAngle);
    float fSin = (float)sin(fAngle);

    float fPlaneDist = (fCos * fPlaneCosCoeff + fSin * fPlaneSinCoeff) * fOrbitRadius + fPlaneBaseDist;
    if ((float)fabs(fPlaneDist) >= fSphereRadius) {
        return false;
    }

    float aEdgeDists[4];
    for (int i = 0; i < 4; i++) {
        float d = (fCos * pEdgeCosCoeffs[i] + fSin * pEdgeSinCoeffs[i]) * fOrbitRadius + pEdgeBaseDists[i];
        aEdgeDists[i] = d;
        if (d >= 0.0f) {
            if (d * d + fPlaneDist * fPlaneDist >= fSphereRadiusSq) {
                return false;
            }
        }
    }

    for (int j = 0; j < 4; j++) {
        int nNext = (j + 1) & 3;
        if (aEdgeDists[j] >= 0.0f && aEdgeDists[nNext] >= 0.0f) {
            const CVector3& vVert = pVertices[nNext];
            float dx = (fCos * pAxisU->x + fSin * pAxisV->x) * fOrbitRadius + (pCenter->x - vVert.x);
            float dy = (fSin * pAxisV->y + fCos * pAxisU->y) * fOrbitRadius + (pCenter->y - vVert.y);
            float dz = (fSin * pAxisV->z + fCos * pAxisU->z) * fOrbitRadius + (pCenter->z - vVert.z);
            if (dz * dz + dy * dy + dx * dx >= fSphereRadiusSq) {
                return false;
            }
        }
    }

    return true;
}
