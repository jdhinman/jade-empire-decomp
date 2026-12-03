// Function: je_render_00613d10
// Address:  0x00613d10 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:11:02.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613d10
/*
 * Notes:
 * sub_00613d10 (0x00613d10, Aurora_Renderer_D3D9.cpp) is a 130-byte __cdecl factory function (1 stack argument owner at [esp+4], plain ret; called by je_render_00629160) that allocates a 0x24-byte RenderNode via operator new (0x006b27aa), runs its inlined default constructor, assigns m_pOwner (+0x00) and resets m_nState (+0x04) to 0, appends the pointer to a global dynamic array (RenderNodeList: m_pElements, m_nCount, m_nCapacity), and returns the new node. The RenderNode constructor initializes fields in body-statement order: +0x00=0, +0x04=-1, +0x14=0x7A120 (500000), +0x08=0, +0x0C=0, +0x10=0, uint16_t +0x18=0, +0x1C=0, +0x20=0. When m_nCount == m_nCapacity, the list grows via Grow(m_nCapacity ? m_nCapacity * 2 : 8) (0x0059a2d0) before storing at m_pElements[m_nCount] and incrementing m_nCount. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, operator new emits the standard null check before the inlined constructor and ECX stays zeroed across the stores, matching all 40 instructions identically.
 */

#include "je_common.h"

struct RenderNode {
    void* m_pOwner;
    int32_t m_nState;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nTimeout;
    uint16_t m_nFlags;
    uint16_t pad1A;
    uint32_t m_nField1C;
    uint32_t m_nField20;

    RenderNode() {
        m_pOwner = 0;
        m_nState = -1;
        m_nTimeout = 500000;
        m_nField08 = 0;
        m_nField0C = 0;
        m_nField10 = 0;
        m_nFlags = 0;
        m_nField1C = 0;
        m_nField20 = 0;
    }
};

struct RenderNodeList {
    RenderNode** m_pElements;
    uint32_t m_nCount;
    uint32_t m_nCapacity;

    void Grow(uint32_t newCapacity);
};

extern RenderNodeList g_renderNodeList;

RenderNode* __cdecl sub_00613d10(void* owner) {
    RenderNode* node = new RenderNode();
    node->m_pOwner = owner;
    node->m_nState = 0;

    if (g_renderNodeList.m_nCount == g_renderNodeList.m_nCapacity) {
        g_renderNodeList.Grow(g_renderNodeList.m_nCapacity != 0 ? g_renderNodeList.m_nCapacity * 2 : 8);
    }
    g_renderNodeList.m_pElements[g_renderNodeList.m_nCount] = node;
    g_renderNodeList.m_nCount++;

    return node;
}
