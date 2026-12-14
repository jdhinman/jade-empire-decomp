// Function: je_render_00646060
// Address:  0x00646060 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:43:27.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646060
/*
 * Notes:
 * Role & Subsystem:
 * MSVC 7.1 `std::list<T>::_Tidy` / destructor teardown routine (`CAuroraLinkedList::DestroyList`, `Aurora_Renderer_D3D9.cpp`), invoked by `0x00646b40` to release all nodes and the circular sentinel head of a Dinkumware `std::list` container in the D3D9 renderer subsystem.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, zero stack arguments, plain `ret`) on a 12-byte Dinkumware `std::list` layout:
 * - `this + 0x00`: 4-byte allocator base padding (empty base / `_Alval` + `_Alnod` alignment).
 * - `this + 0x04`: `AuroraListNode* m_pHead` (`_Myhead`) — circular sentinel node whose first field (`[m_pHead+0x00]`) is `_Next` (`begin()`).
 * - `this + 0x08`: `unsigned int m_nSize` (`_Mysize`) — element count.
 * 
 * Algorithm & Side Effects:
 * Reserves a 4-byte temporary `AuroraListIterator` return slot on the stack (`push ecx`), invokes `EraseRange(begin(), end())` at `0x00645590` passing `m_pHead` as `end()`, `m_pHead->m_pNext` as `begin()`, and the stack temporary address as the hidden `sret` pointer to destroy and free every element node. Reloads `m_pHead` and frees the sentinel node via global `operator delete` (`0x006b450d`), then zeroes both `m_pHead` and `m_nSize` (`xor eax, eax`). Assumes `m_pHead` is non-null prior to teardown.
 * 
 * Compiler Codegen:
 * Because `AuroraListIterator` defines user constructors (non-POD), MSVC 7.1 `/O2 /Oy` returns it via a hidden `sret` pointer (`lea eax, [esp+0xc]; push eax`) rather than in `EAX`, using `push ecx`/`pop ecx` for the 4-byte frame slot.
 */

#include <stdlib.h>

struct AuroraListNode {
    AuroraListNode* m_pNext;
    AuroraListNode* m_pPrev;
};

struct AuroraListIterator {
    AuroraListNode* m_pNode;
    AuroraListIterator() {}
    AuroraListIterator(AuroraListNode* pNode) : m_pNode(pNode) {}
};

class CAuroraLinkedList {
public:
    unsigned char m_allocatorPad[4];
    AuroraListNode* m_pHead;
    unsigned int m_nSize;

    AuroraListIterator EraseRange(AuroraListIterator itFirst, AuroraListIterator itLast);
    void DestroyList();
};

void CAuroraLinkedList::DestroyList() {
    EraseRange(AuroraListIterator(m_pHead->m_pNext), AuroraListIterator(m_pHead));
    operator delete(m_pHead);
    m_pHead = 0;
    m_nSize = 0;
}
