// Function: je_render_005efc20
// Address:  0x005efc20 (379 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:03:18.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005efc20
/*
 * Notes:
 * CAurCollisionScene::RaycastScene performs a two-stage collision segment intersection against the area walkmesh and scene models. Parameters: implicit this pointer in ecx (CAurCollisionScene*), by-value SVector3 vStart and SVector3 vEnd, optional SVector3* pOutHitPos, and optional SCollisionQuery* pQuery. If pQuery is NULL, it substitutes global g_cDefaultCollisionQuery and resets it via Reset(0, 0). When pQuery->m_bSkipWalkmesh (+0xa4) is zero, it invokes virtual slot 0x44 (IntersectSegment) on m_pWalkmeshCollider (+0x448); on a hit it records m_vHitPoint (+0x60), sets m_nHitType (+0x5c) to 1, copies the hit point into *pOutHitPos if provided, and stores m_pHitWalkmeshNode (+0x98). Next, if pQuery->m_nCancelFlag (+0x0) remains zero, it queries either IntersectDetailedModels or IntersectCoarseModels depending on m_bUseDetailedSweep (+0xa5), passing &vEnd as the hit output buffer. A model hit overwrites m_vHitPoint and *pOutHitPos and sets m_nHitType to 2. Finally, it records the winning model node in m_cHitList (+0x7c) and returns m_nHitType.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct CCollisionHitList {
    int m_nDummy;
    void SetHitNode(void* pHitNode);
};

struct SCollisionQuery {
    int m_nCancelFlag;
    unsigned int m_pad04[22];
    int m_nHitType;
    SVector3 m_vHitPoint;
    unsigned int m_pad6C[4];
    CCollisionHitList m_cHitList;
    unsigned int m_pad80[6];
    void* m_pHitWalkmeshNode;
    unsigned int m_pad9C[2];
    unsigned char m_bSkipWalkmesh;
    unsigned char m_bUseDetailedSweep;

    void Reset(int nFlags, int nFilter);
};

extern SCollisionQuery g_cDefaultCollisionQuery;

struct CWalkmeshCollider {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual int IntersectSegment(SVector3* pStart, SVector3* pEnd, void** ppOutNode, SVector3* pOutHit, SCollisionQuery* pQuery) = 0;
};

struct CAurCollisionScene {
    unsigned int m_pad00[274];
    CWalkmeshCollider* m_pWalkmeshCollider;

    void* IntersectDetailedModels(SVector3 vStart, SVector3 vEnd, SVector3* pOutHit, SCollisionQuery* pQuery);
    void* IntersectCoarseModels(SVector3 vStart, SVector3 vEnd, SVector3* pOutHit, SCollisionQuery* pQuery);
    int RaycastScene(SVector3 vStart, SVector3 vEnd, SVector3* pOutHitPos, SCollisionQuery* pQuery);
};

int CAurCollisionScene::RaycastScene(SVector3 vStart, SVector3 vEnd, SVector3* pOutHitPos, SCollisionQuery* pQuery) {
    if (pQuery == 0) {
        pQuery = &g_cDefaultCollisionQuery;
        pQuery->Reset(0, 0);
    }
    void* pHitModelNode = 0;
    if (pQuery->m_bSkipWalkmesh == 0) {
        SVector3 vWalkHit;
        vWalkHit.x = 0.0f;
        vWalkHit.y = 0.0f;
        vWalkHit.z = 0.0f;
        void* pWalkNode;
        if (m_pWalkmeshCollider->IntersectSegment(&vStart, &vEnd, &pWalkNode, &vWalkHit, pQuery) != 0) {
            pQuery->m_nHitType = 1;
            pQuery->m_vHitPoint = vWalkHit;
            if (pOutHitPos != 0) {
                *pOutHitPos = vWalkHit;
            }
            pQuery->m_pHitWalkmeshNode = pWalkNode;
        }
    }
    if (pQuery->m_nCancelFlag == 0) {
        if (pQuery->m_bUseDetailedSweep != 0) {
            pHitModelNode = IntersectDetailedModels(vStart, vEnd, &vEnd, pQuery);
        } else {
            pHitModelNode = IntersectCoarseModels(vStart, vEnd, &vEnd, pQuery);
        }
        if (pHitModelNode != 0) {
            pQuery->m_nHitType = 2;
            pQuery->m_vHitPoint = vEnd;
            if (pOutHitPos != 0) {
                *pOutHitPos = vEnd;
            }
        }
    }
    pQuery->m_cHitList.SetHitNode(pHitModelNode);
    return pQuery->m_nHitType;
}
