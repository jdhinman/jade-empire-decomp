// Function: je_ai_004dbae0
// Address:  0x004dbae0 (1498 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:00:19.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004dbae0
/*
 * Notes:
 * Subsystem & Role:
 * CNWSObjectAI::AIActionOpenObject (CGameObject_AI::AIActionOpenObject in BioWare's Aurora AI action subsystem) executes queued AI action 10 (Open Object) for an actor attempting to open a target placeable or door object.
 * 
 * Parameters & Key Offsets:
 * - this (CNWSObjectAI*): +0x00 m_pObject (CGameObject*), +0x14 m_lQueuedActions (CExoLinkedList of CNWSObjectActionNode*), +0x20 m_nNextGroupId (uint16), +0x22 m_nLastGroupId (uint16), +0xa8 m_nActionQueueEnabled (int, must equal 1 to enqueue actions).
 * - pNode (CNWSObjectActionNode*): +0x00 m_nActionId, +0x04 m_nParamType[12], +0x34 m_pParameter[12] (slot 0 = target object ID, slot 1 = bPlayAnim flag), +0x64 m_nGroupId, +0x66 m_nNumParameters, +0x68 m_bInterruptable.
 * - Target CNWSPlaceable (via CGameObject vtable+0x3c): +0x46c m_bHasInventory, +0x470 m_bLocked.
 * - Global managers: g_pExoBase (+0x08 m_pDebug), g_pAppManager (+0xa0 m_pObjectArray, +0xa8 m_pAIMaster).
 * 
 * Algorithm & Side Effects:
 * 1. Returns 3 (action failed) immediately if m_pObject->GetIsActionBlocked() == 1.
 * 2. Logs "Open Object\n" via g_pExoBase->GetDebug()->WriteLog and extracts oidTarget and bPlayAnim from pNode.
 * 3. Resolves pTarget through g_pAppManager->GetObjectArray()->GetGameObject(oidTarget); returns 3 if pTarget or pTarget->AsNWSPlaceable() is null.
 * 4. When m_pObject->AsNWSCreature() is non-null, computes the approach point and interaction range via ComputeActionTargetPoint. If actor and target share an area and IsWithinActionRange succeeds, triggers OnOpenInventory(m_idSelf) when m_bHasInventory is set, orients toward oidTarget via FaceTarget, and if bPlayAnim is non-zero clears bPlayAnim, prepends a re-queued Open Object action (id 10) followed by Play Animation (id 6: anim=0, speed=1.0f, duration=1.0f, loop=1), and returns 2 (in progress). Otherwise prepends Open Object (id 10) and AddMoveToPointActionToFront with group 0xfffe and returns 2.
 * 5. For non-creatures or once animation is skipped/complete, checks if actor is a creature and target m_bLocked is set; if locked, allocates CNWSScriptEventData (0x34 bytes, event type 0x1a / OnFailToOpen), dispatches g_nEventIdScriptEvent to AIMaster::AddEventDeltaTime, and returns 3.
 * 6. Otherwise dispatches g_nEventIdOpenObject with a default-constructed CEventDataHandle, prepends a Wait action (id 14, duration 0.5f, max 0x7fffffff) inheriting pNode->m_nGroupId, and returns 2.
 * 
 * Compiler Codegen Notes:
 * Auto-inlines 26-parameter AddActionToFront and AddActionNodeParameter at all 4 call sites under MSVC 7.1 /O2 /Ob2 /EHsc, generating 12 constant-folded EH states per call (36 dead states before state 0x24 for new CNWSScriptEventData and state 0x25 for temporary CEventDataHandle, plus 12 trailing dead states). Inline GetDebug(), GetObjectArray(), GetAIMaster(), GetObject(), and GetObjectId() getters plus GetHeadPos()/GetHead() list CSE reproduce exact register allocation and zero-diff instruction parity across all 455 instructions.
 */

#include "je_common.h"

struct CObjectId {
    unsigned long m_nId;

    CObjectId() {}
    CObjectId(unsigned long nId) : m_nId(nId) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

struct CExoStringObj {
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nExtra;

    CExoStringObj();
    CExoStringObj& operator=(const CExoStringObj& other);
};

struct CNWSObjectActionNode {
    unsigned long m_nActionId;          // +0x00
    unsigned long m_nParamType[12];     // +0x04..+0x33
    void* m_pParameter[12];             // +0x34..+0x63
    unsigned short m_nGroupId;          // +0x64
    unsigned short m_nNumParameters;    // +0x66
    int m_bInterruptable;               // +0x68

