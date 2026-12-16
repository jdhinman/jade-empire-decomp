// Function: je_ai_004dae40
// Address:  0x004dae40 (1305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:30:00.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004dae40
/*
 * Notes:
 * CGameObject_AI::AIActionInteractObject (VA 0x004DAE40, 1305 bytes, AI_Pathing_WalkMesh.cpp; called from AI action dispatcher je_ai_004df450) executes an interact-object AI action node for a game object.
 * 
 * Calling Convention & ABI:
 * - MSVC __thiscall (`this` in ECX = CNWSActionController / CGameObject_AI*, 1 stack arg `pActionNode` cleaned via `ret 0x4`).
 * - Returns uint32_t action status code in EAX: 3 on invalid parameter count (< 2), 2 on completion/re-queue.
 * - Local stack frame is 0x3C bytes with an MSVC 7.1 /EHsc SEH record (`fs:0x0`) guarding the local 12-byte CExoStringFull `sAnimName` plus temporary heap allocations (`operator new` at je_crt_006b27aa) inside inlined AddActionToFront expansions. Uses x87 FPU for distance check (> 5.0f).
 * 
 * Struct Layouts & Callees:
 * - CNWSActionController / CGameObject_AI: +0x00 m_pOwner (CGameObject*), +0x14 m_lQueuedActions (CExoLinkedList: +0x00 m_pHead, +0x04 m_pTail, +0x08 m_nCount), +0x20 m_nNextGroupId (uint16_t), +0x22 m_nCurrentGroupId (uint16_t), +0xA8 m_bAllowActions (int32_t).
 * - CAIActionNode (CNWSObjectActionNode): +0x00 m_nActionId, +0x04 m_nParamType[12], +0x34 m_pParameter[12], +0x64 m_nGroupActionId (uint16_t), +0x66 m_nNumParameters (uint16_t), +0x68 m_bInterruptable.
 * - CGameObject virtuals: vtable +0x18 GetArea(), +0x28 IsPlayerControlled(), +0x78 GetAnimBase()/GetAnimController().
 * - Global g_pAppManager: +0x08 m_pLogger (passed to je_render_005a1a50 LogError), +0xA0 m_pWorld (CWorldManager: +0x1EC m_nAutoMoveCount, GetGameObject).
 * 
 * Behavior & Edge Cases:
 * - If m_nNumParameters < 2, logs an error and returns 3.
 * - Copies parameter 0 (`sAnimName`) and parameter 1 (`oidTarget`). If owner has an area and is not in range (`IsInRange` == 0), and either not player-controlled or world `m_nAutoMoveCount > 0`, queries target position/range, sets `bRun = 1` when `VectorLength(*GetPosition() - vTargetPos) > 5.0f`, prepends three actions (0x12 interact, 0x1B orient, 0x08 move) via inlined `AddActionToFront` (skipping silently if `m_bAllowActions != 1`), and calls `QueueMoveToTarget` (je_game_004d1090).
 * - Otherwise looks up `pTarget` via `GetWorld()->GetGameObject(&oidLookup)`; if non-null, resolves the `uint16_t` animation ID from `&sAnimName` and triggers both owner and target animation controllers.
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * - In Jade Empire's animation subsystem (matching `CAnimBase::SetAnimation(unsigned short, ...)`), animation IDs are `uint16_t` (`unsigned short`). Typing `ResolveActionAnim` and `nAnimId` as `uint16_t` (passed as `uint16_t` to `TriggerSelf`/`TriggerTarget`) breaks the MSVC 7.1 list-scheduler tie at insn 365/366 so `mov ebx, 0x1; push ebx; mov edi, eax; push edi` is emitted in exact binary order, achieving a 100% (391/391) exact match.
 */

#include "je_common.h"

struct CExoStringFull {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocationTag;

    CExoStringFull();
    ~CExoStringFull();
    CExoStringFull& operator=(const CExoStringFull& other);
};

struct CNWSObjectActionNode {
    uint32_t m_nActionId;
    uint32_t m_nParamType[12];
    void* m_pParameter[12];
    uint16_t m_nGroupActionId;
    uint16_t m_nNumParameters;
    int32_t m_bInterruptable;

