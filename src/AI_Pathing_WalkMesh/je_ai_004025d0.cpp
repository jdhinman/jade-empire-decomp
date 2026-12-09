// Function: je_ai_004025d0
// Address:  0x004025d0 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:46:09.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004025d0
/*
 * Notes:
 * CServerAIMaster::LoadEventQueue (0x004025d0, 206 B) deserializes the saved AI event queue from a GFF save/module structure into the server AI master's linked list.
 * 
 * Parameters & Layout:
 * - this (CServerAIMaster*): owns a CExoLinkedList m_lEventQueue at offset +0x50.
 * - pRes (CResGFF*): GFF resource reader instance.
 * - pStruct (CResStruct*): parent GFF struct expected to contain a list field named "EventQueue".
 * - CServerAIEventNode (28 bytes / 0x1c): stores calendar day (+0x00), time of day (+0x04), m_oidCaller (+0x08) and m_oidObject (+0x0c) as CObjectID members default-constructed from g_oidInvalid (0xFFFFFFFF), event object ID (+0x10), m_nEventId (+0x14, initialized to 5), and m_pEventData (+0x18, initialized to nullptr).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local CResStruct sEventStruct (-1) and 8-byte aligned CResList sEventList (-1ULL).
 * 2. Calls CResGFF::GetList(&sEventList, pStruct, "EventQueue"). If absent or empty (GetListCount == 0), returns 1 immediately.
 * 3. Loops over i in [0, GetListCount(&sEventList)) using unsigned comparison (jbe/jb). Each iteration heap-allocates a 28-byte CServerAIEventNode via operator new, runs its constructor (default-constructing both CObjectID fields from g_oidInvalid, clearing m_pEventData, setting m_nEventId = 5), fetches the i-th GFF struct element via GetListElement, populates the node via CServerAIEventNode::LoadNode, and appends it via m_lEventQueue.AddTail.
 * 4. Always returns 1 (TRUE).
 * 
 * Codegen & Edge Cases:
 * - The 64-bit m_nListData member inside CResList forces MSVC 7.1 to emit an 8-byte aligned frame (and esp, 0xfffffff8; sub esp, 0x14), placing sEventStruct at [esp+0x10], spilled &m_lEventQueue at [esp+0x14], and sEventList at [esp+0x18].
 * - Default-constructing CObjectID from the global g_oidInvalid reproduces the two distinct global loads into ecx/edx during new CServerAIEventNode. Note that operator new failure is guarded for construction (je skips ctor), though LoadNode and AddTail still receive nullptr if allocation fails.
 */

#include "je_common.h"

extern uint32_t g_oidInvalid;

struct CObjectID {
    uint32_t m_nID;

    CObjectID() : m_nID(g_oidInvalid) {}
};

struct CResStruct {
    uint32_t m_nStructIndex;

    CResStruct() {
        m_nStructIndex = 0xFFFFFFFF;
    }
};

struct CResList {
    uint64_t m_nListData;

    CResList() {
        m_nListData = 0xFFFFFFFFFFFFFFFFULL;
    }
};

class CResGFF {
public:
    int GetList(CResList* pList, CResStruct* pStruct, char* szFieldName);
    uint32_t GetListCount(CResList* pList);
    int GetListElement(CResStruct* pStruct, CResList* pList, uint32_t nIndex);
};

class CServerAIEventNode {
public:
    uint32_t m_nCalendarDay;    // +0x00
    uint32_t m_nTimeOfDay;      // +0x04
    CObjectID m_oidCaller;      // +0x08
    CObjectID m_oidObject;      // +0x0C
    uint32_t m_nEventObjectId;  // +0x10
    uint32_t m_nEventId;        // +0x14
    void* m_pEventData;         // +0x18

    CServerAIEventNode() {
        m_pEventData = 0;
        m_nEventId = 5;
    }

    int LoadNode(CResGFF* pRes, CResStruct* pStruct);
};

class CExoLinkedListNode;

class CExoLinkedList {
public:
    void* m_pHead;
    CExoLinkedListNode* AddTail(void* pObject);
};

class CServerAIMaster {
public:
    uint8_t m_pad00[0x50];
    CExoLinkedList m_lEventQueue; // +0x50

    int LoadEventQueue(CResGFF* pRes, CResStruct* pStruct);
};

int CServerAIMaster::LoadEventQueue(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct sEventStruct;
    CResList sEventList;

    if (pRes->GetList(&sEventList, pStruct, "EventQueue")) {
        for (uint32_t i = 0; i < pRes->GetListCount(&sEventList); i++) {
            CServerAIEventNode* pNode = new CServerAIEventNode;
            pRes->GetListElement(&sEventStruct, &sEventList, i);
            pNode->LoadNode(pRes, &sEventStruct);
            m_lEventQueue.AddTail(pNode);
        }
    }

    return 1;
}
