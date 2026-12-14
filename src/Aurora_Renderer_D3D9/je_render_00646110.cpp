// Function: je_render_00646110
// Address:  0x00646110 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:43:32.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646110
/*
 * Notes:
 * CRenderNodeList::~CRenderNodeList is the Dinkumware MSVC 7.1 std::list-style doubly-linked list destructor (`_Tidy`) used in Aurora_Renderer_D3D9.cpp.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CRenderNodeList*` with standard MSVC 7.1 `std::list` layout: `+0x00` allocator base/pad (`4` bytes), `+0x04` `RenderListNode* m_pHead` (circular sentinel head node, where `m_pHead->m_pNext` at `+0x00` is `begin()`), and `+0x08` `uint32_t m_nSize` (element count).
 * - `RenderListIterator`: 4-byte iterator wrapper with user-defined constructors wrapping `RenderListNode*`.
 * 
 * Behavior & Side Effects:
 * - Calls `EraseRange(begin(), end())` (`0x00645AA0`), passing `m_pHead->m_pNext` and `m_pHead` to destroy and unlink every element node in the list.
 * - Releases the sentinel head node `m_pHead` via `operator delete` (`0x006B2306`).
 * - Zeroes both `m_pHead` (`+0x04`) and `m_nSize` (`+0x08`).
 * - Caller invariant: `m_pHead` must be non-null upon entry.
 * 
 * Codegen Notes:
 * - Because `RenderListIterator` defines user constructors, MSVC 7.1 returns it via a hidden sret stack pointer (`push ecx` reserves the 4-byte return temp, `lea eax, [esp+0xC]` passes its address to `EraseRange`), matching all 21 instructions exactly.
 */

#include "je_common.h"

struct RenderListNode {
    RenderListNode* m_pNext;
    RenderListNode* m_pPrev;
};

struct RenderListIterator {
    RenderListNode* m_pNode;
    RenderListIterator() {}
    RenderListIterator(RenderListNode* pNode) : m_pNode(pNode) {}
};

class CRenderNodeList {
public:
    uint32_t m_nAllocatorPad;
    RenderListNode* m_pHead;
    uint32_t m_nSize;

    RenderListIterator EraseRange(RenderListIterator itFirst, RenderListIterator itLast);
    ~CRenderNodeList();
};

CRenderNodeList::~CRenderNodeList() {
    EraseRange(RenderListIterator(m_pHead->m_pNext), RenderListIterator(m_pHead));
    operator delete(m_pHead);
    m_pHead = 0;
    m_nSize = 0;
}
