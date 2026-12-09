// Function: je_render_005e3c80
// Address:  0x005e3c80 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:28:51.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e3c80
/*
 * Notes:
 * TestVolumeSegmentOverlap (VA 0x005e3c80, Aurora_Renderer_D3D9.cpp) is a __cdecl collision-detection routine that tests whether two capsule/segment collision volumes overlap within the sum of their radii and, on intersection, computes and stores each volume's contact point.
 * 
 * Parameters & Key Offsets:
 * - pVolA ([esp+4]), pVolB ([esp+12]): CCollisionVolume* instances being tested.
 * - fRadiusA ([esp+8]), fRadiusB ([esp+16]): bounding radii of the two volumes.
 * - CCollisionVolume layout: +0x44 CVector3 m_vSegmentStart (vol A endpoint 0), +0x60 CVector3 m_vContactPoint (contact output on both volumes), +0x6C CVector3 m_vSegmentEnd (vol A endpoint 1 / vol B endpoint 0), +0x9C CVector3 m_vSecondaryAxis (vol B endpoint 1).
 * 
 * Algorithm & Side Effects:
 * 1. Computes fCombinedRadius = fRadiusA + fRadiusB and zero-initializes local closest-point outputs vClosestA and vClosestB.
 * 2. Calls SegmentSegmentDistSq (0x005d67d0) on (&pVolA->m_vSegmentStart, &pVolA->m_vSegmentEnd, &pVolB->m_vSegmentEnd, &pVolB->m_vSecondaryAxis, &vClosestA, &vClosestB).
 * 3. Compares fDistSq against fCombinedRadius * fCombinedRadius via x87 fcompp. If fDistSq <= fCombinedRadius^2, computes and stores both contact points via CCollisionVolume::ComputeContactOffset (0x005e16a0) into +0x60 on each volume and returns 1; otherwise returns 0.
 * 
 * Compiler Codegen Notes:
 * Declaring int32_t bHit uninitialized and assigning 1/0 in the if/else causes MSVC 7.1 (/O2) to shrink-wrap push ebx; mov ebx, 1 inside the hit branch. Combining both ComputeContactOffset assignments into one full-expression keeps both 12-byte hidden-sret temporaries live in distinct stack slots (sub esp, 0x34) while copying directly through EAX.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CCollisionVolume {
public:
    uint8_t m_pad00[0x44];
    CVector3 m_vSegmentStart;
    uint8_t m_pad50[0x10];
    CVector3 m_vContactPoint;
    CVector3 m_vSegmentEnd;
    uint8_t m_pad78[0x24];
    CVector3 m_vSecondaryAxis;

    CVector3 ComputeContactOffset(const CVector3* pPointA, const CVector3* pPointB, float fRadius);
};

extern float SegmentSegmentDistSq(const CVector3* pA0, const CVector3* pA1,
                                  const CVector3* pB0, const CVector3* pB1,
                                  CVector3* pClosestA, CVector3* pClosestB);

int32_t TestVolumeSegmentOverlap(CCollisionVolume* pVolA, float fRadiusA,
                                 CCollisionVolume* pVolB, float fRadiusB) {
    float fCombinedRadius = fRadiusA + fRadiusB;
    CVector3 vClosestA;
    CVector3 vClosestB;

    float fDistSq = SegmentSegmentDistSq(&pVolA->m_vSegmentStart, &pVolA->m_vSegmentEnd,
                                         &pVolB->m_vSegmentEnd, &pVolB->m_vSecondaryAxis,
                                         &vClosestA, &vClosestB);

    int32_t bHit;
    if (fDistSq <= fCombinedRadius * fCombinedRadius) {
        bHit = 1;
        (pVolA->m_vContactPoint = pVolA->ComputeContactOffset(&vClosestA, &vClosestB, fRadiusA)),
        (pVolB->m_vContactPoint = pVolB->ComputeContactOffset(&vClosestB, &vClosestA, fRadiusB));
    } else {
        bHit = 0;
    }

    return bHit;
}
