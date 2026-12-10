// Function: je_render_005e3b80
// Address:  0x005e3b80 (247 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:08:23.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e3b80
/*
 * Notes:
 * Subsystem & Role:
 * `IntersectSphereBox` (0x005e3b80, 247 bytes) is a cdecl collision-detection routine in `Aurora_Renderer_D3D9.cpp` (invoked by the pairwise collision dispatcher at 0x005e3d80, sibling to `IntersectSphereCapsule` at 0x005e2b10). It tests overlap between a sphere volume and an oriented/bounded box volume by computing squared point-to-box distance, and populates both volumes' contact points upon intersection.
 * 
 * Parameters & Key Struct Offsets (`CCollisionVolume`):
 * - `pSphere` (`CCollisionVolume*`, `[esp+0x30]` -> `ESI`): Sphere volume providing world center via virtual slot 48 (`vtable + 0xc0`, `GetCenter()` returning `CVector3` by hidden sret pointer).
 * - `fSphereRadius` (`float`, `[esp+0x34]`): Sphere radius.
 * - `pBox` (`CCollisionVolume*`, `[esp+0x38]` -> `EDI`): Box volume with geometry data at `+0x6c` (`m_vBoxCenter` / origin) and `+0x9c` (`m_vBoxExtents` / orientation data).
 * - `fBoxRadius` (`float`, `[esp+0x3c]`): Box margin/padding radius added to `fSphereRadius`.
 * - `+0x60` (`m_vContactPoint`, 12 bytes): Output `CVector3` contact point written on both volumes when a collision occurs.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `fCombinedRadius = fSphereRadius + fBoxRadius` and default-initializes local `CVector3 vClosest` to `(0.0f, 0.0f, 0.0f)`.
 * 2. Calls `ComputePointBoxDistanceSq(&pSphere->GetCenter(), &pBox->m_vBoxCenter, &pBox->m_vBoxExtents, &vClosest)` (0x005d6740, cdecl) to obtain squared distance and closest point on the box.
 * 3. Evaluates `bHit = (fDistSq <= fCombinedRadius * fCombinedRadius)` via `fcompp` / `fnstsw ax` / `test ah, 0x1` / `jne`.
 * 4. If `bHit` is non-zero, stores `pSphere->m_vContactPoint = pSphere->ComputeContactPoint(pSphere->GetCenter(), vClosest, fSphereRadius)` and `pBox->m_vContactPoint = pBox->ComputeContactPoint(vClosest, pSphere->GetCenter(), fBoxRadius)` (`0x005e16a0`). Returns `bHit`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - On miss (`fDistSq > fCombinedRadius^2`), neither volume's `m_vContactPoint` is modified and `0` is returned immediately.
 * - Under MSVC 7.1 `/O2 /G7`, the 40-byte local frame (`sub esp, 0x28`) holds `fCombinedRadius`, `vClosest`, and two reused 12-byte sret temporaries; holding `bHit` in a local `int32_t` matches `mov ebx, 1` on the hit branch and `xor eax, eax` on the miss branch (`86/86` instructions, `stack_delta = 0`).
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CCollisionVolume {
public:
    uint8_t  m_pad04[0x5c];
    CVector3 m_vContactPoint;
    CVector3 m_vBoxCenter;
    uint8_t  m_pad78[0x24];
    CVector3 m_vBoxExtents;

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

extern "C" float ComputePointBoxDistanceSq(
    const CVector3* pPoint,
    const CVector3* pBoxCenter,
    const CVector3* pBoxExtents,
    CVector3* pOutClosest
);

int32_t IntersectSphereBox(
    CCollisionVolume* pSphere,
    float fSphereRadius,
    CCollisionVolume* pBox,
    float fBoxRadius
) {
    float fCombinedRadius = fSphereRadius + fBoxRadius;
    CVector3 vClosest;
    float fDistSq = ComputePointBoxDistanceSq(
        &pSphere->GetCenter(),
        &pBox->m_vBoxCenter,
        &pBox->m_vBoxExtents,
        &vClosest
    );

    int32_t bHit = (fDistSq <= fCombinedRadius * fCombinedRadius);
    if (bHit) {
        pSphere->m_vContactPoint = pSphere->ComputeContactPoint(pSphere->GetCenter(), vClosest, fSphereRadius);
        pBox->m_vContactPoint = pBox->ComputeContactPoint(vClosest, pSphere->GetCenter(), fBoxRadius);
    }
    return bHit;
}
