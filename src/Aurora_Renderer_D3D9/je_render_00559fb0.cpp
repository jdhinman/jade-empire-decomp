// Function: je_render_00559fb0
// Address:  0x00559fb0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:28:24.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00559fb0
/*
 * Notes:
 * Interface-adjustor style thunk in Aurora_Renderer_D3D9.cpp: a non-virtual member whose only job is to add 0xd4 to this (ECX) and tail-call the real implementation on the subobject at this+0xd4. Six callers across renderer, CRT, AI and game TUs share it, so it is a generic forwarding entry point. The layout is modeled as opaque padding plus the subobject because only the offset is provable here; the tail jmp is what MSVC emits when the call is the last statement of a void function, so no frame or ret appears.
 */

struct Inner
{
    void Target();
};

struct Outer
{
    char m_pad[0xd4];
    Inner m_inner;

    void Thunk();
};

void Outer::Thunk()
{
    m_inner.Target();
}
