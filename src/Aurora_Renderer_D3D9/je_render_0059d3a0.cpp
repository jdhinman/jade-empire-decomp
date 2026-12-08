// Function: je_render_0059d3a0
// Address:  0x0059d3a0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T19:55:10.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d3a0
/*
 * Notes:
 * Purpose: tiny boolean query on a render-side object (TU Aurora_Renderer_D3D9.cpp), returning the low bit of a 32-bit flags/state word stored at offset 0x12c. ABI: non-static member function, so MSVC uses __thiscall with the object pointer in ECX; no stack arguments (plain ret) and the integer result is returned in EAX. Struct layout: 0x12c bytes of leading state (pointers/subobjects in the real class) followed by the flags word; the exact field name is unknown, but it is a 32-bit integer whose bit 0 acts as a boolean (likely visibility/enabled/dirty). Codegen: because the function only loads, masks and returns, MSVC emits one displacement load (mod=10 disp32 encoding), one and-immediate and ret - /GS adds no cookie since there are no locals or buffers. Invariants: the accessor must not be inlined away as a no-op; it is a stable read-only getter, safe to call on any fully constructed object. Edge cases: all other bits of the word are preserved to the caller only through the mask result, i.e. the function deliberately reports bit 0 alone.
 */

struct CAuroraRenderObject
{
    unsigned char m_pad[0x12c];
    unsigned int  m_flags;

    int IsVisible();
};

int CAuroraRenderObject::IsVisible()
{
    return m_flags & 1;
}
