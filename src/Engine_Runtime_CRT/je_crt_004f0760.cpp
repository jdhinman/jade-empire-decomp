// Function: je_crt_004f0760
// Address:  0x004f0760 (1041 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:24:58.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f0760
/*
 * Notes:
 * CAIActor::UpdateFollowTarget (Engine_Runtime_CRT.cpp, VA 0x004F0760, 1,041 bytes, __thiscall) drives follower/companion movement updates toward queued waypoint nodes.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CAIActor (inherits CNWSCreature). Object/actor ID at +0x08; world position Vector3 at +0x44; combat flag at +0x588; 12 x 0x8C-byte action slots at +0xA34 (active flag table +0x00, sub-index at +0x54, target flag at +0x78); active slot byte at +0x1144; waypoint linked-list head at +0x1148 (node->m_pPosition at +0x08); 64-bit last-update timestamp at +0x1160; combat sub-controller pointer at +0x117C (state flag at +0x50).
 * - Globals: 64-bit world timer at 0x0076C918/0x0076C91C, run-distance threshold (4.0f) at 0x006E2F4C, app master at 0x0076C924 (AI manager at +0xA0, context param at +0x124), and default move context at 0x0075B394.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches slot target via 0x004E8220; validates active slot (!= 0xFF), active flag, non-null target, virtual IsValidTarget (+0x94), obstruction check (0x004EEAE0), and target-flag when target is in combat.
 * 2. Uses a 10-tick / 1.0m threshold when in combat with sub-controller idle, otherwise 30-tick / 2.0m; exits early if update interval has not elapsed or waypoint list is empty.
 * 3. Computes distances from self to head waypoint and target. If target is beyond range and waypoint is closer than target, sets bRun = (fObjDist > 4.0f) and either queues combat move-to-actor (0x004D1090, 8 args including 0-arg virtual GetMoveRange at +0xDC), point-move (0x004D0FC0), or raw MoveToPoint + Follow actions (0x00479BE0), then frees and pops the waypoint. Otherwise queues a Follow action (ID 9). Updates m_nLastUpdateTime.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /G7 with 0x18-byte frame. Scalar float locals reuse stack slots for action args, CAIManager::GetContextParam() aligns scratch coloring at L142, and an outer-else float zero keeps constant 1 in EBX.
 */

#include "je_common.h"

struct CPathVector3 {
    float x, y, z;
};

struct CCombatSubController {
    uint8_t m_pad[0x50];
    uint32_t m_nStateFlag;
};

struct CWaypointNode {
    uint8_t m_pad[0x8];
    CPathVector3* m_pPosition;
};

struct CWaypointList {
    CWaypointNode* m_pHead;
    void RemoveHead();
    CPathVector3* GetHead() const {
        return !m_pHead ? 0 : m_pHead->m_pPosition;
    }
};

struct CAIManager {
    uint8_t m_pad[0x124];
    int32_t m_nContextParam;
    int32_t GetContextParam() const { return m_nContextParam; }
};

struct CAppMaster {
    uint8_t m_pad[0xa0];
    CAIManager* m_pAIManager;
};

struct CActionSlot {
    uint8_t m_aActiveFlags[0x54];
    uint8_t m_nSubIndex;
    uint8_t m_pad1[0x23];
    uint32_t m_bTargetFlag;
    uint8_t m_pad2[0x10];
};