    CNWSObjectActionNode() throw();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CNWSObjectActionNode* m_pObject;
};

struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    uint32_t m_nCount;

    void AddHead(CNWSObjectActionNode* pNode);
    CNWSObjectActionNode* GetNext(CExoLinkedListNode*& pPos);
    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    CNWSObjectActionNode* GetHead() {
        return (m_pHead != 0) ? m_pHead->m_pObject : 0;
    }
};

struct CAnimController {
    void TriggerSelf(uint16_t nAnimId, int32_t bFlag);
    void TriggerTarget(uint16_t nAnimId, int32_t bFlag, int32_t nExtra);
};

struct CPathingArea {
    int32_t IsInRange(uint32_t oidTarget, int32_t a2, int32_t a3, int32_t a4);
    void GetTargetPosition(uint32_t oidTarget, Vector3* pOutPos, float* pOutRange);
    void QueueMoveToTarget(uint16_t nGroupId, Vector3 vTargetPos, uint32_t oidTarget, int32_t bRun, float fRange, int32_t a6, int32_t a7, int32_t a8);
};

struct CGameObject {
    virtual void VFunc0();  virtual void VFunc1();  virtual void VFunc2();  virtual void VFunc3();
    virtual void VFunc4();  virtual void VFunc5();
    virtual CPathingArea* GetArea();
    virtual void VFunc7();  virtual void VFunc8();  virtual void VFunc9();
    virtual int32_t IsPlayerControlled();
    virtual void VFunc11(); virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14();
    virtual void VFunc15(); virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18();
    virtual void VFunc19(); virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22();
    virtual void VFunc23(); virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26();
    virtual void VFunc27(); virtual void VFunc28(); virtual void VFunc29();
    virtual CAnimController* GetAnimController();

    Vector3* GetPosition();
};

struct CWorldManager {
    uint8_t m_padBase[0x1ec];
    uint32_t m_nAutoMoveCount;

    CGameObject* GetGameObject(uint32_t* pObjectId);
};

struct CAppManager {
    uint32_t m_nPad0;
    uint32_t m_nPad1;
    void* m_pLogger;
    uint8_t m_padMid[0x94];
    CWorldManager* m_pWorld;
    CWorldManager* GetWorld() { return m_pWorld; }
};

extern CAppManager* g_pAppManager;
extern const char g_szActionError[];

extern "C" void LogError(void* pLogger, const char* szMsg);
extern "C" float VectorLength(const Vector3& vVec);
extern "C" uint16_t ResolveActionAnim(const CExoStringFull* pStr);

