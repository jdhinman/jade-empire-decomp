// Function: je_crt_00401980
// Address:  0x00401980 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:23:32.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00401980
/*
 * Notes:
 * CServerAIMaster::SaveEventQueue serializes the AI subsystem's pending event queue into a GFF resource structure under the list label "EventQueue".
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CServerAIMaster*`, holding an embedded `CExoLinkedList` of `CServerAIEventNode*` at offset +0x50 (`m_pHead` at +0x50, `m_pTail` at +0x54, `m_nCount` at +0x58).
 * - `pRes` (stack arg 1): `CResGFF*`, target GFF writer instance.
 * - `pStruct` (stack arg 2): `CResStruct*`, parent GFF struct receiving the "EventQueue" list field.
 * - Local `CResStruct` (4 bytes) and `CResList` (8 bytes) are default-initialized to `0xFFFFFFFF` sentinel IDs in the 12-byte stack frame.
 * 
 * Algorithm and Side Effects:
 * 1. Registers a new GFF list named `"EventQueue"` via `CResGFF::AddList(&resList, pStruct, "EventQueue")`.
 * 2. Checks whether `m_EventQueue.m_nCount > 0` (unsigned comparison). If non-empty, starts at `m_EventQueue.m_pHead` and iterates while the node pointer is non-null.
 * 3. For each node, fetches the `CServerAIEventNode*` via `GetAtPos(pNode)`, appends an anonymous struct entry (type ID 0) to `resList` via `CResGFF::AddStruct`, delegates per-event serialization to `CServerAIEventNode::SaveNode(pRes, &resStruct)`, and advances `pNode` via `GetNext(pNode)`.
 * 4. Unconditionally returns `1` (TRUE).
 * 
 * Compiler Notes:
 * With `/O2`, MSVC 7.1 coalesces the address-taken loop node pointer `pNode` into the dead `pStruct` stack parameter slot (`[esp+0x1c]` / `[esp+0x20]`), keeping the local frame at exactly 12 bytes (`sub esp, 0xc`) and lazily spilling `ebx` only inside the non-empty loop guard.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nID;
    CResStruct() : m_nID(0xFFFFFFFF) {}
};

struct CResList {
    uint32_t m_nListID;
    uint32_t m_nStructID;
    CResList() : m_nListID(0xFFFFFFFF), m_nStructID(0xFFFFFFFF) {}
};

struct CResGFF {
    int AddList(CResList* pList, CResStruct* pStruct, char* szLabel);
    int AddStruct(CResStruct* pStruct, CResList* pList, uint32_t nType);
};

struct CExoLinkedListNode;

struct CServerAIEventNode {
    int SaveNode(CResGFF* pRes, CResStruct* pStruct);
};

struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    uint32_t m_nCount;

    CServerAIEventNode* GetAtPos(CExoLinkedListNode* pPos);
    CServerAIEventNode* GetNext(CExoLinkedListNode*& pPos);
};

struct CServerAIMaster {
    uint8_t m_pad00[0x50];
    CExoLinkedList m_EventQueue;

    int SaveEventQueue(CResGFF* pRes, CResStruct* pStruct);
};

int CServerAIMaster::SaveEventQueue(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct resStruct;
    CResList resList;

    pRes->AddList(&resList, pStruct, "EventQueue");

    if (m_EventQueue.m_nCount > 0) {
        CExoLinkedListNode* pNode = m_EventQueue.m_pHead;
        while (pNode != 0) {
            CServerAIEventNode* pEvent = m_EventQueue.GetAtPos(pNode);
            pRes->AddStruct(&resStruct, &resList, 0);
            pEvent->SaveNode(pRes, &resStruct);
            m_EventQueue.GetNext(pNode);
        }
    }

    return 1;
}
