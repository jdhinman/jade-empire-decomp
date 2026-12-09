// Function: je_crt_004b1bb0
// Address:  0x004b1bb0 (1030 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:38:02.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b1bb0
/*
 * Notes:
 * CArea::PushCreaturesFromSegment (0x004b1bb0) iterates over all active-area creatures in the BioWare Aurora navigation/collision subsystem and pushes aside any living, movable creature whose position falls within a clearance radius of a horizontal movement segment [pvStart, pvEnd].
 * 
 * Parameters & Key Offsets:
 * - this (CArea*, ecx -> ebp): Area walkmesh/pathing controller providing FindValidPosition (0x411860).
 * - pIgnoreCreature (CCreature*, [esp+0xd8]): Creature excluded from displacement (typically the moving actor).
 * - pvStart (CVector*, [esp+0xdc]) / pvEnd (CVector*, [esp+0xe0]): Segment endpoints; pvEnd->z is flattened to pvStart->z before distance evaluation.
 * - fRadius (float, [esp+0xe4]): Base clearance radius; first tested at 1.5x scale (0x6e3280) and retried at 1.0x if walkmesh placement fails.
 * - CAppManager +0xa0 (CModuleManager*): +0x11c holds CObjectID m_oidActiveArea (decoded via masks 0x6e8350..0x6e836c); +0x1ec holds unsigned int m_uBlockCount (early returns 0 if > 0).
 * - CCreature offsets & vtable: +0x44 CVector m_vPosition, +0x400 walkmesh data block, +0x588 movement-lock flag; vtable +0x7c GetActionQueue(), +0x94 IsAlive(), +0xdc GetPersonalSpace().
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs returning 0 if m_uBlockCount > 0.
 * 2. Iterates creatures (object type 2) via GetFirstObjectInArea (0x461200) and GetNextObjectInArea (0x460410), skipping pIgnoreCreature, dead creatures, creatures with m_nField588 != 0, and creatures whose current action (0x4d95a0) is 5, 0x1a, or 0xe.
 * 3. Computes squared distance and closest point via PointToSegmentDistanceSq (0x5d5260). If distSq <= (personalSpace + 1.5*fRadius)^2, builds a normalized push vector scaled by combinedRadius, initializes a 0x6c-byte CWalkMeshQuery (0x40f6e0, m_nField60 = 0), and tests FindValidPosition (0x411860). On failure, retries with (personalSpace + fRadius) after CWalkMeshQuery::Reset (0x40ed70).
 * 4. On either valid placement, issues CCreature::MoveToPosition (0x4d1090) with vResultPos and returns 1.
 * 
 * Compiler Codegen Notes:
 * Representing CWalkMeshQuery's 0x60-byte prefix as int[0x18] rather than unsigned char[0x60] avoids MSVC 7.1 /GS stack-cookie insertion, matching the exact 0xc4 frame. Passing g_pAppManager->m_pModMgr->m_oidActiveArea.GetAreaIndex() consistently in both GetFirst/GetNext calls prevents CSE hoisting of m_pModMgr across the m_uBlockCount check.
 */

typedef int BOOL;

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();
    void Scale(float fScale);
};

