// Function: je_render_006466b0
// Address:  0x006466b0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:05.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006466b0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall reset method (VA 0x006466B0, 87 bytes, 34 instructions, this in ECX, 0 stack args) on a D3D9 renderer object. Purpose: clears all tracked entries in an embedded std::list, notifies/resets an embedded subobject with index 9 and the cleared list's end() iterator, and restores two state flags to 1. Struct layout: +0x00 is a 4-byte header/vptr field; +0x04..+0x0F is a 12-byte Dinkumware std::list (+0x04 allocator storage, +0x08 _Myhead sentinel pointer, +0x0C _Mysize); +0x10..+0x1F is a 16-byte embedded subobject whose __thiscall method je_render_00646010(int32_t, const iterator&) is called; +0x20 and +0x24 are 32-bit flags set to 1. Codegen & ABI rationale: std::list::clear() inlines node unlinking (_Myhead->_Next/_Prev = _Myhead, _Mysize = 0) and loops freeing nodes with __cdecl operator delete (je_crt_006b450d), using a 2-byte mov edi, edi loop-top alignment NOP. Passing m_list.end() by const reference materializes the 4-byte iterator temporary in the stack slot allocated by push ecx, with lea ecx, [esp+0x4] pushed before 9 and initialized via mov [esp+0xc], eax. Edge cases: when the list is already empty (_Myhead->_Next == _Myhead), the loop exits immediately without freeing nodes while still invoking je_render_00646010(9, m_list.end()) and setting +0x20/+0x24 to 1; assumes _Myhead at +0x08 is non-null.
 */

#include "je_common.h"
#include <list>

struct SubObj {
    uint32_t data[4];
    void Call(int32_t a, const std::list<void*>::iterator& it);
};

struct RendererObj {
    uint32_t field00;
    std::list<void*> m_list;
    SubObj m_sub;
    uint32_t m_flag20;
    uint32_t m_flag24;

    void sub_006466b0();
};

void RendererObj::sub_006466b0() {
    m_list.clear();
    m_sub.Call(9, m_list.end());
    m_flag20 = 1;
    m_flag24 = 1;
}
