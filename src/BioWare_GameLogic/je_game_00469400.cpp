// Function: je_game_00469400
// Address:  0x00469400 (643 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:39:20.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00469400
/*
 * Notes:
 * CGameEntity::IntersectRay (BioWare_GameLogic.cpp) performs a world-space ray/segment intersection test against an entity's render-model collision mesh and populates a CRayHitInfo result structure.
 * 
 * Parameters (__thiscall, ret 0x1c):
 * - this (ecx -> esi): CGameEntity* with CRenderModel* m_pModel at +0x4c (holding CCollisionMesh* at +0x48).
 * - vStart, vEnd ([esp+0xf0], [esp+0xfc]): Ray segment endpoints passed by value as CVector3 (12 bytes each).
 * - pHitInfo ([esp+0x108] -> edi): Input/output CRayHitInfo* (m_nMask +0x00, m_bHit +0x0c, m_nFaceId +0x10, m_vHitPos +0x14, m_nMaterialId +0x20).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a 0xac-byte SEH-guarded CCollisionQuery(0, 0) on the stack, sets flags (+0xa0/+0xa1/+0x00 = 1), and enables collision filters 1, 0, and 4 via SetFilter when pHitInfo->m_nMask matches vtable masks (+0x58, +0x4c, +0x54).
 * 2. If m_pModel and m_pModel->m_pCollisionMesh are non-null, transforms vStart/vEnd to local space (vtable +0x78), zeroes vHitPos, and calls IntersectSegment (vtable +0x40, scale 1.0f).
 * 3. On miss (<= 0), retries after nudging vStart and vEnd by CVector3(0.00070710678f, 0.00070710678f, 0.0f) via operator+= (sqrt(0.5)*0.001f diagonal epsilon to avoid edge/seam misses).
 * 4. On hit (> 0), transforms vHitPos back to world space (vtable +0x7c), copies face/material IDs from query (+0x80, +0x78), sets m_bHit = 1, destroys query, and returns 1 (else 0).
 * 
 * Codegen: Declaring vHitPos before query and using CVector3::operator+= reproduces the exact 0xd0 frame, FPU schedule, and shared hit tail.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector3& operator+=(const CVector3& o) { x += o.x; y += o.y; z += o.z; return *this; }
};

class CCollisionQuery {
public:
    int32_t m_bEnableHitData;
    uint32_t m_pad04[0x1d];
    uint32_t m_nMaterialId;
    uint32_t m_nPad7C;
    uint32_t m_nFaceId;
    uint32_t m_pad84[0x07];
    uint8_t m_bFlagA0;
    uint8_t m_bFlagA1;
    uint16_t m_padA2;
    uint32_t m_padA4[2];

    CCollisionQuery(int32_t nArg0, int32_t nArg1);
    ~CCollisionQuery();
    void SetFilter(int32_t nFilterType, int32_t bEnable);
};

class CCollisionMesh {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual int32_t IntersectSegment(const CVector3& vStart, const CVector3& vEnd, CVector3& vHitPos, CCollisionQuery* pQuery, float fScale);
};

class CRenderModel {
public:
    uint32_t m_pad00[0x12];
    CCollisionMesh* m_pCollisionMesh;
};

struct CRayHitInfo {
    uint32_t m_nMask;
    uint32_t m_pad04;
    uint32_t m_pad08;
    int32_t m_bHit;
    uint32_t m_nFaceId;
    CVector3 m_vHitPos;
    uint32_t m_nMaterialId;
};

class CGameEntity {
public:
    uint32_t m_pad04[0x12];
    CRenderModel* m_pModel;

    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48();
    virtual uint32_t GetWalkmeshMask();
    virtual void Slot50();
    virtual uint32_t GetCameraMask();
    virtual uint32_t GetLineOfSightMask();
    virtual void Slot5c(); virtual void Slot60(); virtual void Slot64(); virtual void Slot68();
    virtual void Slot6c(); virtual void Slot70(); virtual void Slot74();
    virtual CVector3 TransformWorldToLocal(const CVector3& vPoint);
    virtual CVector3 TransformLocalToWorld(const CVector3& vPoint);

    int32_t IntersectRay(CVector3 vStart, CVector3 vEnd, CRayHitInfo* pHitInfo);
};

int32_t CGameEntity::IntersectRay(CVector3 vStart, CVector3 vEnd, CRayHitInfo* pHitInfo)
{
    CVector3 vHitPos;
    CCollisionQuery query(0, 0);
    query.m_bFlagA0 = 1;
    query.m_bFlagA1 = 1;
    query.m_bEnableHitData = 1;

    uint32_t mask = pHitInfo->m_nMask;
    if (mask & GetLineOfSightMask())
    {
        query.SetFilter(1, 1);
    }
    mask = pHitInfo->m_nMask;
    if (mask & GetWalkmeshMask())
    {
        query.SetFilter(0, 1);
    }
    mask = pHitInfo->m_nMask;
    if (mask & GetCameraMask())
    {
        query.SetFilter(4, 1);
    }

    if (m_pModel != 0)
    {
        CCollisionMesh* pCollider = m_pModel->m_pCollisionMesh;
        if (pCollider != 0)
        {
            vStart = TransformWorldToLocal(vStart);
            vEnd = TransformWorldToLocal(vEnd);
            vHitPos.x = 0.0f;
            vHitPos.y = 0.0f;
            vHitPos.z = 0.0f;
            if (pCollider->IntersectSegment(vStart, vEnd, vHitPos, &query, 1.0f) > 0)
            {
                pHitInfo->m_bHit = 1;
                pHitInfo->m_vHitPos = TransformLocalToWorld(vHitPos);
                pHitInfo->m_nFaceId = query.m_nFaceId;
                pHitInfo->m_nMaterialId = query.m_nMaterialId;
                return 1;
            }
            CVector3 vEps(0.00070710678f, 0.00070710678f, 0.0f);
            vStart += vEps;
            vEnd += vEps;
            if (pCollider->IntersectSegment(vStart, vEnd, vHitPos, &query, 1.0f) > 0)
            {
                pHitInfo->m_bHit = 1;
                pHitInfo->m_vHitPos = TransformLocalToWorld(vHitPos);
                pHitInfo->m_nFaceId = query.m_nFaceId;
                pHitInfo->m_nMaterialId = query.m_nMaterialId;
                return 1;
            }
        }
    }
    return 0;
}
