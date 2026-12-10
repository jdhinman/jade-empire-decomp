// Function: je_game_0041c310
// Address:  0x0041c310 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:46:16.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041c310
/*
 * Notes:
 * `CCollisionWorld::HasClearLineOfSight` (at `0x0041c310`, 290 bytes) performs a line-of-sight raycast from an origin point to an elevated target position (`z + 0.8f`) on `pTarget1`, with an optional fallback raycast to `pTarget2` when the first cast reports clear and `nMode` is `0` or `1`.
 * 
 * ### Parameters & Key Types
 * - `this` (`CCollisionWorld*`): Collision/raycast subsystem exposing `CastSightRay(const CFloatVec3*, const CFloatVec3*, CRayHitResult*, CGameObject*, CGameObject*, CObjectId)` (`0x0041b620`).
 * - `pOrigin` (`const CFloatVec3*`): Source world position copied into local `vOrigin`.
 * - `nUnused2`, `nUnused5` (`int32_t`): Unused arguments kept for signature alignment (`ret 0x18`).
 * - `pTarget1`, `pTarget2` (`CGameObject*`): Game objects providing `GetTransform()` at vtable `+0x74` (slot 29, returning a `CTransformData*` with `CFloatVec3 m_vPos` at `+0x04`) and `CObjectId m_oid` at `+0x08`.
 * - `nMode` (`int32_t`): Mode flag enabling the secondary raycast to `pTarget2` when equal to `0` or `1`.
 * - `CRayHitResult` (size `0x78` bytes): Contains a 12-byte POD `CFloatVec3 m_vHitPos` followed by a `0x6c`-byte `CRayHitDetail` constructed via `0x0040f6e0`.
 * 
 * ### Algorithm & Side Effects
 * 1. Default-constructs `hitResult`, copies `vOrigin = *pOrigin`, and zero-initializes `vTarget`.
 * 2. Fetches `pTarget1->GetTransform()->m_vPos`, adds `0.8f` (`0x006e320c`) to `vTarget.z` (chest/eye height offset), and calls `bHit = CastSightRay(&vOrigin, &vTarget, &hitResult, pTarget1, pTarget2, pTarget1->m_oid)`.
 * 3. If `bHit == 0` and `(nMode == 1 || nMode == 0)`, updates `vTarget = pTarget2->GetTransform()->m_vPos`, adds `0.8f` to `vTarget.z`, and repeats `CastSightRay` with `pTarget2->m_oid`.
 * 4. Returns `bHit == 0` (`1` if unobstructed, `0` if obstructed).
 * 
 * ### Compiler Codegen Notes
 * Because `CRayHitResult` embeds `CRayHitDetail` at offset `+0x0c`, MSVC 7.1 `/O2` allocates an exact `0x90`-byte stack frame (`vTarget` `+0x0c`, `vOrigin` `+0x18`, `hitResult` `+0x24`, invoking `CRayHitDetail::CRayHitDetail` at `[esp+0x30]`), inlines `CObjectId`'s self-assignment-guarded copy constructor for the by-value `oidIgnore` arguments, and compiles `bHit == 0` into `xor ecx, ecx; test eax, eax; sete cl; mov eax, ecx`.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CTransformData {
    uint32_t m_nField00;
    CFloatVec3 m_vPos;
};

class CGameObject {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {}
    virtual CTransformData* GetTransform() { return 0; }

    uint32_t m_nField04;
    CObjectId m_oid;
};

class CRayHitDetail {
public:
    uint32_t m_aFields[27];
    CRayHitDetail();
};

class CRayHitResult {
public:
    CFloatVec3 m_vHitPos;
    CRayHitDetail m_detail;
};

class CCollisionWorld {
public:
    int32_t CastSightRay(const CFloatVec3* pStart, const CFloatVec3* pEnd, CRayHitResult* pResult, CGameObject* pObj1, CGameObject* pObj2, CObjectId oidIgnore);
    int32_t HasClearLineOfSight(const CFloatVec3* pOrigin, int32_t nUnused2, CGameObject* pTarget1, CGameObject* pTarget2, int32_t nUnused5, int32_t nMode);
};

int32_t CCollisionWorld::HasClearLineOfSight(const CFloatVec3* pOrigin, int32_t nUnused2, CGameObject* pTarget1, CGameObject* pTarget2, int32_t nUnused5, int32_t nMode) {
    (void)nUnused2;
    (void)nUnused5;

    CRayHitResult hitResult;
    CFloatVec3 vOrigin = *pOrigin;
    CFloatVec3 vTarget(0.0f, 0.0f, 0.0f);

    vTarget = pTarget1->GetTransform()->m_vPos;
    vTarget.z += 0.8f;

    int32_t bHit = CastSightRay(&vOrigin, &vTarget, &hitResult, pTarget1, pTarget2, pTarget1->m_oid);
    if (!bHit && (nMode == 1 || nMode == 0)) {
        vTarget = pTarget2->GetTransform()->m_vPos;
        vTarget.z += 0.8f;
        bHit = CastSightRay(&vOrigin, &vTarget, &hitResult, pTarget1, pTarget2, pTarget2->m_oid);
    }

    return bHit == 0;
}