inline CVector operator-(const CVector& a, const CVector& b)
{
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" float __cdecl PointToSegmentDistanceSq(const CVector* pvPoint, const CVector* pvStart, const CVector* pvEnd, CVector* pvClosest);

extern unsigned int g_uObjIDFlagMask;
extern unsigned int g_uObjIDSmallMask;
extern unsigned int g_uObjIDSmallShift;
extern unsigned int g_uObjIDLargeMask;
extern unsigned int g_uObjIDLargeShift;

struct CObjectID {
    unsigned int m_uID;

    unsigned int GetAreaIndex() const
    {
        if ((m_uID & g_uObjIDFlagMask) != 0) {
            return (m_uID & g_uObjIDLargeMask) >> g_uObjIDLargeShift;
        }
        return (m_uID & g_uObjIDSmallMask) >> g_uObjIDSmallShift;
    }
};

struct CWalkMeshQuery {
    int m_nFields[0x18];
    int m_nField60; // +0x60
    int m_nField64; // +0x64
    int m_nField68; // +0x68

    CWalkMeshQuery();
    void Reset();
};

struct CActionQueue {
    int GetCurrentActionType();
};

class CCreature {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CActionQueue* GetActionQueue(); // +0x7c
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual BOOL IsAlive(); // +0x94
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual float GetPersonalSpace(); // +0xdc

    unsigned char m_pad04[0x40];
    CVector m_vPosition; // +0x44
    unsigned char m_pad50[0x3b0];
    unsigned char m_field400[0x188]; // +0x400
    int m_nField588; // +0x588

    void MoveToPosition(int nFlags, CVector vPos, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7, int nArg8);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* AsCreature(); // +0x18
};

struct CModuleManager {
    unsigned char m_pad00[0x11c];
    CObjectID m_oidActiveArea; // +0x11c
    unsigned char m_pad120[0xcc];
    unsigned int m_uBlockCount; // +0x1ec

    CGameObject* GetFirstObjectInArea(unsigned int uAreaIdx, int nType, int* pnIter);
    CGameObject* GetNextObjectInArea(unsigned int uAreaIdx, int nType, int* pnIter);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CModuleManager* m_pModMgr; // +0xa0
};

extern CAppManager* g_pAppManager;

class CArea {
public:
    BOOL FindValidPosition(
        CVector vStart,
        CVector vOffset,
        float fRadius,
        void* pCreatureData,
        int nArg5,
        CVector* pvOutPos,
        CWalkMeshQuery* pQuery,
        BOOL bArg8,
        BOOL bArg9,
        BOOL bArg10
    );

    BOOL PushCreaturesFromSegment(CCreature* pIgnoreCreature, CVector* pvStart, CVector* pvEnd, float fRadius);
};

BOOL CArea::PushCreaturesFromSegment(CCreature* pIgnoreCreature, CVector* pvStart, CVector* pvEnd, float fRadius)
{
    CVector vClosestPt;
    CVector vCreaturePos;
    CVector vPushDir;
    CVector vResultPos;

    if (g_pAppManager->m_pModMgr->m_uBlockCount > 0) {
        return 0;
    }

    CModuleManager* pModMgr = g_pAppManager->m_pModMgr;
    int nIter;
    CGameObject* pObj = pModMgr->GetFirstObjectInArea(g_pAppManager->m_pModMgr->m_oidActiveArea.GetAreaIndex(), 2, &nIter);
    if (pObj != 0) {
        CCreature* pCreature = pObj->AsCreature();
        while (pCreature != 0) {
            if (pCreature != pIgnoreCreature &&
                pCreature->IsAlive() &&
                pCreature->m_nField588 == 0)
            {
                int nAction = pCreature->GetActionQueue()->GetCurrentActionType();
                if (nAction != 5 && nAction != 0x1a && nAction != 0xe) {
                    vCreaturePos = pCreature->m_vPosition;
                    pvEnd->z = pvStart->z;
                    float fDistSq = PointToSegmentDistanceSq(&vCreaturePos, pvStart, pvEnd, &vClosestPt);
                    float fCombinedRadius = pCreature->GetPersonalSpace() + fRadius * 1.5f;
                    if (fCombinedRadius * fCombinedRadius >= fDistSq) {
                        vPushDir = vCreaturePos - vClosestPt;
                        vPushDir.Normalize();
                        vPushDir.Scale(fCombinedRadius);

                        CWalkMeshQuery query;
                        query.m_nField60 = 0;
                        if (FindValidPosition(vCreaturePos, vPushDir, pCreature->GetPersonalSpace(), pCreature->m_field400, 0, &vResultPos, &query, 1, 1, 1)) {
                            pCreature->MoveToPosition(0xffff, vResultPos, -1, 0, 0, 0, -1, -1);
                        } else {
                            fCombinedRadius = pCreature->GetPersonalSpace() + fRadius;
                            if (fCombinedRadius * fCombinedRadius >= fDistSq) {
                                vPushDir = vCreaturePos - vClosestPt;
                                vPushDir.Normalize();
                                vPushDir.Scale(fCombinedRadius);

                                query.Reset();
                                query.m_nField60 = 0;
                                if (FindValidPosition(vCreaturePos, vPushDir, pCreature->GetPersonalSpace(), pCreature->m_field400, 0, &vResultPos, &query, 1, 1, 1)) {
                                    pCreature->MoveToPosition(0xffff, vResultPos, -1, 0, 0, 0, -1, -1);
                                }
                            }
                        }
                    }
                }
            }

            pObj = pModMgr->GetNextObjectInArea(g_pAppManager->m_pModMgr->m_oidActiveArea.GetAreaIndex(), 2, &nIter);
            if (pObj == 0) {
                break;
            }
            pCreature = pObj->AsCreature();
        }
    }

    return 1;
}
