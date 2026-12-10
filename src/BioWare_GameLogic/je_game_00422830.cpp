// Function: je_game_00422830
// Address:  0x00422830 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:43:23.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00422830
/*
 * Notes:
 * CTrackedResource::~CTrackedResource (VA 0x00422830, 102 bytes, BioWare_GameLogic.cpp) unregisters an embedded link node from its parent pointer list and frees an owned heap buffer upon object destruction.
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CTrackedResource` instance (`m_pDataBuffer` at +0x4C, embedded `CLinkNode m_linkNode` at +0x7C storing `CLinkList* m_pParentList`).
 * - `CLinkList`: Dynamic pointer list (`m_pElements` at +0x04, `m_nNum` at +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_linkNode.m_pParentList`. If non-null, runs an inlined `CLinkList::Remove(&m_linkNode)`:
 *    - Scans `m_pElements[0 .. m_nNum - 1]` for `&m_linkNode` (defaulting to `-1` if not found).
 *    - Decrements `m_nNum` and shifts trailing pointers `[nIdx + 1 .. m_nNum]` down by one slot.
 * 2. Checks `m_pDataBuffer` (+0x4C); if non-null, frees it via `operator delete` (0x6b2306).
 * 
 * Modding & Codegen Notes:
 * Inlining `IndexOf` and `Remove` reproduces the exact 16-byte loop alignment padding (`lea esp, [esp+0]`), `pop ecx` single-byte stack cleanup after `operator delete`, and selective `esi`/`edi` callee-save spills guarded by `m_pParentList != 0`.
 */

#include "je_common.h"

struct CLinkNode;

class CLinkList {
public:
    unsigned char m_pad00[0x04];
    CLinkNode** m_pElements;
    int m_nNum;

    __forceinline int IndexOf(CLinkNode* pNode) {
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElements[i] == pNode) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void Remove(CLinkNode* pNode) {
        int nIdx = IndexOf(pNode);
        m_nNum--;
        for (int i = nIdx; i < m_nNum; i++) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }
};

struct CLinkNode {
    CLinkList* m_pParentList;
};

class CTrackedResource {
public:
    unsigned char m_pad00[0x4C];
    char* m_pDataBuffer;
    unsigned char m_pad50[0x2C];
    CLinkNode m_linkNode;

    ~CTrackedResource();
};

CTrackedResource::~CTrackedResource() {
    if (m_linkNode.m_pParentList) {
        m_linkNode.m_pParentList->Remove(&m_linkNode);
    }
    if (m_pDataBuffer) {
        delete m_pDataBuffer;
    }
}
