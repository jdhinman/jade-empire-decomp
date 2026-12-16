// Function: je_ai_004da670
// Address:  0x004da670 (493 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:54:38.946Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da670
/*
 * Notes:
 * Subsystem & Purpose: CGameObject_AI::AddActionToFront in Jade Empire AI_Pathing_WalkMesh / cgameobject_ai.cpp (VA 0x004da670, 493 bytes, 174 instructions). Allocates and initializes a new CAIActionNode, assigns its action ID, interruptible flag, and action group ID (auto-incrementing on 0xffff with wrap at 0xffff->0, reusing m_nLastGroupId on 0xfffe, or copying explicit group IDs), binds up to 12 typed action parameters via cascading non-zero type checks, prepends the node to m_lQueuedActions, and runs the inlined CGameObject_AI::TestActionList() walk over the queue. Called by scripting and AI routines at 0x00447ff0, 0x00479c90, 0x004d1090, 0x004d1160, 0x004d1660, and 0x004d2ff0.
 * 
 * Calling Convention & Registers: __thiscall member function (this = CGameObject_AI* in ECX, 26 stack arguments = 0x68 bytes cleaned via ret 0x68: unsigned long nActionId, unsigned short nGroupId, plus 12 (unsigned long nParamType, void* pParam) pairs; void return). Preserves EDI (this, advanced by +0x14 for m_lQueuedActions) and ESI (newly allocated CAIActionNode*); zero local frame allocation because TestActionList() local pPos reuses the dead nActionId parameter slot [esp+0x10]/[esp+0xc].
 * 
 * Struct Layouts, Offsets & Relationships:
 * - CGameObject_AI: m_pObject (+0x00), m_lQueuedActions (CExoLinkedListActionNode at +0x14..+0x1f), m_nNextGroupId (+0x20, uint16), m_nLastGroupId (+0x22, uint16), m_nActionQueueEnabled (+0xa8, int).
 * - CAIActionNode (0x6c bytes): m_nActionId (+0x00), m_nParamType[12] (+0x04..+0x33), m_pParameter[12] (+0x34..+0x63), m_nGroupId (+0x64, uint16), m_nNumParameters (+0x66, uint16), m_bInterruptable (+0x68, int); ctor at 0x004d8f70 (`throw()`).
 * - CExoLinkedListActionNode: m_pHead (+0x00), m_pTail (+0x04), m_nCount (+0x08); AddHead at 0x00654a60, GetNext at 0x00654bc0.
 * - CExoLinkedListNode: m_pPrev (+0x00), m_pNext (+0x04), m_pObject (+0x08).
 * - Callee CGameObject_AI::AddActionNodeParameter at 0x004d94b0; operator new at 0x006b27aa.
 * 
 * Edge Cases & Invariants: Returns immediately without allocating if m_nActionQueueEnabled != 1. Group ID 0xffff increments m_nNextGroupId and wraps 0xffff back to 0 so 0xffff stays reserved as the sentinel; group ID 0xfffe reuses m_nLastGroupId. Parameter binding stops at the first zero nParamTypeK.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Marking CAIActionNode() as `throw()` omits SEH unwind machinery around `operator new` (matching zero fs:0x0 frame). Defining CGameObject_AI::TestActionList() out-of-line in the same translation unit (`CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos(); CAIActionNode* pIter = m_lQueuedActions.GetHead(); while (pIter) pIter = m_lQueuedActions.GetNext(&pPos);`) lets `/Ob2` auto-inline it, reusing the dead nActionId stack slot [esp+0x10] for pPos and producing the exact `mov edx, [edi]; mov eax, edx; test eax, eax; mov [esp+0x10], edx; pop esi; je; cmp [eax+0x8], 0; je; lea eax, [esp+0xc]; push eax` register schedule for a 100% 174/174 match.
 */

#include "je_common.h"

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

struct CGameObject_AI {
    void* m_pObject;                            // +0x00
    unsigned char m_pad04[0x10];                // +0x04..+0x13
    CExoLinkedListActionNode m_lQueuedActions;  // +0x14..+0x1f
    unsigned short m_nNextGroupId;              // +0x20
    unsigned short m_nLastGroupId;              // +0x22
    unsigned char m_pad24[0x84];                // +0x24..+0xa7
    int m_nActionQueueEnabled;                  // +0xa8

    void AddActionNodeParameter(CAIActionNode* pNode, unsigned long nIndex, unsigned long nType, void* pValue);
    void TestActionList();
    void AddActionToFront(
        unsigned long nActionId,
        unsigned short nGroupId,
        unsigned long nParamType1, void* pParam1,
        unsigned long nParamType2, void* pParam2,
        unsigned long nParamType3, void* pParam3,
        unsigned long nParamType4, void* pParam4,
        unsigned long nParamType5, void* pParam5,
        unsigned long nParamType6, void* pParam6,
        unsigned long nParamType7, void* pParam7,
        unsigned long nParamType8, void* pParam8,
        unsigned long nParamType9, void* pParam9,
        unsigned long nParamType10, void* pParam10,
        unsigned long nParamType11, void* pParam11,
        unsigned long nParamType12, void* pParam12);
};


void CGameObject_AI::TestActionList() {
    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
    CAIActionNode* pIter = m_lQueuedActions.GetHead();
    while (pIter) {
        pIter = m_lQueuedActions.GetNext(&pPos);
    }
}


void CGameObject_AI::AddActionToFront(
    unsigned long nActionId,
    unsigned short nGroupId,
    unsigned long nParamType1, void* pParam1,
    unsigned long nParamType2, void* pParam2,
    unsigned long nParamType3, void* pParam3,
    unsigned long nParamType4, void* pParam4,
    unsigned long nParamType5, void* pParam5,
    unsigned long nParamType6, void* pParam6,
    unsigned long nParamType7, void* pParam7,
    unsigned long nParamType8, void* pParam8,
    unsigned long nParamType9, void* pParam9,
    unsigned long nParamType10, void* pParam10,
    unsigned long nParamType11, void* pParam11,
    unsigned long nParamType12, void* pParam12)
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
    TestActionList();
}
