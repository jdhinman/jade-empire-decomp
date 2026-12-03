// Function: je_game_004d3e10
// Address:  0x004d3e10 (1223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:21.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d3e10
/*
 * Notes:
 * Purpose: Implements the creature AI Random Walk action handler (BioWare Aurora/Odyssey-derived AIActionRandomWalk) on Creature::sub_004d3e10. It reads five parameters from ActionNode (origin X/Y/Z floats at +0x34/+0x38/+0x3c, area object ID at +0x40, and integer walk range at +0x44, plus action group ID uint16_t at +0x64), resolves the target AreaObject via g_pAppManager->m_pServer (+0xa0) -> GetGameObjectByPtr and GameObject::AsArea (vtable +0x2c), and clears the current action via Creature::GetActionQueue (vtable +0x7c). If ActionQueue::m_nField04 (+0x04) > -1, it re-queues action 0x19 (RandomWalk) and action 0x0e (Wait, 3.0s, param 0x7fffffff) at the front of the queue, picks a random integer offset in [-nRange, +nRange] for both X and Y using the LCG in g_pRandGen (+0x24: seed = seed * 0x15a4e35 + 1, (seed >> 16) & 0x7fff), queries walkmesh height via AreaObject::ComputeHeight, normalizes the direction from Creature::m_vPosition (+0x44), and checks line-of-sight via ServerExoApp::m_pPathfinder (+0x1e0) -> TestDirectLinePtr using Creature::m_cPathInfo (+0x400) after constructing a 0x6c-byte PathfindingContext. If blocked, the step distance is scaled by 0.75f per iteration until either a clear line is found (queuing AddMoveToPointAction and returning g_nStatusMoving) or distance drops below 0.5f (returning g_nStatusComplete). Edge cases: returns g_nStatusError if the area object is missing or AsArea() is null; returns g_nStatusComplete if AreaObject::m_cWalkMesh (+0x1dc) pointer check is null; when ActionQueue::m_nField04 <= -1, re-queues RandomWalk and a 15.0s Wait instead and returns g_nStatusComplete. ABI/codegen notes: __thiscall with ret 0x4 and 0xbc local frame; MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) assigns matching stack offsets only when nWaitParam is declared separately in the if and else blocks (which also merges their non-overlapping slots at [esp+0x34] and hoists the 0x7fffffff store before jle) and schedules the 3.0f store before nRange when fWaitTime is initialized prior to nRange.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vec3 operator-(const Vec3& o) const {
        return Vec3(x - o.x, y - o.y, z - o.z);
    }
    Vec3 operator+(const Vec3& o) const {
        return Vec3(x + o.x, y + o.y, z + o.z);
    }
    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }
};

extern "C" {
    float VectorLength(const Vec3& v);
    Vec3 VectorNormalize(const Vec3& v);
}

struct WalkMeshSubobject {
    uint32_t pad;
};

struct AreaObject {
    uint32_t pad00[0x1dc / 4];
    WalkMeshSubobject m_cWalkMesh;

    float ComputeHeight(Vec3 pos, int32_t bUseWalkmesh, int32_t bFlag);
    WalkMeshSubobject* GetWalkMesh() { return &m_cWalkMesh; }
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual AreaObject* AsArea();
};

struct PathfindingContext {
    uint32_t m_data[0x6c / 4];
    PathfindingContext();
};

struct Pathfinder {
    int32_t TestDirectLinePtr(const Vec3* start, const Vec3* end, void* creatureData, int32_t bFlag, int32_t nLimit);
};

struct ServerExoApp {
    uint32_t pad00[0x1e0 / 4];
    Pathfinder* m_pPathfinder;

    Pathfinder* GetPathfinder() { return m_pPathfinder; }
    GameObject* GetGameObjectByPtr(uint32_t* pOid);
    GameObject* GetGameObject(uint32_t oid) { return GetGameObjectByPtr(&oid); }
};

struct AppManager {
    uint32_t pad00[0xa0 / 4];
    ServerExoApp* m_pServer;
    ServerExoApp* GetServer() { return m_pServer; }
};

struct RandGenerator {
    uint32_t pad00[0x24 / 4];
    uint32_t m_nSeed;

    int32_t NextInt() {
        uint32_t seed = m_nSeed * 0x15a4e35 + 1;
        m_nSeed = seed;
        return (int32_t)((seed >> 16) & 0x7fff);
    }
};

struct ActionQueue {
    uint32_t m_nField00;
    int32_t m_nField04;

    void ClearCurrent();
    void AddActionToFront(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t t0, void* p0,
        uint32_t t1, void* p1,
        uint32_t t2, void* p2,
        uint32_t t3, void* p3,
        uint32_t t4, void* p4,
        uint32_t t5, void* p5,
        uint32_t t6, void* p6,
        uint32_t t7, void* p7,
        uint32_t t8, void* p8,
        uint32_t t9, void* p9,
        uint32_t t10, void* p10,
        uint32_t t11, void* p11);
};

struct ActionNode {
    uint32_t m_nActionId;
    uint32_t m_nParamTypes[12];
    union {
        float fVal;
        int32_t iVal;
        uint32_t uVal;
    } m_pParams[12];
    uint16_t m_nGroupId;
    uint16_t m_nPad66;
};

extern AppManager* g_pAppManager;
extern RandGenerator* g_pRandGen;
extern uint32_t g_nStatusMoving;
extern uint32_t g_nStatusComplete;
extern uint32_t g_nStatusError;

struct Creature {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual ActionQueue* GetActionQueue();

    uint32_t pad04[0x40 / 4];
    Vec3 m_vPosition;
    uint32_t pad50[0x3b0 / 4];
    uint32_t m_cPathInfo[4];

    void AddMoveToPointAction(uint16_t nGroupId, Vec3 vTarget, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8);

    void QueueActionFront(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t t0 = 0, void* p0 = 0,
        uint32_t t1 = 0, void* p1 = 0,
        uint32_t t2 = 0, void* p2 = 0,
        uint32_t t3 = 0, void* p3 = 0,
        uint32_t t4 = 0, void* p4 = 0,
        uint32_t t5 = 0, void* p5 = 0,
        uint32_t t6 = 0, void* p6 = 0,
        uint32_t t7 = 0, void* p7 = 0,
        uint32_t t8 = 0, void* p8 = 0,
        uint32_t t9 = 0, void* p9 = 0,
        uint32_t t10 = 0, void* p10 = 0,
        uint32_t t11 = 0, void* p11 = 0)
    {
        if (GetActionQueue() != 0) {
            GetActionQueue()->AddActionToFront(
                nActionId, nGroupId,
                t0, p0, t1, p1, t2, p2, t3, p3,
                t4, p4, t5, p5, t6, p6, t7, p7,
                t8, p8, t9, p9, t10, p10, t11, p11);
        }
    }

    uint32_t sub_004d3e10(ActionNode* pNode);
};

uint32_t Creature::sub_004d3e10(ActionNode* pNode) {
    float fWaitTime = 3.0f;
    float fOriginX = pNode->m_pParams[0].fVal;
    float fOriginY = pNode->m_pParams[1].fVal;
    float fOriginZ = pNode->m_pParams[2].fVal;
    uint32_t oidArea = pNode->m_pParams[3].uVal;
    int32_t nRange = pNode->m_pParams[4].iVal;

    GameObject* pObj = g_pAppManager->m_pServer->GetGameObject(oidArea);
    if (pObj == 0 || pObj->AsArea() == 0) {
        return g_nStatusError;
    }

    AreaObject* pArea = pObj->AsArea();
    if (GetActionQueue() != 0) {
        GetActionQueue()->ClearCurrent();
    }

    if (GetActionQueue()->m_nField04 > -1) {
        int32_t nWaitParam = 0x7fffffff;
        QueueActionFront(0x19, pNode->m_nGroupId,
            2, &fOriginX, 2, &fOriginY, 2, &fOriginZ, 3, &oidArea, 1, &nRange);
        QueueActionFront(0x0e, pNode->m_nGroupId,
            2, &fWaitTime, 1, &nWaitParam);

        Vec3 vTarget(fOriginX, fOriginY, 0.0f);
        Vec3 vDir(0.0f, 0.0f, 0.0f);

        vTarget.x += (float)(g_pRandGen->NextInt() % (nRange * 2 + 1) - nRange);
        vTarget.y += (float)(g_pRandGen->NextInt() % (nRange * 2 + 1) - nRange);
        vTarget.z = pArea->ComputeHeight(vTarget, 0, 0);

        vDir = vTarget - m_vPosition;
        float fDist = VectorLength(vDir);
        vDir = VectorNormalize(vDir);

        if (pArea->GetWalkMesh() == 0) {
            return g_nStatusComplete;
        }

        PathfindingContext ctx;
        Pathfinder* pPath = g_pAppManager->m_pServer->m_pPathfinder;
        while (!pPath->TestDirectLinePtr(&m_vPosition, &vTarget, m_cPathInfo, 1, -1)) {
            fDist *= 0.75f;
            if (fDist < 0.5f) {
                return g_nStatusComplete;
            }
            vTarget = vDir * fDist + m_vPosition;
            pPath = g_pAppManager->m_pServer->m_pPathfinder;
        }
        AddMoveToPointAction(pNode->m_nGroupId, vTarget, -1, 0, 0, 0, -1, -1);
        return g_nStatusMoving;
    } else {
        fWaitTime = 15.0f;
        int32_t nWaitParam = 0x7fffffff;
        QueueActionFront(0x19, pNode->m_nGroupId,
            2, &fOriginX, 2, &fOriginY, 2, &fOriginZ, 3, &oidArea, 1, &nRange);
        QueueActionFront(0x0e, pNode->m_nGroupId,
            2, &fWaitTime, 1, &nWaitParam);
        return g_nStatusComplete;
    }
}