struct CNWSCreature {
    virtual void Vf00();
    virtual void Vf04();
    virtual void Vf08();
    virtual CNWSCreature* GetSubComponent(uint32_t nParam);
    virtual void Vf10();
    virtual void Vf14();
    virtual void Vf18();
    virtual void Vf1C();
    virtual void Vf20();
    virtual void Vf24();
    virtual void Vf28();
    virtual void Vf2C();
    virtual void Vf30();
    virtual void Vf34();
    virtual void Vf38();
    virtual void Vf3C();
    virtual void Vf40();
    virtual void Vf44();
    virtual void Vf48();
    virtual void Vf4C();
    virtual void Vf50();
    virtual void Vf54();
    virtual void Vf58();
    virtual void Vf5C();
    virtual void Vf60();
    virtual void Vf64();
    virtual void Vf68();
    virtual void Vf6C();
    virtual void Vf70();
    virtual void Vf74();
    virtual void Vf78();
    virtual CNWSCreature* GetActionState();
    virtual void Vf80();
    virtual void Vf84();
    virtual void Vf88();
    virtual void Vf8C();
    virtual void Vf90();
    virtual int32_t IsValidTarget();
    virtual void Vf98();
    virtual void Vf9C();
    virtual void VfA0();
    virtual void VfA4();
    virtual void VfA8();
    virtual void VfAC();
    virtual void VfB0();
    virtual void VfB4();
    virtual void VfB8();
    virtual void VfBC();
    virtual void VfC0();
    virtual void VfC4();
    virtual void VfC8();
    virtual CNWSCreature* GetAreaInterface();
    virtual void VfD0();
    virtual void VfD4();
    virtual void VfD8();
    virtual float GetMoveRange();
    virtual void VfE0();
    virtual void VfE4();
    virtual void VfE8();
    virtual void VfEC();
    virtual void VfF0();
    virtual void VfF4();
    virtual void VfF8();
    virtual void VfFC();
    virtual void Vf100();
    virtual void Vf104();
    virtual void Vf108();
    virtual void Vf10C();
    virtual void Vf110();
    virtual void Vf114();
    virtual void Vf118();
    virtual void Vf11C();
    virtual void Vf120();
    virtual void Vf124();
    virtual void Vf128();
    virtual void Vf12C();
    virtual void Vf130();
    virtual void Vf134();
    virtual void Vf138();
    virtual void Vf13C();
    virtual void Vf140();
    virtual void Vf144();
    virtual void Vf148();
    virtual void Vf14C();
    virtual void Vf150();
    virtual void Vf154();
    virtual void Vf158();
    virtual void Vf15C();
    virtual void Vf160();
    virtual void Vf164();
    virtual void Vf168();
    virtual void Vf16C();
    virtual void Vf170();
    virtual bool IsDirectPathAllowed();
    virtual bool CanReachPosition(CPathVector3* pPos, int32_t nContextParam);

    uint8_t m_pad04[0x4];
    int32_t m_nActorId;
    uint8_t m_pad0c[0x38];
    CPathVector3 m_vPosition;
    uint8_t m_pad50[0x538];
    uint32_t m_bInCombat;

    CNWSCreature* GetSlotTarget(uint32_t nSlotIndex);
    int32_t IsTargetObstructed(CNWSCreature* pTarget);
    int32_t IsBusyMoving();
    void ClearPendingActions();
    void AddMoveToActorAction(int32_t nGroupId, CPathVector3 vPos, int32_t nActorId, int32_t bRun, float fDist, float fArg5, int32_t nArg6, int32_t nArg7);
    void AddMoveToPointAction(int32_t nGroupId, CPathVector3 vPos, void* pGlobalCtx, int32_t bRun, int32_t nArg4, float fDist, int32_t nArg6, int32_t nArg7);
    int32_t GetAreaId();
    void AddAction(int32_t nActionId, int32_t nGroupId,
                   int32_t t1, void* p1, int32_t t2, void* p2, int32_t t3, void* p3,
                   int32_t t4, int32_t p4, int32_t t5, void* p5,
                   int32_t z1, int32_t z2, int32_t z3, int32_t z4, int32_t z5, int32_t z6, int32_t z7,
                   int32_t z8, int32_t z9, int32_t z10, int32_t z11, int32_t z12, int32_t z13, int32_t z14);
};

struct CAIActor : CNWSCreature {
    uint8_t m_pad58c[0x4a8];
    CActionSlot m_aSlots[12];
    uint8_t m_pad10c4[0x80];
    uint8_t m_nActiveSlot;
    uint8_t m_pad1145[0x3];
    CWaypointList m_waypointList;
    uint8_t m_pad114c[0x14];
    uint64_t m_nLastUpdateTime;
    uint8_t m_pad1168[0x14];
    CCombatSubController* m_pSubController;

    void UpdateFollowTarget();
};

extern "C" {
    CPathVector3* __cdecl Vec3Subtract(CPathVector3* pOut, const CPathVector3* pA, const CPathVector3* pB);
    float __cdecl Vec3Length(const CPathVector3* pVec);
    void __cdecl FreeWaypointPos(void* pPtr);

    extern uint64_t g_nWorldTimer;
    extern float g_fRunDistThreshold;
    extern CAppMaster* g_pAppMaster;
    extern void* g_pDefaultMoveContext;
}