    CNWSObjectActionNode() throw();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;        // +0x00
    CExoLinkedListNode* m_pNext;        // +0x04
    CNWSObjectActionNode* m_pObject;    // +0x08
};

struct CExoLinkedListActionNode {
    CExoLinkedListNode* m_pHead;        // +0x00
    CExoLinkedListNode* m_pTail;        // +0x04
    unsigned long m_nCount;             // +0x08

    CExoLinkedListNode* AddHead(CNWSObjectActionNode* pNode);
    CNWSObjectActionNode* GetNext(CExoLinkedListNode** ppPos);
    inline CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    inline CNWSObjectActionNode* GetHead() { return m_pHead ? m_pHead->m_pObject : 0; }
};

struct CNWSScriptEventData {
    unsigned short m_nEventType;        // +0x00
    unsigned char m_pad02[0x32];        // +0x02..+0x33

    CNWSScriptEventData();
};

struct CEventDataHandle {
    int m_nType;
    void* m_pData;

    CEventDataHandle();
    CEventDataHandle(CNWSScriptEventData* pData);
    ~CEventDataHandle();
};

struct CNWSArea;
struct CNWSCreature;
struct CNWSPlaceable;

struct CGameObject {
    unsigned char m_pad04[0x04];        // +0x04
    CObjectId m_idSelf;                 // +0x08
    inline const CObjectId& GetObjectId() { return m_idSelf; }

    virtual void VFunc00();             // +0x00
    virtual void VFunc04();             // +0x04
    virtual void VFunc08();             // +0x08
    virtual void VFunc0c();             // +0x0c
    virtual void VFunc10();             // +0x10
    virtual void VFunc14();             // +0x14
    virtual CNWSCreature* AsNWSCreature(); // +0x18
    virtual void VFunc1c();             // +0x1c
    virtual void VFunc20();             // +0x20
    virtual void VFunc24();             // +0x24
    virtual void VFunc28();             // +0x28
    virtual void VFunc2c();             // +0x2c
    virtual void VFunc30();             // +0x30
    virtual void VFunc34();             // +0x34
    virtual void VFunc38();             // +0x38
    virtual CNWSPlaceable* AsNWSPlaceable(); // +0x3c
    virtual void VFunc40();             // +0x40
    virtual void VFunc44();             // +0x44
    virtual void VFunc48();             // +0x48
    virtual void VFunc4c();             // +0x4c
    virtual void VFunc50();             // +0x50
    virtual void VFunc54();             // +0x54
    virtual void VFunc58();             // +0x58
    virtual void VFunc5c();             // +0x5c
    virtual void VFunc60();             // +0x60
    virtual void VFunc64();             // +0x64
    virtual void VFunc68();             // +0x68
    virtual void VFunc6c();             // +0x6c
    virtual void VFunc70();             // +0x70
    virtual void VFunc74();             // +0x74
    virtual void VFunc78();             // +0x78
    virtual void VFunc7c();             // +0x7c
    virtual void VFunc80();             // +0x80
    virtual void VFunc84();             // +0x84
    virtual void VFunc88();             // +0x88
    virtual void VFunc8c();             // +0x8c
    virtual void VFunc90();             // +0x90
    virtual void VFunc94();             // +0x94
    virtual void VFunc98();             // +0x98
    virtual void VFunc9c();             // +0x9c
    virtual void VFuncA0();             // +0xA0
    virtual int GetIsActionBlocked();   // +0xA4

    CNWSArea* GetArea();
};

struct CNWSPlaceable : public CGameObject {
    unsigned char m_pad0c[0x460];       // +0x0c..+0x46b
    int m_bHasInventory;                // +0x46c
    int m_bLocked;                      // +0x470

    int OnOpenInventory(CObjectId oidOpener);
};

struct CNWSCreature : public CGameObject {
    int ComputeActionTargetPoint(unsigned long oidTarget, Vector3* pvPos, float* pfDistance);
    int IsWithinActionRange(unsigned long oidTarget, int nParam1, int nParam2, int nParam3);
    void AddMoveToPointActionToFront(
        unsigned short nGroupId,
        Vector3 vTargetPos,
        int nAreaId,
        int bRun,
        float fRange,
        int bPathfind,
        int nTimeout,
        int nFlags);
};

struct CExoDebug {
    void __cdecl WriteLog(const char* szFmt, ...);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;                // +0x08
    inline CExoDebug* GetDebug() { return m_pDebug; }
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const CObjectId& oid);
};

