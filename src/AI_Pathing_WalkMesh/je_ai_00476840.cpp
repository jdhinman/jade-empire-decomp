// Function: je_ai_00476840
// Address:  0x00476840 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:53:11.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476840
/*
 * Notes:
 * Resets an AI walkmesh pathfinding search state by draining its open, closed, and result linked node lists back into the pathfinder's node pool and reinitializing search metadata (CPathfinder::ResetSearchState, __thiscall, 1 stack argument, ret 0x4).
 * 
 * Parameters and key fields:
 * - pState (CPathSearchState*): active pathfinding query state:
 *   - +0x00 (CPathNodeList* m_pOpenList): singly-linked list of open search nodes (m_pHead +0x00, m_nCount +0x04).
 *   - +0x04 (CPathNodeList* m_pClosedList): singly-linked list of visited/closed search nodes.
 *   - +0x08 (CPathNodeList* m_pResultList): singly-linked list of output path nodes.
 *   - +0x24 (unsigned char m_bFound): path-found flag, cleared to 0.
 *   - +0x28 (int m_nSteps): iteration/step counter, cleared to 0.
 *   - +0x2C (int m_nState): search state enum, reset to 1 (idle/ready).
 *   - +0x30 / +0x34 (int m_nStartNode / m_nGoalNode): walkmesh node indices, reset to -1.
 * - this+0x00 (CPathNodePool* m_pNodePool): node allocator holding m_pFreeHead (+0x08) and m_nActiveCount (+0x0C).
 * 
 * Algorithm and side effects:
 * 1. For each of m_pOpenList, m_pClosedList, and m_pResultList in turn, loops while m_pHead != 0, popping the head node via PopHead() (advancing m_pHead to pNode->m_pNext and decrementing m_nCount) and returning it to m_pNodePool via FreeNode() (clearing pNode->m_pParent, prepending to m_pFreeHead, and decrementing m_nActiveCount).
 * 2. Clears m_pResultList (m_nCount = 0, m_pHead = 0) and resets m_nStartNode = -1, m_nGoalNode = -1, m_bFound = 0, m_nSteps = 0, and m_nState = 1.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2):
 * Caching each CPathNodeList* in a local pointer before its while loop keeps the active list pointer in ESI and reloads pState from [esp+0x14] after each loop. Keeping 0 in EBX and -1 in EDI lets MSVC reuse both constants across all three loops and the trailing field resets.
 */

struct SPathNode {
    int m_nNodeId;
    SPathNode* m_pParent;
    SPathNode* m_pNext;
};

struct CPathNodeList {
    SPathNode* m_pHead;
    int m_nCount;

    SPathNode* PopHead() {
        SPathNode* pNode = m_pHead;
        if (pNode != 0) {
            m_pHead = pNode->m_pNext;
            m_nCount--;
        }
        return pNode;
    }

    void Clear() {
        m_nCount = 0;
        m_pHead = 0;
    }
};

struct CPathNodePool {
    unsigned char m_pad00[0x08];
    SPathNode* m_pFreeHead;
    int m_nActiveCount;

    void FreeNode(SPathNode* pNode) {
        pNode->m_pParent = 0;
        pNode->m_pNext = m_pFreeHead;
        m_nActiveCount--;
        m_pFreeHead = pNode;
    }
};

struct CPathSearchState {
    CPathNodeList* m_pOpenList;
    CPathNodeList* m_pClosedList;
    CPathNodeList* m_pResultList;
    unsigned char m_pad0C[0x24 - 0x0C];
    unsigned char m_bFound;
    unsigned char m_pad25[3];
    int m_nSteps;
    int m_nState;
    int m_nStartNode;
    int m_nGoalNode;
};

class CPathfinder {
public:
    CPathNodePool* m_pNodePool;

    void ResetSearchState(CPathSearchState* pState);
};

void CPathfinder::ResetSearchState(CPathSearchState* pState) {
    CPathNodeList* pOpen = pState->m_pOpenList;
    while (pOpen->m_pHead != 0) {
        m_pNodePool->FreeNode(pOpen->PopHead());
    }
    CPathNodeList* pClosed = pState->m_pClosedList;
    while (pClosed->m_pHead != 0) {
        m_pNodePool->FreeNode(pClosed->PopHead());
    }
    CPathNodeList* pResult = pState->m_pResultList;
    while (pResult->m_pHead != 0) {
        m_pNodePool->FreeNode(pResult->PopHead());
    }
    pState->m_pResultList->Clear();
    pState->m_nStartNode = -1;
    pState->m_nGoalNode = -1;
    pState->m_bFound = 0;
    pState->m_nSteps = 0;
    pState->m_nState = 1;
}