void CAIActor::UpdateFollowTarget() {
    CNWSCreature* pTarget = GetSlotTarget(m_nActiveSlot);
    uint8_t nSlot = m_nActiveSlot;

    if (nSlot == 0xff) {
        return;
    }

    int32_t nSlotIdx = nSlot;
    if (m_aSlots[nSlotIdx].m_aActiveFlags[m_aSlots[nSlotIdx].m_nSubIndex] == 0) {
        return;
    }

    if (!pTarget) {
        return;
    }

    if (pTarget->IsValidTarget() == 0) {
        return;
    }

    if (IsTargetObstructed(pTarget) != 0) {
        return;
    }

    if (pTarget->m_bInCombat != 0) {
        if (m_aSlots[(int32_t)m_nActiveSlot].m_bTargetFlag == 0) {
            return;
        }
    }

    int32_t nInterval = 30;
    float fRangeThresh = 2.0f;
    if (m_bInCombat != 0 && m_pSubController->m_nStateFlag == 0) {
        nInterval = 10;
        fRangeThresh = 1.0f;
    }

    if ((uint64_t)((int64_t)nInterval + (int64_t)m_nLastUpdateTime) >= g_nWorldTimer) {
        return;
    }

    if (!m_waypointList.m_pHead) {
        return;
    }

    CPathVector3* pWaypointPos = m_waypointList.GetHead();
    CPathVector3 vDiff;
    float fNodeDist = Vec3Length(Vec3Subtract(&vDiff, pWaypointPos, &m_vPosition));
    float fObjDist = Vec3Length(Vec3Subtract(&vDiff, &pTarget->m_vPosition, &m_vPosition));

    if (fObjDist > fRangeThresh && (fNodeDist > fRangeThresh || m_bInCombat != 0)) {
        if (fNodeDist < fObjDist) {
            int32_t bRun = 0;
            if (fObjDist > g_fRunDistThreshold) {
                bRun = 1;
            }

            if (pTarget->GetAreaInterface() &&
                (pTarget->GetAreaInterface()->GetSubComponent(0xff)->IsDirectPathAllowed() ||
                 pTarget->GetAreaInterface()->GetSubComponent(0xff)->CanReachPosition(
                     pWaypointPos, g_pAppMaster->m_pAIManager->GetContextParam()))) {
                if (m_bInCombat != 0 && m_pSubController->m_nStateFlag == 0) {
                    CNWSCreature* pActionState = pTarget->GetActionState();
                    if (pActionState->IsBusyMoving() == 0) {
                        pTarget->ClearPendingActions();
                        int32_t nSelfId = m_nActorId;
                        pTarget->AddMoveToActorAction(
                            0xffff, *pWaypointPos, nSelfId, bRun,
                            pTarget->GetMoveRange(), 2.5f, -1, -1
                        );
                    }
                } else {
                    pTarget->ClearPendingActions();
                    pTarget->AddMoveToPointAction(0xffff, *pWaypointPos, g_pDefaultMoveContext, bRun, 0, 5.0f, -1, -1);
                }
            } else {
                int32_t nZeroA = 0;
                bRun = 0;
                int32_t nOne = 1;
                pTarget->ClearPendingActions();
                int32_t nAreaOffset = GetAreaId() + 8;
                pTarget->AddAction(
                    1, 0xffff, 2, pWaypointPos, 2, &pWaypointPos->y, 2, &pWaypointPos->z,
                    3, nAreaOffset, 1, &nZeroA,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
                );
                pTarget->AddAction(
                    9, 0xffff, 3, &m_nActorId, 1, &bRun, 1, &nOne,
                    0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
                );
            }
        }
        FreeWaypointPos(pWaypointPos);
        m_waypointList.RemoveHead();
    } else {
        float fZero = 0.0f;
        int32_t nOne = 1;
        pTarget->AddAction(
            9, 0xffff, 3, &m_nActorId, 1, &fZero, 1, &nOne,
            0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        );
    }

    m_nLastUpdateTime = g_nWorldTimer;
}
