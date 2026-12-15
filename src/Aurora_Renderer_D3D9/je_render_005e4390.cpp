// Function: je_render_005e4390
// Address:  0x005e4390 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:59:55.061Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4390
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraCapsule::IntersectSphere` (`Aurora_Renderer_D3D9.cpp`) performs a 3D sphere-versus-segment/capsule intersection test by computing the squared distance from a query point to the object's line segment and comparing it against the squared combined radius.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CAuroraCapsule` (bounding volume / collision node):
 *   - `+0x6C`: `m_vOrigin` (`Vector3`), starting point of the line segment.
 *   - `+0x9C`: `m_vDirection` (`Vector3`), direction/extent vector of the line segment.
 * - `pCenter` (`[esp+0x4]`, `const Vector3*`): query sphere center.
 * - `fRadius` (`[esp+0x8]`, `float`): primary radius.
 * - `fMargin` (`[esp+0xC]`, `float`): additional radius/margin summed into `fRadius` (callee-cleaned `ret 0xc`).
 * 
 * Algorithm & Side Effects:
 * Computes `fRadius += fMargin`, calls cdecl helper `PointToSegmentDistSq(pCenter, &m_vOrigin, &m_vDirection, NULL)` to obtain the squared closest distance in `ST(0)`, squares `fRadius`, and returns `true` (`al = 1`) when `distSq <= fRadius * fRadius` or `false` (`al = 0`) otherwise. No object state is modified.
 * 
 * Edge Cases & Codegen Notes:
 * Modifying `fRadius` in place lets MSVC 7.1 `/O2 /Oy` spill the summed radius directly back into its incoming stack argument slot (`fstp DWORD PTR [esp+0x14]`), avoiding any local frame allocation and reproducing the exact `fld; fmul; add esp, 0x10; fcompp; fnstsw ax; test ah, 0x1; jne` sequence across all 22 instructions.
 */

#include "je_common.h"

extern "C" float PointToSegmentDistSq(const Vector3* pPoint, const Vector3* pOrigin, const Vector3* pDir, float* pfParam);

struct CAuroraCapsule {
    uint8_t m_pad00[0x6C];
    Vector3 m_vOrigin;
    uint8_t m_pad78[0x24];
    Vector3 m_vDirection;

    bool IntersectSphere(const Vector3* pCenter, float fRadius, float fMargin);
};

bool CAuroraCapsule::IntersectSphere(const Vector3* pCenter, float fRadius, float fMargin) {
    fRadius += fMargin;
    if (PointToSegmentDistSq(pCenter, &m_vOrigin, &m_vDirection, 0) <= fRadius * fRadius) {
        return true;
    }
    return false;
}
