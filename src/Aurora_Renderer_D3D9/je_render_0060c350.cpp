// Function: je_render_0060c350
// Address:  0x0060c350 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:46.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060c350
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0060C350, 84 bytes, ret 0x4) that detaches a renderer node from its current list and optionally attaches it to a new list, returning `this` in EAX. Struct offsets: `Node+0x00` holds `m_pList` (`NodeList*`); `NodeList` follows the Aurora dynamic array layout with `m_pData` (`Node**`) at `+0x00`, `m_nNum` (`int32_t`) at `+0x04`, and `m_nArraySize` (`int32_t`) at `+0x08`. ABI and codegen: `Remove(Node* const&)` (`je_render_005ab220`) takes a const reference to a pointer, so passing the rvalue `this` causes MSVC .NET 2003 to reserve a 4-byte stack slot (`push ecx`), load its address (`lea eax, [esp+0x8]; push eax`), and spill `edi` into `[esp+0xc]` right before the call. `NodeList::Add(this)` is inlined, calling `Reallocate` (`je_render_0059a2d0`) when `m_nNum == m_nArraySize` with `m_nArraySize * 2` (`add eax, eax`) or `8` if capacity is zero, then writing `m_pData[m_nNum] = this` and incrementing `m_nNum`. Edge cases: null `m_pList` skips removal; null `pList` clears `m_pList` without adding.
 */

#include "je_common.h"

struct Node;

struct NodeList {
    Node** m_pData;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Remove(Node* const& item);
    void Reallocate(int32_t newSize);

    void Add(Node* item) {
        if (m_nNum == m_nArraySize) {
            Reallocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8);
        }
        m_pData[m_nNum++] = item;
    }
};

struct Node {
    NodeList* m_pList;

    Node* sub_0060c350(NodeList* pList);
};

Node* Node::sub_0060c350(NodeList* pList) {
    if (m_pList != 0) {
        m_pList->Remove(this);
    }
    m_pList = pList;
    if (pList != 0) {
        pList->Add(this);
    }
    return this;
}
