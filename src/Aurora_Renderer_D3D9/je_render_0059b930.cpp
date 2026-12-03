// Function: je_render_0059b930
// Address:  0x0059b930 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:59.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b930
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall registration method (VA 0x0059B930, 141 bytes, 0 stack arguments, callee `this` passed in ECX and preserved in ESI). First invokes the __cdecl helper je_render_0059b790(this) (caller cleans 4 bytes via add esp, 0x4), then inspects the 1-byte classification flag at offset +0xA5 of the render node object (cmp BYTE PTR [esi+0xA5], 0). Depending on whether the flag is non-zero or zero, it appends `this` to one of two global BioWare-style dynamic pointer arrays (layout: +0x00 RenderNode** m_pElements, +0x04 int32_t m_nCount, +0x08 int32_t m_nCapacity). Each branch inlines RenderNodeArray::Add: when m_nCount equals m_nCapacity, it grows the backing store via the __thiscall allocator je_render_0059a2d0, doubling m_nCapacity (add eax, eax) or starting at an initial capacity of 8 when m_nCapacity is 0, then stores `this` at m_pElements[m_nCount] and increments m_nCount by 1. ABI/codegen notes: defining sub_0059b930 as a non-static member function produces the required __thiscall ABI without the reserved keyword; MSVC duplicates the epilogue (pop esi; ret) across both if/else branches and naturally assigns ECX/EAX in the first branch and EAX/EDX in the second, while Pentium 4 tuning emits add DWORD PTR ds:<addr>, 0x1 instead of inc. Edge cases: any non-zero byte at +0xA5 selects the first list; initial allocation size is 8 pointers; no null check is performed on `this` or on the buffer pointer returned by Allocate.
 */

#include "je_common.h"

struct RenderNode;

extern "C" void __cdecl je_render_0059b790(RenderNode* node);

struct RenderNodeArray {
    RenderNode** m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t newCapacity);

    void Add(RenderNode* node) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pElements[m_nCount] = node;
        m_nCount++;
    }
};

extern RenderNodeArray g_arrListA;
extern RenderNodeArray g_arrListB;

struct RenderNode {
    uint8_t m_pad00[0xA5];
    uint8_t m_bFlag;

    void sub_0059b930();
};

void RenderNode::sub_0059b930() {
    je_render_0059b790(this);
    if (m_bFlag != 0) {
        g_arrListA.Add(this);
    } else {
        g_arrListB.Add(this);
    }
}
