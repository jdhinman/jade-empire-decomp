// Function: je_ai_004ddb70
// Address:  0x004ddb70 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T14:12:13.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004ddb70
/*
 * Notes:
 * CPathMgr::RemoveNode removes the first node matching the 16-bit key from the CExoLinkedList stored at CPathMgr+0x14 and reports whether a removal happened. It walks the list with GetNext(&iter), retrieves the old node's data through GetAtPos, and only deletes when CheckNode(data, data == head) returns 1, meaning the node is allowed to be removed with the head-comparison flag. On acceptance Remove unlinks the node, Cleanup releases owned resources, and free returns the memory. The helper methods are __thiscall on CNodeList and CheckNode is a __thiscall CPathMgr method; wId arrives on the stack (ret 4). The inline First() helper acts as a head-payload accessor and explains the separate reload of m_pHead in the generated code.
 */

#include "je_common.h"

extern "C" void __cdecl free(void* pBlock);

struct CData;

struct CListNode {
    CListNode* m_pPrev;             // +0x0
    CListNode* m_pNext;             // +0x4
    CData* m_pData;                 // +0x8
};

struct CNodeList {
    CListNode* m_pHead;             // +0x0
    CListNode* m_pTail;             // +0x4
    int m_nCount;                   // +0x8
    CData* Next(CListNode** ppNode);  // sub_654BC0
    CData* GetData(CListNode* pNode); // sub_654B90
    CData* Remove(CListNode* pNode);  // sub_654C40
    CData* First() { return m_pHead == 0 ? 0 : m_pHead->m_pData; }
};

struct CData {
    int32_t m_nId;                  // +0x0
    char m_pad1[4];
    void* m_p8;                     // +0x8
    char m_pad2[0x64 - 0xc];
    uint16_t m_w64;                 // +0x64
    char m_pad3[2];
    uint32_t m_dw68;                // +0x68
    void Cleanup();                 // sub_4da410
};

struct CPathMgr {
    char m_pad0[0x14];
    CNodeList m_list;               // +0x14
    int CheckNode(CData* pNode, int bFlag);  // sub_4da860
    int RemoveNode(uint16_t wId);
};

int CPathMgr::RemoveNode(uint16_t wId) {
    CData* pNode = m_list.First();
    CListNode* pIter = m_list.m_pHead;
    int nResult = 0;
    while (pNode) {
        if (pNode->m_w64 == wId) {
            CListNode* pOld = pIter;
            pNode = m_list.Next(&pIter);
            CData* pData = m_list.GetData(pOld);
            CData* pHeadData = m_list.First();
            if (CheckNode(pData, pData == pHeadData) == 1) {
                CData* pRemoved = m_list.Remove(pOld);
                if (pRemoved) {
                    pRemoved->Cleanup();
                    free(pRemoved);
                }
                nResult = 1;
            }
        } else {
            pNode = m_list.Next(&pIter);
        }
    }
    return nResult;
}
