// Function: je_ai_004da480
// Address:  0x004da480 (493 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:19:23.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da480
/*
 * Notes:
 * CGameObject_AI::AddAction (AI_Pathing_WalkMesh, VA 0x004da480, 493 bytes, 174 instructions; Android symbol CGameObject_AI::AddAction(unsigned long, unsigned short, unsigned long, void*, ... [12 type/value pairs]) at 0x003f8011) allocates, populates, and appends a CAIActionNode to the tail of a game object's AI action queue. ABI & Calling Convention: non-static __thiscall member method (this in ECX, 26 dword-aligned stack arguments: nActionId, nGroupId, and 12 (nParamType, pParam) pairs; callee cleans 0x68 bytes via ret 0x68), void return, zero local frame (only EDI and ESI are saved; the trailing list-iterator pointer pPos reuses the dead nActionId parameter slot at [esp+0x10]). Struct Layouts & Callees: CGameObject_AI embeds CExoLinkedListActionNode m_lQueuedActions at +0x14 (m_pHead +0x14, m_pTail +0x18, m_nCount +0x1c), uint16 m_nNextGroupId (+0x20), uint16 m_nLastGroupId (+0x22), and int m_nActionQueueEnabled (+0xa8). CAIActionNode (0x6c bytes, allocated via operator new 0x006b27aa and constructed by throw()-qualified ctor 0x004d8f70) holds m_nActionId (+0x00), m_nGroupId (+0x64), and m_bDirectAction/m_bInterruptable (+0x68). Up to 12 parameters are attached via nested non-zero type guards calling CGameObject_AI::AddActionNodeParameter (0x004d94b0) with indices 0..11. The node is appended via CExoLinkedList::AddTail (0x00654ab0), followed by a queue-walk loop calling CExoLinkedList::GetNext (0x00654bc0) until null. Edge Cases & Invariants: Immediately returns without allocating if m_nActionQueueEnabled != 1. Group ID 0xFFFF allocates and increments m_nNextGroupId (wrapping 0xFFFF to 0) and records it in m_nLastGroupId; 0xFFFE reuses m_nLastGroupId; other group IDs are stored verbatim. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) Codegen Rationale: Marking CAIActionNode() throw() eliminates an /EHsc fs:0x0 SEH frame around operator new; placing the GetHeadPos() + GetHead() + while (pIter) traversal inside a scoped block after AddTail allows MSVC 7.1 to both coalesce pPos into the dead nActionId stack slot at [esp+0x10] (avoiding push ecx / pop ecx) and preserve the exact redundant register copy (mov edx, [edi]; mov eax, edx; test eax, eax; mov [esp+0x10], edx; lea eax, [esp+0xc]; push eax) for a 174/174 (100.00%) byte-exact match.
 */

struct CAIActionNode {
    unsigned long m_nActionId;
    unsigned char m_pad04[0x60];
    unsigned short m_nGroupId;
    unsigned char m_pad66[0x2];
    int m_bDirectAction;

    CAIActionNode() throw();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CAIActionNode* m_pObject;
};

class CExoLinkedListActionNode {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    unsigned long m_nCount;

    CExoLinkedListNode* AddTail(CAIActionNode* pNode);
    CAIActionNode* GetNext(CExoLinkedListNode** ppPos);
    inline CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    inline CAIActionNode* GetHead() { return m_pHead ? m_pHead->m_pObject : 0; }
};

class CGameObject_AI {
public:
    unsigned char m_pad00[0x14];
    CExoLinkedListActionNode m_lQueuedActions;
    unsigned short m_nNextGroupId;
    unsigned short m_nLastGroupId;
    unsigned char m_pad24[0x84];
    int m_nActionQueueEnabled;

    void AddActionNodeParameter(CAIActionNode* pNode, unsigned long nIndex, unsigned long nType, void* pValue);
    void AddAction(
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

void CGameObject_AI::AddAction(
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

    CAIActionNode* pNode = new CAIActionNode();
    pNode->m_nActionId = nActionId;
    pNode->m_bDirectAction = 1;

    if (nGroupId == 0xFFFF) {
        unsigned short nNewGroup = m_nNextGroupId;
        m_nNextGroupId = (unsigned short)(nNewGroup + 1);
        if (m_nNextGroupId == 0xFFFF) {
            m_nNextGroupId = 0;
        }
        m_nLastGroupId = nNewGroup;
        pNode->m_nGroupId = nNewGroup;
    } else if (nGroupId == 0xFFFE) {
        pNode->m_nGroupId = m_nLastGroupId;
    } else {
        pNode->m_nGroupId = nGroupId;
    }

    if (nParamType1 != 0) {
        AddActionNodeParameter(pNode, 0, nParamType1, pParam1);
        if (nParamType2 != 0) {
            AddActionNodeParameter(pNode, 1, nParamType2, pParam2);
            if (nParamType3 != 0) {
                AddActionNodeParameter(pNode, 2, nParamType3, pParam3);
                if (nParamType4 != 0) {
                    AddActionNodeParameter(pNode, 3, nParamType4, pParam4);
                    if (nParamType5 != 0) {
                        AddActionNodeParameter(pNode, 4, nParamType5, pParam5);
                        if (nParamType6 != 0) {
                            AddActionNodeParameter(pNode, 5, nParamType6, pParam6);
                            if (nParamType7 != 0) {
                                AddActionNodeParameter(pNode, 6, nParamType7, pParam7);
                                if (nParamType8 != 0) {
                                    AddActionNodeParameter(pNode, 7, nParamType8, pParam8);
                                    if (nParamType9 != 0) {
                                        AddActionNodeParameter(pNode, 8, nParamType9, pParam9);
                                        if (nParamType10 != 0) {
                                            AddActionNodeParameter(pNode, 9, nParamType10, pParam10);
                                            if (nParamType11 != 0) {
                                                AddActionNodeParameter(pNode, 10, nParamType11, pParam11);
                                                if (nParamType12 != 0) {
                                                    AddActionNodeParameter(pNode, 11, nParamType12, pParam12);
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

    m_lQueuedActions.AddTail(pNode);
    {
        CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
        CAIActionNode* pIter = m_lQueuedActions.GetHead();
        while (pIter) {
            pIter = m_lQueuedActions.GetNext(&pPos);
        }
    }
}
