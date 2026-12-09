// Function: je_game_004d1b20
// Address:  0x004d1b20 (927 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:26:56.199Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d1b20
/*
 * Notes:
 * CNWSCreature::AIActionFollow (0x004d1b20, 927 bytes, __thiscall) executes the Aurora AI action handler for following or approaching a target game object, managing range checks, line-of-sight verification, retry exhaustion, and sub-action queuing.
 * 
 * Parameters and key layout:
 * - pNode (CNWSObjectActionNode*): action queue node providing up to 8 packed parameters at +0x34..+0x53 (oidTarget, bRun, fMinRange, fMaxRange, nParam4, optional bParam5 [default 0], optional nRetries [default 5], optional nTimeout [default -1]), group action ID at +0x64 (uint16_t), and parameter count at +0x66 (uint16_t).
 * - Returns g_nActionComplete (3) on termination/failure or g_nActionInProgress (2) when continuing.
 * 
 * Algorithm and side effects:
 * 1. Returns g_nActionComplete immediately if the creature has blocking state flags 9 or 8 (HasStateFlag).
 * 2. Unpacks all 8 action parameters with defaults for optional indices 5..7 when m_nNumParameters < 6/7/8, then resolves oidTarget via g_pAppManager->m_pWorld->GetObjectById into pTargetObj; returns g_nActionComplete if lookup fails or returns null.
 * 3. Calls GetApproachPoint(oidTarget, &vApproachPos, &fApproachDist) and validates both target and self areas; computes bDiffArea and bInRange = IsInRange(oidTarget, fMaxRange - fApproachDist, bParam5, 0).
 * 4. For object type 2 targets ((m_nObjectId & g_nObjectTypeMask) >> g_nObjectTypeShift == 2), aborts if fMinRange < 0.5f or fMaxRange < 0.5f, then raycasts LineOfSight from self+1.0z to target+1.0z; if obstructed, clears bHasLOS and halves both range thresholds.
 * 5. If in the same area, in range, and with LOS, returns g_nActionInProgress. Otherwise decrements nRetries; upon exhaustion (<= 0), notifies GetAI()->OnFollowFailed(groupId) and returns g_nActionComplete.
 * 6. If not a player or combat is active (m_pWorld->m_nCombatActiveCount > 0), re-pushes action 8 via AddActionToFront with updated parameters, queues AddMoveToPointAction toward vApproachPos, and calls FinalizeGroupAction.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) inlines CWorldManager::GetObjectById(uint32_t, CNWSObject**) so the oid copy reuses the dead pNode stack slot at [esp+0x6c] inside a 0x58-byte frame, and emits x87 fcomp 0.5f / test ah,0x5 / jnp for the float < 0.5f checks.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

extern uint32_t g_nActionInProgress;    // 0x6f15cc (= 2)
extern uint32_t g_nActionComplete;      // 0x6f15d0 (= 3)
extern uint8_t g_nObjectLookupOk;       // 0x6e8470
extern uint32_t g_nObjectTypeMask;      // 0x6e8338
extern uint32_t g_nObjectTypeShift;     // 0x6e833c

struct CNWSArea {
    int LineOfSight(CVector* pStart, CVector* pEnd, CVector* pHit);
};

struct CNWSBaseObject {
    const CVector& GetPosition();
};

struct CNWSObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual CNWSBaseObject* GetBaseObject() = 0; // +0x18

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectId;                        // +0x08

    CNWSArea* GetArea();
};

struct CCreatureAI {
    void OnFollowFailed(uint16_t nGroupId);
};

struct CNWSObjectActionNode {
    uint8_t m_pad00[0x34];
    uint32_t m_pParameter[8];                    // +0x34..+0x53
    uint8_t m_pad54[0x10];
    uint16_t m_nGroupActionId;                   // +0x64
    uint16_t m_nNumParameters;                   // +0x66
};

struct CWorldManager {
    uint8_t m_pad00[0x1EC];
    uint32_t m_nCombatActiveCount;               // +0x1EC

    uint8_t GetObjectByIdImpl(uint32_t* pOid, CNWSObject** ppOutObj);
    __forceinline uint8_t GetObjectById(uint32_t oid, CNWSObject** ppOutObj) {
        return GetObjectByIdImpl(&oid, ppOutObj);
    }
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CWorldManager* m_pWorld;                     // +0xA0
};

extern CAppManager* g_pAppManager;

struct CNWSCreature {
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
    virtual int IsPlayer() = 0;                  // +0x28
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CCreatureAI* GetAI() = 0;            // +0x7C

    int HasStateFlag(int nFlag);
    void GetApproachPoint(uint32_t oidTarget, CVector* pOutPos, float* pOutDist);
    CNWSArea* GetArea();
    int IsInRange(uint32_t oidTarget, float fDist, int bParam5, int nZero);
    const CVector& GetPosition();
    void AddActionToFront(
        int nActionId, uint16_t nGroupId,
        int nType0, void* pArg0,
        int nType1, void* pArg1,
        int nType2, void* pArg2,
        int nType3, void* pArg3,
        int nType4, void* pArg4,
        int nType5, void* pArg5,
        int nType6, void* pArg6,
        int nType7, void* pArg7,
        int nType8, void* pArg8,
        int nType9, void* pArg9,
        int nType10, void* pArg10,
        int nType11, void* pArg11);
    void AddMoveToPointAction(uint16_t nGroupId, CVector vPos, uint32_t oidTarget, int bRun, float fRange, int nZero, int nTimeout, int nNeg1);
    void FinalizeGroupAction(uint16_t nGroupId);

    uint32_t AIActionFollow(CNWSObjectActionNode* pNode);
};

uint32_t CNWSCreature::AIActionFollow(CNWSObjectActionNode* pNode) {
    if (HasStateFlag(9) || HasStateFlag(8)) {
        return g_nActionComplete;
    }

    uint32_t oidTarget = pNode->m_pParameter[0];
    int bRun = (int)pNode->m_pParameter[1];
    float fMinRange = *(float*)&pNode->m_pParameter[2];
    float fMaxRange = *(float*)&pNode->m_pParameter[3];
    int nParam4 = (int)pNode->m_pParameter[4];
    int bParam5 = 0;
    if (pNode->m_nNumParameters >= 6) {
        bParam5 = (int)pNode->m_pParameter[5];
    }
    int nRetries = 5;
    if (pNode->m_nNumParameters >= 7) {
        nRetries = (int)pNode->m_pParameter[6];
    }
    int nTimeout = -1;
    if (pNode->m_nNumParameters >= 8) {
        nTimeout = (int)pNode->m_pParameter[7];
    }

    CVector vApproachPos;
    CNWSObject* pTargetObj;
    if (g_pAppManager->m_pWorld->GetObjectById(oidTarget, &pTargetObj) != g_nObjectLookupOk || !pTargetObj) {
        return g_nActionComplete;
    }

    float fApproachDist;
    GetApproachPoint(oidTarget, &vApproachPos, &fApproachDist);

    CNWSArea* pTargetArea = pTargetObj->GetArea();
    if (!pTargetArea || !GetArea()) {
        return g_nActionComplete;
    }

    int bDiffArea = (pTargetArea != GetArea());
    int bHasLOS = 1;
    int bInRange = IsInRange(oidTarget, fMaxRange - fApproachDist, bParam5, 0);

    if (((pTargetObj->m_nObjectId & g_nObjectTypeMask) >> g_nObjectTypeShift) == 2) {
        if (fMinRange < 0.5f || fMaxRange < 0.5f) {
            return g_nActionComplete;
        }
        CVector vStart;
        CVector vEnd;
        CVector vHit;
        vStart = GetPosition();
        vStart.z += 1.0f;
        vEnd = pTargetObj->GetBaseObject()->GetPosition();
        vEnd.z += 1.0f;
        if (!GetArea()->LineOfSight(&vStart, &vEnd, &vHit)) {
            bHasLOS = 0;
            fMinRange *= 0.5f;
            fMaxRange *= 0.5f;
        }
    }

    if (!bDiffArea && bInRange && bHasLOS) {
        return g_nActionInProgress;
    }

    if (nRetries-- <= 0) {
        GetAI()->OnFollowFailed(pNode->m_nGroupActionId);
        return g_nActionComplete;
    }

    if (!IsPlayer() || (IsPlayer() && g_pAppManager->m_pWorld->m_nCombatActiveCount > 0)) {
        AddActionToFront(
            8, pNode->m_nGroupActionId,
            3, &oidTarget,
            1, &bRun,
            2, &fMinRange,
            2, &fMaxRange,
            1, &nParam4,
            1, &bParam5,
            1, &nRetries,
            1, &nTimeout,
            0, 0,
            0, 0,
            0, 0,
            0, 0);
        AddMoveToPointAction(pNode->m_nGroupActionId, vApproachPos, oidTarget, bRun, fMinRange, 0, nTimeout, -1);
        FinalizeGroupAction(pNode->m_nGroupActionId);
    }

    return g_nActionInProgress;
}
