// Function: je_anim_0045e9f0
// Address:  0x0045e9f0 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:53:59.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045e9f0
/*
 * Notes:
 * Role & Subsystem:
 * CCollisionManager::ResolveCollision (VA 0x0045e9f0, 255 bytes, Animation_Skeleton.cpp) dispatches per-body collision resolution between dynamic swept-movement bodies (computing an updated position and invoking `UpdateTransform`) and static/trigger collision bodies (delegating to `ResolveStaticCollision` for body types 0 and 1).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CCollisionManager*`): exposes `ComputeMovedPosition(CCollisionBody*, const CVector3&, int32_t*)` (`0x0045d6b0`, returning a 12-byte `CVector3` via hidden sret pointer) and `ResolveStaticCollision(CCollisionBody*)` (`0x0045e300`).
 * - `pBody` (`CCollisionBody*`, `[esp+0x28]`): polymorphic collision body with virtual `IsDynamic()` at vtable `+0x00` and virtual `UpdateTransform(const CVector3&, const CVector3&, const CVector3&)` at vtable `+0x14`.
 * - `CCollisionBody` data fields: `int32_t m_bActive` (`+0x04`), `void* m_pShape` (`+0x08`), `uint32_t m_nFlags` (`+0x10`, bit 2 = `0x4`), `int32_t m_nBodyType` (`+0x18`), `CVector3 m_vPosition` (`+0x48`), `CVector3 m_vVelocity` (`+0x54`), and `CVector3 m_vOrientation` (`+0x6c`).
 * 
 * Algorithm & Side Effects:
 * Queries `pBody->IsDynamic()`. For dynamic bodies, returns `0` immediately if `pBody->m_pShape` is null; otherwise computes `vNewPos = ComputeMovedPosition(pBody, pBody->GetPosition(), &bHit)`, calls `pBody->UpdateTransform(vNewPos, pBody->GetOrientation(), pBody->GetVelocity())`, and returns `bHit`. For non-dynamic bodies, checks whether `(pBody->m_nFlags & 4) != 0 || pBody->m_bActive != 0`; if so, dispatches body types `1` and `0` to `ResolveStaticCollision(pBody)` and returns `0` for type `2` or any other type.
 * 
 * Edge Cases & Codegen Details:
 * By-value inline getters `GetPosition()`, `GetVelocity()`, and `GetOrientation()` produce the exact `0x24`-byte frame (three 12-byte `CVector3` slots) with `bHit` reusing the dead `pBody` argument slot (`[esp+0x30]`). Including the full `if (m_nBodyType == 1) ... else if (m_nBodyType == 0) ... else if (m_nBodyType == 2) return 0; else return 0;` chain prevents early condition folding and reproduces MSVC 7.1's exact `cmp eax, 1; jne; [call+ret]; test eax, eax; je` backward tail-merge.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CCollisionBody {
    int32_t  m_bActive;
    void*    m_pShape;
    uint8_t  m_pad0C[0x04];
    uint32_t m_nFlags;
    uint8_t  m_pad14[0x04];
    int32_t  m_nBodyType;
    uint8_t  m_pad1C[0x2c];
    CVector3 m_vPosition;
    CVector3 m_vVelocity;
    uint8_t  m_pad60[0x0c];
    CVector3 m_vOrientation;

    virtual int32_t IsDynamic();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UpdateTransform(const CVector3& vPos, const CVector3& vOrient, const CVector3& vVel);

    CVector3 GetPosition() const { return m_vPosition; }
    CVector3 GetVelocity() const { return m_vVelocity; }
    CVector3 GetOrientation() const { return m_vOrientation; }
};

struct CCollisionManager {
    CVector3 ComputeMovedPosition(CCollisionBody* pBody, const CVector3& vPos, int32_t* pOutHit);
    int32_t ResolveStaticCollision(CCollisionBody* pBody);
    int32_t ResolveCollision(CCollisionBody* pBody);
};

int32_t CCollisionManager::ResolveCollision(CCollisionBody* pBody) {
    if (pBody->IsDynamic()) {
        if (pBody->m_pShape == 0) {
            return 0;
        }
        int32_t bHit;
        CVector3 vNewPos;
        vNewPos = ComputeMovedPosition(pBody, pBody->GetPosition(), &bHit);
        pBody->UpdateTransform(vNewPos, pBody->GetOrientation(), pBody->GetVelocity());
        return bHit;
    }

    if ((pBody->m_nFlags & 4) != 0 || pBody->m_bActive != 0) {
        if (pBody->m_nBodyType == 1) {
            return ResolveStaticCollision(pBody);
        } else if (pBody->m_nBodyType == 0) {
            return ResolveStaticCollision(pBody);
        } else if (pBody->m_nBodyType == 2) {
            return 0;
        } else {
            return 0;
        }
    }

    return 0;
}
