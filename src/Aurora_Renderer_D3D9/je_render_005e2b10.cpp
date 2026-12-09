// Function: je_render_005e2b10
// Address:  0x005e2b10 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:39:24.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2b10
/*
 * Notes:
 * Subsystem & Role:
 * `IntersectSphereCapsule` (0x005e2b10, 244 bytes) is a cdecl collision-detection helper in the Aurora rendering/collision module (`Aurora_Renderer_D3D9.cpp`), invoked by the pairwise collision dispatcher (0x005e3d80). It performs an intersection test between a bounding sphere volume and a line-segment capsule volume, and populates per-volume contact points when an overlap is detected.
 * 
 * Parameters & Key Struct Offsets (`CCollisionVolume`):
 * - `pSphere` (`CCollisionVolume*`, `[esp+0x38]`): Sphere collision volume whose world center is retrieved via virtual slot 48 (`vtable + 0xc0`, `GetCenter()` returning `CVector3` by hidden sret pointer).
 * - `fSphereRadius` (`float`, `[esp+0x3c]`): Radius of the sphere volume.
 * - `pCapsule` (`CCollisionVolume*`, `[esp+0x40]`): Capsule collision volume with segment endpoints at `+0x44` (`m_vSegmentStart`, 12 bytes) and `+0x6c` (`m_vSegmentEnd`, 12 bytes).
 * - `fCapsuleRadius` (`float`, `[esp+0x44]`): Radius of the capsule volume.
 * - `+0x60` (`m_vContactPoint`, 12 bytes): Output `CVector3` contact point written on both volumes upon intersection.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `fCombinedRadius = fSphereRadius + fCapsuleRadius` and default-initializes a local `CVector3 vClosest` (`0.0f, 0.0f, 0.0f`).
 * 2. Calls `ComputePointSegmentDistanceSq` (0x005d5260, cdecl) with `&pSphere->GetCenter()`, `&pCapsule->m_vSegmentStart`, `&pCapsule->m_vSegmentEnd`, and `&vClosest` to find the squared distance from the sphere center to the capsule axis and the closest point on the segment.
 * 3. Evaluates `bHit = (fDistSq <= fCombinedRadius * fCombinedRadius)` via `fcomp` / `fnstsw ax` / `test ah, 0x41` / `jp`.
 * 4. If `bHit` is non-zero, computes and stores `pSphere->m_vContactPoint = pSphere->ComputeContactPoint(pSphere->GetCenter(), vClosest, fSphereRadius)` and `pCapsule->m_vContactPoint = pCapsule->ComputeContactPoint(vClosest, pSphere->GetCenter(), fCapsuleRadius)` (thiscall helper at 0x005e16a0). Returns `bHit` (1 on overlap, 0 on miss).
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Degenerate zero-length capsules are handled inside `ComputePointSegmentDistanceSq`. If there is no overlap, neither volume's `m_vContactPoint` is modified.
 * - Compiled under MSVC 7.1 `/O2 /G7`, the 40-byte stack frame (`sub esp, 0x28`) holds `fCombinedRadius`, `vClosest`, and two 12-byte `CVector3` sret temporaries reused across both contact-point assignments. Storing `bHit` in a local `int32_t` causes MSVC to keep `ebx = 1` across the hit branch while emitting `xor eax, eax` on the early miss path.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CCollisionVolume {
public:
    uint8_t  m_pad04[0x40];
    CVector3 m_vSegmentStart;
    uint8_t  m_pad50[0x10];
    CVector3 m_vContactPoint;
    CVector3 m_vSegmentEnd;

    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual CVector3 GetCenter();

    CVector3 ComputeContactPoint(const CVector3& vPointA, const CVector3& vPointB, float fRadius);
};

extern "C" float ComputePointSegmentDistanceSq(
    const CVector3* pPoint,
    const CVector3* pSegStart,
    const CVector3* pSegEnd,
    CVector3* pOutClosest
);

int32_t IntersectSphereCapsule(
    CCollisionVolume* pSphere,
    float fSphereRadius,
    CCollisionVolume* pCapsule,
    float fCapsuleRadius
) {
    float fCombinedRadius = fSphereRadius + fCapsuleRadius;
    CVector3 vClosest;
    float fDistSq = ComputePointSegmentDistanceSq(
        &pSphere->GetCenter(),
        &pCapsule->m_vSegmentStart,
        &pCapsule->m_vSegmentEnd,
        &vClosest
    );

    int32_t bHit = (fDistSq <= fCombinedRadius * fCombinedRadius);
    if (bHit) {
        pSphere->m_vContactPoint = pSphere->ComputeContactPoint(pSphere->GetCenter(), vClosest, fSphereRadius);
        pCapsule->m_vContactPoint = pCapsule->ComputeContactPoint(vClosest, pSphere->GetCenter(), fCapsuleRadius);
    }
    return bHit;
}
