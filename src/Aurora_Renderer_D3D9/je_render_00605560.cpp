// Function: je_render_00605560
// Address:  0x00605560 (1977 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T04:01:08.365Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00605560
/*
 * Notes:
 * CDanglyMeshNode::ResolveCollisions (0x00605560) performs per-frame collision and pin-constraint resolution for cloth, hair, ribbons, and other simulated dangly mesh nodes attached to Aurora scene objects.
 * 
 * Execution proceeds in three phases:
 * 1. World-object broadphase and narrowphase collision: Reads the mesh node's center vertex world position (m_pVertices[m_pGeom->m_nCenterVertexIndex]) and bounding radius (m_pGeom->m_fBoundingRadius). If the owning CAuroraSceneObject (m_pOwnerObject) has world collision enabled (m_pFlags->m_nFlags & 1) and does not have object flag 0x1000000 set (vtable+0x60), it iterates over both scene object lists in CSceneManager (+0x408, lists 0 and 1). Other objects are rejected via a sphere-vs-sphere distance test against combined bounding radii (m_fBoundingRadius at +0x1e8). Surviving objects' active colliders (m_ppColliders at +0x170, count at +0x174, active flag at +0x50) are tested by primitive type (0=Sphere via vtable+0x80, 1=Capsule via vtable+0x84, 2=Quad/Plane via vtable+0x88) against the dangly mesh bounding sphere. Colliders that pass broadphase have their world AABB queried (vtable+0xc8) and every dangly vertex inside that AABB is pushed out via CCollisionVolume::ResolvePoint (vtable+0xd0).
 * 2. Local collider pass: Iterates the node's own m_ppLocalColliders array (+0x98, count +0x9c), skipping inactive colliders and resolving every mesh vertex that falls inside the collider's world AABB.
 * 3. Pin constraints: Iterates m_pPinConstraints (+0x8c, count +0x90). Each constraint queries its target CPinTargetNode world transform (vtable+0xc) and snaps the constrained vertex directly to the target position.
 * 
 * Modding notes: Disabling bit 0 of CObjectColliderFlags (+0x51) or setting object flag 0x1000000 skips all inter-object cloth collision for an actor while preserving self/local colliders and pin constraints. Oversized m_fBoundingRadius values on either the dangly geometry (+0x60) or scene object (+0x1e8) directly increase per-vertex ResolvePoint calls, while undersized values cause cloth clipping.
 */

#include "je_common.h"

struct CDanglyVec {
    float x, y, z;
    CDanglyVec() : x(0.0f), y(0.0f), z(0.0f) {}
    CDanglyVec(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
    inline CDanglyVec operator+(const CDanglyVec& o) const {
        return CDanglyVec(x + o.x, y + o.y, z + o.z);
    }
    inline CDanglyVec operator-(const CDanglyVec& o) const {
        return CDanglyVec(x - o.x, y - o.y, z - o.z);
    }
};

struct CDanglyQuat {
    float w, x, y, z;
    CDanglyQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

static inline float VecDot(const CDanglyVec& a, const CDanglyVec& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline float VecDotSph(const CDanglyVec& a, const CDanglyVec& b) {
    float tx = a.x * b.x; float s = tx + a.z * b.z; return s + a.y * b.y;
}

static inline float SqrF(float x) {
    return x * x;
}

static __forceinline bool IsOutsideAABB(const CDanglyVec& v, const CDanglyVec& vMin, const CDanglyVec& vMax) {
    bool bOut = (v.x < vMin.x);
    bOut |= (v.x > vMax.x);
    bOut |= (v.y < vMin.y);
    bOut |= (v.y > vMax.y);
    bOut |= (v.z < vMin.z);
    bOut |= (v.z > vMax.z);
    return bOut;
}

static __forceinline CDanglyVec RotateVecByQuat(const CDanglyQuat& q, const CDanglyVec& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float wx = q.x * q.w;
    float yz = q.y * q.z;
    float wy = q.y * q.w;
    float wz = q.z * q.w;

    return CDanglyVec(
        ((xy - wz) * v.y + (wy + xz) * v.z - (zz + yy) * v.x) * 2.0f + v.x,
        ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) * 2.0f + v.y,
        ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) * 2.0f + v.z
    );
}

struct CColliderGeom {
    uint32_t m_nType;
    uint8_t m_pad[0x4c];
    uint8_t m_bActive;
    CColliderGeom* AsCollider();
};

struct CSphereGeom {
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0c() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1c() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2c() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3c() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4c() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5c() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6c() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7c() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0; virtual void V8c() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9c() = 0;
    virtual void Va0() = 0; virtual void Va4() = 0; virtual void Va8() = 0; virtual void Vac() = 0;
    virtual void Vb0() = 0; virtual void Vb4() = 0; virtual void Vb8() = 0; virtual void Vbc() = 0;
    virtual CDanglyVec GetWorldCenter() = 0;
};

struct CCapsuleGeom {
    uint8_t m_pad0[0x44];
    CDanglyVec m_vEndA;
    CDanglyVec* GetEndB();
};

struct CQuadGeom {
    CDanglyVec* GetOrigin();
    CDanglyVec* GetNormal();
};

struct CCollisionVolume {
    CColliderGeom* m_pGeom;
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0c() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1c() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2c() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3c() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4c() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5c() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6c() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7c() = 0;
    virtual CSphereGeom* AsSphere() = 0;
    virtual CCapsuleGeom* AsCapsule() = 0;
    virtual CQuadGeom* AsQuad() = 0;
    virtual void V8c() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9c() = 0;
    virtual void Va0() = 0; virtual void Va4() = 0; virtual void Va8() = 0; virtual void Vac() = 0;
    virtual void Vb0() = 0; virtual void Vb4() = 0; virtual void Vb8() = 0; virtual void Vbc() = 0;
    virtual void Vc0() = 0; virtual void Vc4() = 0;
    virtual void GetWorldAABB(CDanglyVec& vMin, CDanglyVec& vMax, float fRadius) = 0;
    virtual void Vcc() = 0;
    virtual bool ResolvePoint(const CDanglyVec& vIn, CDanglyVec& vOut) = 0;