struct Vec3 : Vector3 {
    Vec3() {}
    Vec3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

static inline Vec3 operator-(const Vector3& a, const Vector3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CNWSActionController {
    CGameObject* m_pOwner;
    uint8_t m_padOwner[0x10];
    CExoLinkedList m_lQueuedActions;
    uint16_t m_nNextGroupId;
    uint16_t m_nCurrentGroupId;
    uint8_t m_padGroup[0x84];
    int32_t m_bAllowActions;

    __forceinline void AddActionNodeParameter(CNWSObjectActionNode* pNode, uint32_t nIndex, uint32_t nType, void* pValue) {
        pNode->m_nNumParameters = (uint16_t)(nIndex + 1);
        pNode->m_nParamType[nIndex] = nType;
        if (nType == 4) {
            CExoStringFull* pStr = new CExoStringFull();
            pNode->m_pParameter[nIndex] = pStr;
            *pStr = *(CExoStringFull*)pValue;
        } else {
            pNode->m_pParameter[nIndex] = *(void**)pValue;
        }
    }

    __forceinline void AddActionToFront(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t nType0 = 0, void* pVal0 = 0,
        uint32_t nType1 = 0, void* pVal1 = 0,
        uint32_t nType2 = 0, void* pVal2 = 0,
        uint32_t nType3 = 0, void* pVal3 = 0,
        uint32_t nType4 = 0, void* pVal4 = 0,
        int32_t bInterruptable = 1
    ) {
        if (m_bAllowActions != 1) {
            return;
        }
        CNWSObjectActionNode* pNode = new CNWSObjectActionNode();
        pNode->m_nActionId = nActionId;
        pNode->m_bInterruptable = bInterruptable;
        if (nGroupId == 0xFFFF) {
            uint16_t nPrev = m_nNextGroupId;
            m_nNextGroupId = (uint16_t)(nPrev + 1);
            if (m_nNextGroupId == 0xFFFF) {
                m_nNextGroupId = 0;
            }
            m_nCurrentGroupId = nPrev;
            pNode->m_nGroupActionId = nPrev;
        } else if (nGroupId == 0xFFFE) {
            uint16_t nCur = m_nCurrentGroupId;
            pNode->m_nGroupActionId = nCur;
        } else {
            pNode->m_nGroupActionId = nGroupId;
        }
        if (nType0) AddActionNodeParameter(pNode, 0, nType0, pVal0);
        if (nType1) AddActionNodeParameter(pNode, 1, nType1, pVal1);
        if (nType2) AddActionNodeParameter(pNode, 2, nType2, pVal2);
        if (nType3) AddActionNodeParameter(pNode, 3, nType3, pVal3);
        if (nType4) AddActionNodeParameter(pNode, 4, nType4, pVal4);

        m_lQueuedActions.AddHead(pNode);
        {
            CExoLinkedListNode* pIter = m_lQueuedActions.GetHeadPos();
            CNWSObjectActionNode* pCur = m_lQueuedActions.GetHead();
            while (pCur != 0) {
                pCur = m_lQueuedActions.GetNext(pIter);
            }
        }
    }

    uint32_t ExecuteActionInteract(CNWSObjectActionNode* pActionNode);
};

uint32_t CNWSActionController::ExecuteActionInteract(CNWSObjectActionNode* pActionNode)
{
    CExoStringFull sAnimName;
    if (pActionNode->m_nNumParameters < 2) {
        void* pLog = g_pAppManager->m_pLogger;
        LogError(pLog, g_szActionError);
        return 3;
    }

    sAnimName = *(CExoStringFull*)pActionNode->m_pParameter[0];
    uint32_t oidTarget = (uint32_t)pActionNode->m_pParameter[1];

    if (m_pOwner->GetArea() != 0 && !m_pOwner->GetArea()->IsInRange(oidTarget, 0, 0, 0)) {
        if (!m_pOwner->IsPlayerControlled() || (m_pOwner->IsPlayerControlled() && g_pAppManager->GetWorld()->m_nAutoMoveCount > 0)) {
            float fRange;
            int32_t bRun = 0;
            int32_t bOrientFlag;
            int32_t bMoveFlag;
            Vector3 vTargetPos;
            vTargetPos.x = 0.0f;
            vTargetPos.y = 0.0f;
            vTargetPos.z = 0.0f;
            bMoveFlag = 1;
            bOrientFlag = 1;

            m_pOwner->GetArea()->GetTargetPosition(oidTarget, &vTargetPos, &fRange);

            if (VectorLength((*m_pOwner->GetPosition()) - vTargetPos) > 5.0f) {
                bRun = 1;
            }

            AddActionToFront(0x12, pActionNode->m_nGroupActionId, 4, &sAnimName, 3, &oidTarget);
            AddActionToFront(0x1b, pActionNode->m_nGroupActionId, 2, &vTargetPos.x, 2, &vTargetPos.y, 2, &vTargetPos.z, 1, &bOrientFlag);
            AddActionToFront(0x8, pActionNode->m_nGroupActionId, 3, &oidTarget, 1, &bRun, 2, &fRange, 2, &fRange, 1, &bMoveFlag);

            m_pOwner->GetArea()->QueueMoveToTarget(
                pActionNode->m_nGroupActionId, vTargetPos, oidTarget, bRun, fRange, 0, -1, -1
            );
        }
    } else {
        uint32_t oidLookup = oidTarget;
        CGameObject* pTarget = g_pAppManager->GetWorld()->GetGameObject(&oidLookup);
        if (pTarget != 0) {
            uint16_t nAnimId = ResolveActionAnim(&sAnimName);
            m_pOwner->GetAnimController()->TriggerSelf(nAnimId, 1);
            pTarget->GetAnimController()->TriggerTarget(nAnimId, 1, 0);
        }
    }
    return 2;
}
