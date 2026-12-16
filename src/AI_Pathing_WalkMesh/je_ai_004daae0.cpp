// Function: je_ai_004daae0
// Address:  0x004daae0 (853 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:13:00.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004daae0
/*
 * Notes:
 * CGameObject_AI::AIActionCloseDoor (AI_Pathing_WalkMesh, VA 0x004daae0, 853 bytes, 260 instructions; Android symbol CGameObject_AI::AIActionCloseDoor(CAIActionNode*) at 0x003f94b1) executes queued AI action 11 (0x0b, Close Door) for an actor attempting to close a target door object, acting as the direct twin of CGameObject_AI::AIActionOpenDoor (je_ai_004dbae0). ABI & Calling Convention: non-static __thiscall member method (this in ECX, 1 stack arg CAIActionNode* pNode, callee cleans 4 bytes via ret 0x4), returning int status in EAX (3 = action failed, 2 = action in progress/re-queued). Stack frame is 0x28 bytes plus 12-byte MSVC /EHsc SEH frame (fs:0x0) and 4 callee-saved pushes (EBX, EBP, ESI, EDI). Struct Layouts & Callees: this (CGameObject_AI*) holds CGameObject* m_pObject (+0x00), CExoLinkedListActionNode m_lQueuedActions (+0x14: m_pHead, m_pTail, m_nCount), uint16 m_nNextGroupId (+0x20), uint16 m_nLastGroupId (+0x22), and int m_nActionQueueEnabled (+0xa8, must equal 1 to prepend actions). CAIActionNode (0x6c bytes) stores m_nActionId (+0x00), m_nParamType[12] (+0x04..+0x33), m_pParameter[12] (+0x34..+0x63, slot 0 = target CObjectId), m_nGroupId (+0x64), m_nNumParameters (+0x66), and m_bInterruptable (+0x68). CGameObject embeds CObjectId m_idSelf (+0x08) and provides virtual AsCreature (+0x18), AsDoor (+0x20), and GetIsActionBlocked (+0xa4). Global singletons: g_pExoBase (+0x08 CExoDebug* for WriteLog at 0x00654070) and g_pAppManager (+0xa0 CGameObjectArray* for GetGameObject at 0x00461950; +0xa8 CAIMaster* for AddEventDeltaTime at 0x00402b20). Algorithm & Edge Cases: Returns 3 if actor is action-blocked or if target lookup fails / target->AsDoor() is null. For creature actors, computes approach position/range via ComputeActionTargetPoint (0x004b7050); if actor and door are in different areas or IsWithinActionRange (0x004bc330) fails, prepends Close Door (action 0x0b, group 0xffff, param type 3 = oidTarget) and AddMoveToPointActionToFront (0x004d1090, inheriting pNode->m_nGroupId) and returns 2. Once in range (or for non-creature actors), calls FaceTarget (0x004d95c0), dispatches g_nEventIdCloseObject via CAIMaster::AddEventDeltaTime(0, 0, GetObject()->GetObjectId(), oidTarget, g_nEventIdCloseObject) with default-constructed CAIVariantData (0x00401290 / ~0x004012a0), prepends a 0.5f Wait action (action 0x0e, maxInt 0x7fffffff, inheriting pNode->m_nGroupId), and returns 2. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) Codegen Rationale: Auto-inlining the 26-parameter AddActionToFront and AddActionNodeParameter generates 12 dead constant-folded EH states for the first call, leaving EH state 0x0c on the default CAIVariantData() temporary; using inline GetObject()/GetObjectId()/GetAIMaster() getters, omitting the default CAIVariantData() argument in AddEventDeltaTime, and passing oidTarget implicitly as CObjectId reproduces the exact L164..L175 register allocation (EDI/EAX/EDX/ECX) and 260/260 byte-exact instruction match.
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

struct CAIActionNode {
    unsigned long m_nActionId;          // +0x00
    unsigned long m_nParamType[12];     // +0x04..+0x33
    void* m_pParameter[12];             // +0x34..+0x63
    unsigned short m_nGroupId;          // +0x64
    unsigned short m_nNumParameters;    // +0x66
    int m_bInterruptable;               // +0x68

    CAIActionNode() throw();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;        // +0x00
    CExoLinkedListNode* m_pNext;        // +0x04
    CAIActionNode* m_pObject;           // +0x08
};

struct CExoLinkedListActionNode {
    CExoLinkedListNode* m_pHead;        // +0x00
    CExoLinkedListNode* m_pTail;        // +0x04
    unsigned long m_nCount;             // +0x08

    CExoLinkedListNode* AddHead(CAIActionNode* pNode);
    CAIActionNode* GetNext(CExoLinkedListNode** ppPos);
    inline CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    inline CAIActionNode* GetHead() { return m_pHead ? m_pHead->m_pObject : 0; }
};

struct CAIVariantData {
    int m_nType;
    void* m_pData;

    CAIVariantData();
    ~CAIVariantData();
};

struct CArea;
struct CCreature;
struct CDoor;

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
    virtual CCreature* AsCreature();    // +0x18
    virtual void VFunc1c();             // +0x1c
    virtual CDoor* AsDoor();            // +0x20
    virtual void VFunc24();             // +0x24
    virtual void VFunc28();             // +0x28
    virtual void VFunc2c();             // +0x2c
    virtual void VFunc30();             // +0x30
    virtual void VFunc34();             // +0x34
    virtual void VFunc38();             // +0x38
    virtual void VFunc3c();             // +0x3c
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

    CArea* GetArea();
};

struct CCreature : public CGameObject {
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

struct CAIMaster {
    int AddEventDeltaTime(
        unsigned long nDaysFromNow,
        unsigned long nTimeFromNow,
        const CObjectId& idCaller,
        const CObjectId& idObject,
        unsigned long nEventId,
        CAIVariantData eventData = CAIVariantData());
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;   // +0xa0
    unsigned char m_padA4[0x04];
    CAIMaster* m_pAIMaster;             // +0xa8
    inline CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
    inline CAIMaster* GetAIMaster() { return m_pAIMaster; }
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;
extern unsigned long g_nEventIdCloseObject;

struct CGameObject_AI {
    CGameObject* m_pObject;                     // +0x00
    unsigned char m_pad04[0x10];                // +0x04..+0x13
    CExoLinkedListActionNode m_lQueuedActions;  // +0x14..+0x1f
    unsigned short m_nNextGroupId;              // +0x20
    unsigned short m_nLastGroupId;              // +0x22
    unsigned char m_pad24[0x84];                // +0x24..+0xa7
    int m_nActionQueueEnabled;                  // +0xa8

    int FaceTarget(unsigned long oidTarget);
    inline CGameObject* GetObject() { return m_pObject; }

    void AddActionNodeParameter(CAIActionNode* pNode, unsigned long nIndex, unsigned long nType, void* pValue) {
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
        CAIActionNode* pNewNode = new CAIActionNode();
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
        CAIActionNode* pIter = m_lQueuedActions.GetHead();
        while (pIter) {
            pIter = m_lQueuedActions.GetNext(&pPos);
        }
    }

    int AIActionCloseDoor(CAIActionNode* pNode);
};

int CGameObject_AI::AIActionCloseDoor(CAIActionNode* pNode) {
    if (GetObject()->GetIsActionBlocked() == 1) {
        return 3;
    }

    g_pExoBase->GetDebug()->WriteLog("Close Object\n");

    unsigned long oidTarget = (unsigned long)pNode->m_pParameter[0];

    Vector3 vTargetPos;
    vTargetPos.x = 0.0f;
    vTargetPos.y = 0.0f;
    vTargetPos.z = 0.0f;
    float fDistance;

    CGameObject* pTarget = g_pAppManager->GetObjectArray()->GetGameObject(oidTarget);
    if (!pTarget || !pTarget->AsDoor()) {
        return 3;
    }

    if (GetObject()->AsCreature()) {
        pTarget->GetArea();
        GetObject()->AsCreature()->ComputeActionTargetPoint(oidTarget, &vTargetPos, &fDistance);

        if (GetObject()->GetArea() != pTarget->GetArea() ||
            !GetObject()->AsCreature()->IsWithinActionRange(oidTarget, 0, 0, 0))
        {
            AddActionToFront(0xb, 0xffff, 3, &oidTarget);
            GetObject()->AsCreature()->AddMoveToPointActionToFront(
                pNode->m_nGroupId, vTargetPos, -1, 0, fDistance, 0, -1, -1);
            return 2;
        }
    }

    FaceTarget(oidTarget);

    g_pAppManager->GetAIMaster()->AddEventDeltaTime(
        0, 0,
        GetObject()->GetObjectId(),
        oidTarget,
        g_nEventIdCloseObject);

    float fWaitTime = 0.5f;
    int nWaitMax = 0x7fffffff;
    AddActionToFront(0xe, pNode->m_nGroupId, 2, &fWaitTime, 1, &nWaitMax);
    return 2;
}