    float GetScaledRadius();
};

struct CObjectColliderFlags {
    uint8_t m_pad0[0x50];
    uint8_t m_pad1;
    uint8_t m_nFlags;
};

struct CAuroraSceneObject {
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0c() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1c() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2c() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3c() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4c() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5c() = 0;
    virtual bool HasObjectFlags(uint32_t nFlags) = 0;

    uint8_t m_pad0[0x40];
    CObjectColliderFlags* m_pFlags;
    uint8_t m_pad1[0x78 - 0x48];
    CDanglyVec m_vWorldPos;
    uint8_t m_pad2[0x170 - 0x84];
    CCollisionVolume** m_ppColliders;
    int32_t m_nNumColliders;
    uint8_t m_pad3[0x1e8 - 0x178];
    float m_fBoundingRadius;

    inline uint8_t HasWorldCollision() const {
        return m_pFlags ? (uint8_t)(m_pFlags->m_nFlags & 1) : (uint8_t)0;
    }
};

struct CSceneObjectList {
    CAuroraSceneObject** m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;
};

struct CSceneManager {
    uint8_t m_pad0[0x408];
    CSceneObjectList m_ObjectLists[2];
};

struct CPinTargetNode {
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void GetWorldTransform(CDanglyVec* pPos, CDanglyQuat* pOrient) = 0;
};

struct SDanglyPinConstraint {
    int32_t m_nVertexIndex;
    CDanglyVec m_vLocalOffset;
    CPinTargetNode* m_pTargetNode;
};

struct CDanglyMeshGeom {
    uint8_t m_pad0[0x60];
    float m_fBoundingRadius;
    uint8_t m_pad1[0xec - 0x64];
    int16_t m_nNumVertices;
    uint8_t m_pad2[0x174 - 0xee];
    int32_t m_nCenterVertexIndex;
};

extern CSceneManager* g_pSceneManager;
extern uint32_t g_nSphereColliderType;
extern uint32_t g_nCapsuleColliderType;

extern float DistSqPointToSegment(const CDanglyVec* pPoint, const CDanglyVec* pSegA, const CDanglyVec* pSegB, CDanglyVec* pClosest);
extern float DistSqPointToQuad(const CDanglyVec* pPoint, const CDanglyVec* pOrigin, const CDanglyVec* pNormal, CDanglyVec* pClosest);

struct CDanglyMeshNode {
    uint8_t m_pad0[0x4];
    CDanglyMeshGeom* m_pGeom;
    uint8_t m_pad1[0x38 - 0x8];
    CAuroraSceneObject* m_pOwnerObject;
    uint8_t m_pad2[0x80 - 0x3c];
    CDanglyVec* m_pVertices;
    uint8_t m_pad3[0x8c - 0x84];
    SDanglyPinConstraint* m_pPinConstraints;
    int32_t m_nNumPinConstraints;
    uint32_t m_pad4;
    CCollisionVolume** m_ppLocalColliders;
    int32_t m_nNumLocalColliders;

