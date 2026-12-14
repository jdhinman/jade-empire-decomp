// Function: je_render_00646d50
// Address:  0x00646d50 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:43:34.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646d50
/*
 * Notes:
 * Role & Subsystem: Doubly-linked list teardown helper (MSVC 7.1 Dinkumware std::list::_Tidy / destructor core) in Aurora_Renderer_D3D9.cpp (VA 0x00646D50, 46 bytes), called from renderer cleanup code at 0x00647650. Erases all list elements, frees the sentinel head node, and resets head and size fields to zero.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, 0 stack args). CSceneNodeList follows the standard VC7.1 std::list memory layout: allocator base/padding at +0x00 (4 bytes), sentinel head node pointer m_pHead (_Myhead) at +0x04, and element count m_nSize (_Mysize) at +0x08. Each CSceneListNode starts with m_pNext at +0x00 and m_pPrev at +0x04.
 * 
 * Algorithm, Side Effects & Edge Cases: Loads m_pHead (+0x04) as end() and m_pHead->m_pNext as begin(), then calls Erase(begin(), end()) (0x006459E0) to destroy and deallocate every element node. Reloads m_pHead (+0x04) after Erase and frees the sentinel node via cdecl ::operator delete (0x006B450D). Finally zeroes both m_pHead (+0x04) and m_nSize (+0x08). Assumes m_pHead is non-null prior to teardown.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 reserves a 4-byte stack slot (`push ecx`) for the discarded 4-byte CSceneListIterator struct returned by value via hidden pointer (`lea eax, [esp+0xC]; push eax`), passes `last` then `first`, cleans up the cdecl `operator delete` call with `add esp, 4`, and reuses `xor eax, eax` to clear both `+0x04` and `+0x08`.
 */

#include "je_common.h"

struct CSceneListNode {
    CSceneListNode* m_pNext;
    CSceneListNode* m_pPrev;
};

struct CSceneListIterator {
    CSceneListNode* m_pNode;
};

class CSceneNodeList {
public:
    uint32_t m_nAllocator;
    CSceneListNode* m_pHead;
    uint32_t m_nSize;

    CSceneListIterator Erase(CSceneListIterator itFirst, CSceneListIterator itLast);
    void Tidy();
};

void CSceneNodeList::Tidy() {
    CSceneListIterator itFirst;
    itFirst.m_pNode = m_pHead->m_pNext;
    CSceneListIterator itLast;
    itLast.m_pNode = m_pHead;
    Erase(itFirst, itLast);
    ::operator delete(m_pHead);
    m_pHead = 0;
    m_nSize = 0;
}