struct CServerAIMaster {
    int AddEventDeltaTime(
        unsigned long nDaysFromNow,
        unsigned long nTimeFromNow,
        const CObjectId& idCaller,
        const CObjectId& idObject,
        unsigned long nEventId,
        CEventDataHandle eventData = CEventDataHandle());
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;   // +0xa0
    unsigned char m_padA4[0x04];
    CServerAIMaster* m_pAIMaster;       // +0xa8
    inline CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
    inline CServerAIMaster* GetAIMaster() { return m_pAIMaster; }
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;
extern unsigned long g_nEventIdScriptEvent;
extern unsigned long g_nEventIdOpenObject;

struct CNWSObjectAI {
    CGameObject* m_pObject;                     // +0x00
    unsigned char m_pad04[0x10];                // +0x04..+0x13
    CExoLinkedListActionNode m_lQueuedActions;  // +0x14..+0x1f
    unsigned short m_nNextGroupId;              // +0x20
    unsigned short m_nLastGroupId;              // +0x22
    unsigned char m_pad24[0x84];                // +0x24..+0xa7
    int m_nActionQueueEnabled;                  // +0xa8

    int FaceTarget(unsigned long oidTarget);
    inline CGameObject* GetObject() { return m_pObject; }

    void AddActionNodeParameter(CNWSObjectActionNode* pNode, unsigned long nIndex, unsigned long nType, void* pValue) {
        pNode->m_nNumParameters = (unsigned short)(nIndex + 1);
        if (nIndex >= 12) {
            return;
        }
        pNode->m_nParamType[nIndex] = nType;
        if (nType == 1) {
            pNode->m_pParameter[nIndex] = (void*)(*(int*)pValue);
        } else if (nType == 2) {
            pNode->m_pParameter[nIndex] = (void*)(*(unsigned long*)pValue);
        } else if (nType == 4) {
            CExoStringObj* pStr = new CExoStringObj();
            pNode->m_pParameter[nIndex] = pStr;
            *pStr = *(CExoStringObj*)pValue;
        } else if (nType == 3) {
            pNode->m_pParameter[nIndex] = (void*)(*(unsigned long*)pValue);
        } else if (nType == 5) {
            pNode->m_pParameter[nIndex] = pValue;
        }
    }