    void ResolveCollisions();
};

void CDanglyMeshNode::ResolveCollisions() {
    CDanglyMeshGeom* pGeom = m_pGeom;
    int32_t nObj, nCol;
    
    if (m_pOwnerObject->HasWorldCollision()) {
        for (int32_t nList = 0; nList < 2; ++nList) {
            for (nObj = 0; nObj < g_pSceneManager->m_ObjectLists[nList].m_nCount; ++nObj) {
                CAuroraSceneObject* pObj = g_pSceneManager->m_ObjectLists[nList].m_pData[nObj];
                if (pObj->HasObjectFlags(0x1000000) && pObj != m_pOwnerObject) {
                    CDanglyVec vCenter = m_pVertices[pGeom->m_nCenterVertexIndex];
                    if (VecDot(vCenter - pObj->m_vWorldPos, vCenter - pObj->m_vWorldPos) < SqrF(pObj->m_fBoundingRadius + pGeom->m_fBoundingRadius)) {
                        CDanglyVec vClosest;
                        for (nCol = 0; nCol < pObj->m_nNumColliders; ++nCol) {
                            CCollisionVolume* pVol = pObj->m_ppColliders[nCol];
                            if (pVol->m_pGeom->AsCollider()->m_bActive) {
                                uint32_t nType = pVol->m_pGeom->AsCollider()->m_nType;
                                bool bHit;
                                if (nType == g_nSphereColliderType) {
                                    float fDistSq = VecDotSph(
                                        vCenter - pVol->AsSphere()->GetWorldCenter(),
                                        vCenter - pVol->AsSphere()->GetWorldCenter());
                                    bHit = (fDistSq < (pVol->GetScaledRadius() + pGeom->m_fBoundingRadius) * (pVol->GetScaledRadius() + pGeom->m_fBoundingRadius));
                                } else if (nType == g_nCapsuleColliderType) {
                                    CDanglyVec vEndA;
                                    CDanglyVec vEndB;
                                    vEndA = pVol->AsCapsule()->m_vEndA;
                                    vEndB = *pVol->AsCapsule()->GetEndB();
                                    float fDistSq = DistSqPointToSegment(&vCenter, &vEndA, &vEndB, &vClosest);
                                    bHit = (fDistSq < (pVol->GetScaledRadius() + pGeom->m_fBoundingRadius) * (pVol->GetScaledRadius() + pGeom->m_fBoundingRadius));
                                } else {
                                    float fDistSq = DistSqPointToQuad(&vCenter, pVol->AsQuad()->GetOrigin(), pVol->AsQuad()->GetNormal(), &vClosest);
                                    bHit = (fDistSq < (pVol->GetScaledRadius() + pGeom->m_fBoundingRadius) * (pVol->GetScaledRadius() + pGeom->m_fBoundingRadius));
                                }
                                if (bHit) {
                                    for (int32_t i = 0; i < pGeom->m_nNumVertices; ++i) {
                                        CDanglyVec* pVert = &m_pVertices[i];
                                        CDanglyVec vResolved;
                                        if (pVol->ResolvePoint(*pVert, vResolved)) {
                                            *pVert = vResolved;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    CDanglyVec vResolved;
    {
        CDanglyVec vMin;
        CDanglyVec vMax;
        for (nObj = 0; nObj < m_nNumLocalColliders; ++nObj) {
            CCollisionVolume* pVol = m_ppLocalColliders[nObj];
            pVol->GetWorldAABB(vMin, vMax, pVol->GetScaledRadius());
            for (nCol = 0; nCol < pGeom->m_nNumVertices; ++nCol) {
                CDanglyVec* pVert = &m_pVertices[nCol];
                if (!IsOutsideAABB(*pVert, vMin, vMax)) {
                    if (pVol->ResolvePoint(*pVert, vResolved)) {
                        *pVert = vResolved;
                    }
                }
            }
        }
    }

    for (int32_t nPin = 0; nPin < m_nNumPinConstraints; ++nPin) {
        CDanglyVec vPos;
        CDanglyQuat qOrient;
        SDanglyPinConstraint* pPin = &m_pPinConstraints[nPin];
        pPin->m_pTargetNode->GetWorldTransform(&vPos, &qOrient);
        CDanglyVec vWorld = RotateVecByQuat(qOrient, pPin->m_vLocalOffset) + vPos;
        m_pVertices[pPin->m_nVertexIndex] = vWorld;
    }
}
