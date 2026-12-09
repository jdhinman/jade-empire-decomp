// Function: je_game_004d1850
// Address:  0x004d1850 (719 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:00:32.381Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d1850
/*
 * Notes:
 * Role & Subsystem: Aurora Engine AI action handler (BioWare_GameLogic.cpp, CNWSObject::AIActionMoveAwayFromObject) executing action ID 3 to steer an actor away from a target object while deduplicating queued move-away actions.
 * 
 * Parameters & Key Structures:
 * - this (CNWSObject*): Actor object containing m_oidSelf (+0x08), m_vPosition (+0x44), virtual GetActionQueue() (+0x7c), and virtual GetPersonalSpace() (+0xdc).
 * - pNode (CNWSObjectActionNode*): Action payload storing m_nActionId (+0x00), target m_oidParam0 (+0x34), m_bRun (+0x38), desired flee m_fDistance (+0x3c), m_nRetryCount (+0x40), optional m_nParam4 (+0x44 when m_nParamCount at +0x66 >= 5), and m_nGroupId (+0x64).
 * 
 * Algorithm & Side Effects:
 * 1. Fails immediately (g_nActionStatusFailed) if HasCondition(9) or HasCondition(8) is active, or if oidThreat cannot be resolved via CGameObjectArray::GetGameObject.
 * 2. Reads threat position via inlined CGameObject::GetPosition() (asserting on null GetPositionalData() at +0x74) and threat area via GetArea().
 * 3. Iterates GetActionQueue()->m_lActions (+0x14), removing any duplicate action-3 groups targeting the same oidThreat and restarting the scan after each removal.
 * 4. If both actors share the same area, distance <= fDistance, and nRetryCount >= 1: decrements nRetryCount, computes a safe flee destination via CArea::ComputeSafeMoveAwayPoint, re-queues action 3 at the front with AddActionToFront, prepends AddMoveToPointActionToFront if the destination differs from m_vPosition, and calls ClearActionGroup(pNode->m_nGroupId). Returns g_nActionStatusComplete.
 * 
 * Codegen Notes:
 * - Reusing a single Vector3 local for vDiff and vDest hits the exact 0x38 stack frame; local nGroupId and oidSelf match MSVC 7.1 scratch register phase across all 244 instructions.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CPositionalData {
    unsigned char m_pad00[0x04];
    Vector3 m_vPosition; // +0x04
};

struct CArea {
    void ComputeSafeMoveAwayPoint(
        Vector3* pOutPoint,
        Vector3 vFrom,
        Vector3 vThreat,
        float fDistance,
        float fPersonalSpace,
        unsigned int oidSelf
    );
};

struct CGameObject {
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1C() = 0;
    virtual void V20() = 0;
    virtual void V24() = 0;
    virtual void V28() = 0;
    virtual void V2C() = 0;
    virtual void V30() = 0;
    virtual void V34() = 0;
    virtual void V38() = 0;
    virtual void V3C() = 0;
    virtual void V40() = 0;
    virtual void V44() = 0;
    virtual void V48() = 0;
    virtual void V4C() = 0;
    virtual void V50() = 0;
    virtual void V54() = 0;
    virtual void V58() = 0;
    virtual void V5C() = 0;
    virtual void V60() = 0;
    virtual void V64() = 0;
    virtual void V68() = 0;
    virtual void V6C() = 0;
    virtual void V70() = 0;
    virtual CPositionalData* GetPositionalData() = 0; // +0x74

    CArea* GetArea();

    __forceinline const Vector3& GetPosition() {
        if (GetPositionalData() == 0) {
            g_pExoBase->m_pDebug->Assert(
                0xe3,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have positional data"
            );
        }
        return GetPositionalData()->m_vPosition;
    }
};

struct CGameObjectArray {
    unsigned char GetGameObject(unsigned int* pOid, CGameObject** ppOutObj);
    unsigned char GetGameObjectById(unsigned int oid, CGameObject** ppOutObj) {
        return GetGameObject(&oid, ppOutObj);
    }
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray; // +0xa0
};

extern CAppManager* g_pApp;
extern unsigned char g_nObjArraySuccess;
extern int g_nActionStatusComplete;
extern int g_nActionStatusFailed;

extern "C" float VectorMagnitude(const Vector3* pVec);
extern "C" int VectorNotEqual(const Vector3* pA, const Vector3* pB);

struct CNWSObjectActionNode {
    int m_nActionId;              // +0x00
    unsigned char m_pad04[0x30];
    unsigned int m_oidParam0;     // +0x34
    int m_bRun;                   // +0x38
    float m_fDistance;            // +0x3c
    int m_nRetryCount;            // +0x40
    int m_nParam4;                // +0x44
    unsigned char m_pad48[0x1c];
    unsigned short m_nGroupId;    // +0x64
    unsigned short m_nParamCount; // +0x66
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CNWSObjectActionNode* m_pObject; // +0x08
};

struct CExoLinkedList {
    CExoLinkedListNode* m_pHead; // +0x00

    CNWSObjectActionNode* GetNext(CExoLinkedListNode** ppNode);
};

struct CActionQueue {
    unsigned char m_pad00[0x14];
    CExoLinkedList m_lActions; // +0x14

    void RemoveActionGroup(unsigned short nGroupId);
};

class CNWSObject {
public:
    unsigned char m_pad04[0x04];
    unsigned int m_oidSelf;       // +0x08
    unsigned char m_pad0c[0x38];
    Vector3 m_vPosition;          // +0x44

    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1C() = 0;
    virtual void V20() = 0;
    virtual void V24() = 0;
    virtual void V28() = 0;
    virtual void V2C() = 0;
    virtual void V30() = 0;
    virtual void V34() = 0;
    virtual void V38() = 0;
    virtual void V3C() = 0;
    virtual void V40() = 0;
    virtual void V44() = 0;
    virtual void V48() = 0;
    virtual void V4C() = 0;
    virtual void V50() = 0;
    virtual void V54() = 0;
    virtual void V58() = 0;
    virtual void V5C() = 0;
    virtual void V60() = 0;
    virtual void V64() = 0;
    virtual void V68() = 0;
    virtual void V6C() = 0;
    virtual void V70() = 0;
    virtual void V74() = 0;
    virtual void V78() = 0;
    virtual CActionQueue* GetActionQueue() = 0; // +0x7c
    virtual void V80() = 0;
    virtual void V84() = 0;
    virtual void V88() = 0;
    virtual void V8C() = 0;
    virtual void V90() = 0;
    virtual void V94() = 0;
    virtual void V98() = 0;
    virtual void V9C() = 0;
    virtual void VA0() = 0;
    virtual void VA4() = 0;
    virtual void VA8() = 0;
    virtual void VAC() = 0;
    virtual void VB0() = 0;
    virtual void VB4() = 0;
    virtual void VB8() = 0;
    virtual void VBC() = 0;
    virtual void VC0() = 0;
    virtual void VC4() = 0;
    virtual void VC8() = 0;
    virtual void VCC() = 0;
    virtual void VD0() = 0;
    virtual void VD4() = 0;
    virtual void VD8() = 0;
    virtual float GetPersonalSpace() = 0; // +0xdc

    int HasCondition(int nCond);
    CArea* GetArea();
    void AddActionToFront(
        int nActionId, unsigned short nGroupId,
        int t0, void* p0,
        int t1, void* p1,
        int t2, void* p2,
        int t3, void* p3,
        int t4, void* p4,
        int t5, void* p5,
        int t6, void* p6,
        int t7, void* p7,
        int t8, void* p8,
        int t9, void* p9,
        int t10, void* p10,
        int t11, void* p11
    );
    void AddMoveToPointActionToFront(
        unsigned short nGroupId,
        Vector3 vDest,
        unsigned int oidTarget,
        int bRun,
        float fRange,
        float fTimeout,
        int nParam4,
        int nParam5
    );
    void ClearActionGroup(unsigned short nGroupId);

    int AIActionMoveAwayFromObject(CNWSObjectActionNode* pNode);
};

int CNWSObject::AIActionMoveAwayFromObject(CNWSObjectActionNode* pNode) {
    if (HasCondition(9) != 0) {
        return g_nActionStatusFailed;
    }
    if (HasCondition(8) != 0) {
        return g_nActionStatusFailed;
    }

    unsigned int oidThreat = pNode->m_oidParam0;
    int bRun = pNode->m_bRun;
    float fDistance = pNode->m_fDistance;
    int nRetryCount = pNode->m_nRetryCount;
    int nParam4 = -1;
    if (pNode->m_nParamCount >= 5) {
        nParam4 = pNode->m_nParam4;
    }

    CGameObject* pThreat;
    if (g_pApp->m_pObjectArray->GetGameObjectById(oidThreat, &pThreat) == g_nObjArraySuccess) {

    Vector3 vThreatPos = pThreat->GetPosition();
    CArea* pThreatArea = pThreat->GetArea();

    int bRemoved;
    do {
        bRemoved = 0;
        CExoLinkedList* pList = &GetActionQueue()->m_lActions;
        if (pList != 0) {
            CExoLinkedListNode* pHead = pList->m_pHead;
            CNWSObjectActionNode* pCur;
            if (pHead == 0) {
                pCur = 0;
            } else {
                pCur = pHead->m_pObject;
            }
            CExoLinkedListNode* pIter = pHead;
            while (pCur != 0 && !bRemoved) {
                if (pCur->m_nActionId == 3) {
                    if (pCur->m_oidParam0 == oidThreat) {
                        unsigned short nGroupId = pCur->m_nGroupId;
                        GetActionQueue()->RemoveActionGroup(nGroupId);
                        bRemoved = 1;
                    } else {
                        pCur = pList->GetNext(&pIter);
                    }
                } else {
                    pCur = pList->GetNext(&pIter);
                }
            }
        }
    } while (bRemoved == 1);

    if (pThreatArea == GetArea()) {
        const Vector3& vMyPos = m_vPosition;
        Vector3 vDest;
        vDest.x = vMyPos.x - vThreatPos.x;
        vDest.y = vMyPos.y - vThreatPos.y;
        vDest.z = vMyPos.z - vThreatPos.z;
        if (VectorMagnitude(&vDest) <= fDistance) {
            if (nRetryCount >= 1) {
                nRetryCount -= 1;
                unsigned int oidSelf = m_oidSelf;
                pThreatArea->ComputeSafeMoveAwayPoint(
                    &vDest,
                    vMyPos,
                    vThreatPos,
                    fDistance,
                    GetPersonalSpace(),
                    oidSelf
                );

                AddActionToFront(
                    3, pNode->m_nGroupId,
                    3, &oidThreat,
                    1, &bRun,
                    2, &fDistance,
                    1, &nRetryCount,
                    1, &nParam4,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0,
                    0, 0
                );

                if (VectorNotEqual(&vDest, &vMyPos) != 0) {
                    AddMoveToPointActionToFront(
                        pNode->m_nGroupId,
                        vDest,
                        0xffffffff,
                        bRun,
                        0.0f,
                        0.0f,
                        nParam4,
                        -1
                    );
                }

                ClearActionGroup(pNode->m_nGroupId);
            }
        }
    }

    return g_nActionStatusComplete;
    }
    return g_nActionStatusFailed;
}
