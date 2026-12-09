// Function: je_render_005e2c10
// Address:  0x005e2c10 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:17:44.138Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2c10
/*
 * Notes:
 * IntersectCollisionCapsules(CCollisionCapsule* pCapsuleA, float fRadiusA, CCollisionCapsule* pCapsuleB, float fRadiusB) (0x005e2c10, 239 bytes) tests two 3D line-segment capsules for intersection and, when overlapping, computes and stores the world-space contact point on each capsule.
 * 
 * Parameters & Key Offsets:
 * - pCapsuleA (cdecl +0x4 -> edi), pCapsuleB (cdecl +0xc -> esi): CCollisionCapsule objects.
 *   - +0x44..+0x4f (CVector3 m_vSegmentStart): capsule medial axis start endpoint.
 *   - +0x60..+0x6b (CVector3 m_vContactPoint): output contact point written on collision.
 *   - +0x6c..+0x77 (CVector3 m_vSegmentEnd): capsule medial axis end endpoint.
 *   - ComputeContactPoint (0x005e16a0): __thiscall returning CVector3 via hidden sret pointer.
 * - fRadiusA (cdecl +0x8), fRadiusB (cdecl +0x10): radii of the two capsules.
 * 
 * Algorithm & Side Effects:
 * 1. Computes fCombinedRadius = fRadiusA + fRadiusB and zero-initializes local CVector3 closest points vClosestA and vClosestB.
 * 2. Calls ComputeSegmentDistanceSq (0x005d62a0, cdecl) on both medial segments to obtain squared segment distance fDistSq and the closest point pair.
 * 3. Sets bHit = (fDistSq <= fCombinedRadius * fCombinedRadius). If true, computes both capsules' contact points via ComputeContactPoint and stores them into m_vContactPoint (+0x60). Returns bHit (1 on overlap, 0 otherwise).
 * 
 * Codegen Notes:
 * Capturing bHit from the float comparison before if (bHit) causes MSVC 7.1 to allocate bHit=1 in ebx across both ComputeContactPoint calls and return xor eax,eax on the miss path, while evaluating both contact assignments in a single statement keeps both 12-byte sret temporaries distinct in the 0x34-byte stack frame and copies directly from [eax+0..8].
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CCollisionCapsule {
public:
    uint8_t  m_pad00[0x44];
    CVector3 m_vSegmentStart;
    uint8_t  m_pad50[0x10];
    CVector3 m_vContactPoint;
    CVector3 m_vSegmentEnd;

    CVector3 ComputeContactPoint(const CVector3& vPointA, const CVector3& vPointB, float fRadius);
};

extern "C" float ComputeSegmentDistanceSq(
    const CVector3* pStartA,
    const CVector3* pEndA,
    const CVector3* pStartB,
    const CVector3* pEndB,
    CVector3* pOutClosestA,
    CVector3* pOutClosestB
);

int32_t IntersectCollisionCapsules(
    CCollisionCapsule* pCapsuleA,
    float fRadiusA,
    CCollisionCapsule* pCapsuleB,
    float fRadiusB
) {
    float fCombinedRadius = fRadiusA + fRadiusB;
    CVector3 vClosestA;
    CVector3 vClosestB;
    float fDistSq = ComputeSegmentDistanceSq(
        &pCapsuleA->m_vSegmentStart,
        &pCapsuleA->m_vSegmentEnd,
        &pCapsuleB->m_vSegmentStart,
        &pCapsuleB->m_vSegmentEnd,
        &vClosestA,
        &vClosestB
    );

    int32_t bHit = (fDistSq <= fCombinedRadius * fCombinedRadius);
    if (bHit) {
        pCapsuleA->m_vContactPoint = pCapsuleA->ComputeContactPoint(vClosestA, vClosestB, fRadiusA),
        pCapsuleB->m_vContactPoint = pCapsuleB->ComputeContactPoint(vClosestB, vClosestA, fRadiusB);
    }
    return bHit;
}
