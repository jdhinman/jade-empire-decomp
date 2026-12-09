// Function: je_crt_00643d10
// Address:  0x00643d10 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:39:04.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643d10
/*
 * Notes:
 * Closes every Win32 `HANDLE` currently stored in a global Dinkumware red-black tree map (`std::map<unsigned int, HANDLE>`) and then clears the map back to an empty state.
 * 
 * Globals and layout:
 * - `g_HandleMap`: global `CHandleMap` (`std::_Tree` layout at 0x007ee66c) with sentinel head node pointer `m_pHead` at `+0x04` (0x007ee670) and element count `m_nSize` at `+0x08` (0x007ee674).
 * - `CHandleMapNode`: 24-byte Dinkumware RB-tree node with `m_pLeft` (`+0x00`), `m_pParent` (`+0x04`), `m_pRight` (`+0x08`), `m_nKey` (`+0x0c`), `m_hValue` (`+0x10`), `m_nColor` (`+0x14`), and `m_bIsNil` (`+0x15`).
 * - `CloseHandle`: Win32 `__declspec(dllimport)` API called indirectly via IAT pointer (`0x006e10d4`).
 * 
 * Algorithm and side effects:
 * - Returns immediately if `g_HandleMap.m_nSize == 0`.
 * - Otherwise starts at `g_HandleMap.m_pHead->m_pLeft` (`begin()`) and walks in-order until reaching `g_HandleMap.m_pHead` (`end()`), calling `CloseHandle(it.m_pNode->m_hValue)` on each node and advancing via the inlined Dinkumware `_Tree::iterator::_Inc()` traversal (`TreeMin` on the right child if non-nil, else ascending parent links while on the right branch).
 * - Calls `g_HandleMap.EraseSubtree(g_HandleMap.m_pHead->m_pParent)` (`std::_Tree::_Erase` at 0x006435d0) and resets `m_pHead`'s parent/left/right pointers to itself and `m_nSize` to `0`.
 * 
 * Compiler codegen notes:
 * - Writing `g_HandleMap.m_pHead != it.m_pNode` matches `cmp eax, esi`, and encapsulating the increment in `CHandleIter::Inc()` causes MSVC 7.1 to load `m_pLeft` through `esi` (`mov eax, [esi]`) inside `TreeMin` while hoisting the `CloseHandle` IAT address into `edi` across the loop.
 */

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct CHandleMapNode {
    CHandleMapNode* m_pLeft;
    CHandleMapNode* m_pParent;
    CHandleMapNode* m_pRight;
    unsigned int m_nKey;
    void* m_hValue;
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

struct CHandleMap {
    unsigned int m_nPad00;
    CHandleMapNode* m_pHead;
    unsigned int m_nSize;

    void EraseSubtree(CHandleMapNode* pRoot);
};

extern CHandleMap g_HandleMap;

static inline CHandleMapNode* TreeMin(CHandleMapNode* pNode) {
    while (!pNode->m_pLeft->m_bIsNil) {
        pNode = pNode->m_pLeft;
    }
    return pNode;
}

struct CHandleIter {
    CHandleMapNode* m_pNode;

    void Inc() {
        if (!m_pNode->m_bIsNil) {
            if (!m_pNode->m_pRight->m_bIsNil) {
                m_pNode = TreeMin(m_pNode->m_pRight);
            } else {
                CHandleMapNode* pParent;
                while (!(pParent = m_pNode->m_pParent)->m_bIsNil && m_pNode == pParent->m_pRight) {
                    m_pNode = pParent;
                }
                m_pNode = pParent;
            }
        }
    }
};

void CloseAllTrackedHandles() {
    if (g_HandleMap.m_nSize == 0) {
        return;
    }

    CHandleIter it;
    it.m_pNode = g_HandleMap.m_pHead->m_pLeft;
    while (g_HandleMap.m_pHead != it.m_pNode) {
        CloseHandle(it.m_pNode->m_hValue);
        it.Inc();
    }

    g_HandleMap.EraseSubtree(g_HandleMap.m_pHead->m_pParent);
    g_HandleMap.m_pHead->m_pParent = g_HandleMap.m_pHead;
    g_HandleMap.m_nSize = 0;
    g_HandleMap.m_pHead->m_pLeft = g_HandleMap.m_pHead;
    g_HandleMap.m_pHead->m_pRight = g_HandleMap.m_pHead;
}
