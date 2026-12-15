// Function: je_render_005e2450
// Address:  0x005e2450 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:37:36.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2450
/*
 * Notes:
 * CAuroraBoundingCapsule::IntersectsSphere (Aurora_Renderer_D3D9.cpp, 0x005e2450) tests whether a sphere intersects (or lies within a given margin of) a bounding volume/capsule defined by two geometry fields at offsets +0x44 and +0x6C.
 * 
 * Parameters & Key Fields (this in ECX, 3 stack args, ret 0xC):
 * - pCenter (const Vector3*, [esp+0x4]): center point of the query sphere.
 * - fRadius (float, [esp+0x8]): sphere radius (summed in-place with fMargin).
 * - fMargin (float, [esp+0xC]): extra padding/capsule radius added to fRadius.
 * - +0x44 (Vector3 m_vSegmentStart): first geometry endpoint/anchor passed to the distance helper.
 * - +0x6C (Vector3 m_vSegmentEnd): second geometry endpoint/anchor passed to the distance helper.
 * 
 * Algorithm & Side Effects:
 * Computes the combined radius (fRadius + fMargin) and calls the __cdecl squared-distance helper at 0x005d5260 with (pCenter, &m_vSegmentStart, &m_vSegmentEnd, NULL). Compares the returned squared distance on x87 ST(0) against combinedRadius^2 and returns true (al=1) if distSq <= combinedRadius^2, or false (al=0) otherwise. Read-only with no state mutations.
 * 
 * Codegen Notes:
 * Updating parameter fRadius in-place (fRadius += fMargin) reuses the [esp+0x8] stack slot across the __cdecl call, letting MSVC 7.1 (/O2) emit fld/fmul directly from [esp+0x18] followed by fcompp, fnstsw ax, and test ah, 0x1.
 */

#include "je_common.h"

extern "C" float __cdecl PointToSegmentDistSq(const Vector3* pPoint, const Vector3* pSegStart, const Vector3* pSegEnd, float* pOutParam);

class CAuroraBoundingCapsule {
public:
    unsigned char m_pad00[0x44];
    Vector3 m_vSegmentStart;
    unsigned char m_pad50[0x1C];
    Vector3 m_vSegmentEnd;

    bool IntersectsSphere(const Vector3* pCenter, float fRadius, float fMargin);
};

bool CAuroraBoundingCapsule::IntersectsSphere(const Vector3* pCenter, float fRadius, float fMargin) {
    fRadius += fMargin;
    if (PointToSegmentDistSq(pCenter, &m_vSegmentStart, &m_vSegmentEnd, 0) <= fRadius * fRadius) {
        return true;
    }
    return false;
}