    void AddActionToFront(
        unsigned long nActionId,
        unsigned short nGroupId,
        unsigned long nParamType1 = 0, void* pParam1 = 0,
        unsigned long nParamType2 = 0, void* pParam2 = 0,
        unsigned long nParamType3 = 0, void* pParam3 = 0,
        unsigned long nParamType4 = 0, void* pParam4 = 0,
        unsigned long nParamType5 = 0, void* pParam5 = 0,
        unsigned long nParamType6 = 0, void* pParam6 = 0,
        unsigned long nParamType7 = 0, void* pParam7 = 0,
        unsigned long nParamType8 = 0, void* pParam8 = 0,
        unsigned long nParamType9 = 0, void* pParam9 = 0,
        unsigned long nParamType10 = 0, void* pParam10 = 0,
        unsigned long nParamType11 = 0, void* pParam11 = 0,
        unsigned long nParamType12 = 0, void* pParam12 = 0)
    {
        if (m_nActionQueueEnabled != 1) {
            return;
        }
        CNWSObjectActionNode* pNewNode = new CNWSObjectActionNode();
        pNewNode->m_nActionId = nActionId;
        pNewNode->m_bInterruptable = 1;
        if (nGroupId == 0xffff) {
            unsigned short nCurGroup = m_nNextGroupId;
            m_nNextGroupId = (unsigned short)(nCurGroup + 1);
            if (m_nNextGroupId == 0xffff) {
                m_nNextGroupId = 0;
            }
            m_nLastGroupId = nCurGroup;
            pNewNode->m_nGroupId = nCurGroup;
        } else if (nGroupId == 0xfffe) {
            pNewNode->m_nGroupId = m_nLastGroupId;
        } else {
            pNewNode->m_nGroupId = nGroupId;
        }

        if (nParamType1 != 0) {
            AddActionNodeParameter(pNewNode, 0, nParamType1, pParam1);
            if (nParamType2 != 0) {
                AddActionNodeParameter(pNewNode, 1, nParamType2, pParam2);
                if (nParamType3 != 0) {
                    AddActionNodeParameter(pNewNode, 2, nParamType3, pParam3);
                    if (nParamType4 != 0) {
                        AddActionNodeParameter(pNewNode, 3, nParamType4, pParam4);
                        if (nParamType5 != 0) {
                            AddActionNodeParameter(pNewNode, 4, nParamType5, pParam5);
                            if (nParamType6 != 0) {
                                AddActionNodeParameter(pNewNode, 5, nParamType6, pParam6);
                                if (nParamType7 != 0) {
                                    AddActionNodeParameter(pNewNode, 6, nParamType7, pParam7);
                                    if (nParamType8 != 0) {
                                        AddActionNodeParameter(pNewNode, 7, nParamType8, pParam8);
                                        if (nParamType9 != 0) {
                                            AddActionNodeParameter(pNewNode, 8, nParamType9, pParam9);
                                            if (nParamType10 != 0) {
                                                AddActionNodeParameter(pNewNode, 9, nParamType10, pParam10);
                                                if (nParamType11 != 0) {
                                                    AddActionNodeParameter(pNewNode, 10, nParamType11, pParam11);
                                                    if (nParamType12 != 0) {
                                                        AddActionNodeParameter(pNewNode, 11, nParamType12, pParam12);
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
            }
        }

        m_lQueuedActions.AddHead(pNewNode);
        CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
        CNWSObjectActionNode* pIter = m_lQueuedActions.GetHead();
        while (pIter) {
            pIter = m_lQueuedActions.GetNext(&pPos);
        }
    }

    int AIActionOpenObject(CNWSObjectActionNode* pNode);
};

int CNWSObjectAI::AIActionOpenObject(CNWSObjectActionNode* pNode) {
    if (GetObject()->GetIsActionBlocked() == 1) {
        return 3;
    }

    g_pExoBase->GetDebug()->WriteLog("Open Object\n");

    unsigned long oidTarget = (unsigned long)pNode->m_pParameter[0];
    int bPlayAnim = (int)pNode->m_pParameter[1];

    Vector3 vTargetPos;
    vTargetPos.x = 0.0f;
    vTargetPos.y = 0.0f;
    vTargetPos.z = 0.0f;
    float fDistance;

    CGameObject* pTarget = g_pAppManager->GetObjectArray()->GetGameObject(oidTarget);
    if (!pTarget || !pTarget->AsNWSPlaceable()) {
        return 3;
    }

    if (GetObject()->AsNWSCreature()) {
        pTarget->GetArea();
        GetObject()->AsNWSCreature()->ComputeActionTargetPoint(oidTarget, &vTargetPos, &fDistance);

        if (GetObject()->GetArea() == pTarget->GetArea() &&
            GetObject()->AsNWSCreature()->IsWithinActionRange(oidTarget, 0, 0, 0))
        {
            if (pTarget->AsNWSPlaceable()->m_bHasInventory) {
                pTarget->AsNWSPlaceable()->OnOpenInventory(GetObject()->GetObjectId());
            }
            FaceTarget(oidTarget);
            if (bPlayAnim) {
                int bLoop = 1;
                int nAnim = 0;
                float fSpeed = 1.0f;
                float fDuration = 1.0f;
                bPlayAnim = 0;
                AddActionToFront(0xa, 0xffff, 3, &oidTarget, 1, &bPlayAnim);
                AddActionToFront(0x6, 0xffff, 1, &nAnim, 2, &fSpeed, 2, &fDuration, 1, &bLoop);
                return 2;
            }
        } else {
            AddActionToFront(0xa, 0xffff, 3, &oidTarget, 1, &bPlayAnim);
            GetObject()->AsNWSCreature()->AddMoveToPointActionToFront(
                0xfffe, vTargetPos, -1, 0, fDistance, 0, -1, -1);
            return 2;
        }
    }

    CNWSPlaceable* pPlaceable = pTarget->AsNWSPlaceable();
    if (GetObject()->AsNWSCreature() && pPlaceable->m_bLocked) {
        CNWSScriptEventData* pEventData = new CNWSScriptEventData();
        pEventData->m_nEventType = 0x1a;
        g_pAppManager->GetAIMaster()->AddEventDeltaTime(
            0, 0,
            GetObject()->GetObjectId(),
            oidTarget,
            g_nEventIdScriptEvent,
            pEventData);
        return 3;
    }

    g_pAppManager->GetAIMaster()->AddEventDeltaTime(
        0, 0,
        GetObject()->GetObjectId(),
        oidTarget,
        g_nEventIdOpenObject);

    float fWaitTime = 0.5f;
    int nWaitMax = 0x7fffffff;
    AddActionToFront(0xe, pNode->m_nGroupId, 2, &fWaitTime, 1, &nWaitMax);
    return 2;
}
