// Function: je_render_0064a4c0
// Address:  0x0064a4c0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:57:45.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a4c0
/*
 * Notes:
 * Purpose: returns the uint32 stored at +0x28 of an Aurora render object (Aurora_Renderer_D3D9.cpp). Inputs: `this` in ECX. Output: the value in EAX. Side effects: none. Invariant: the field offset is 0x28, so any layout change before it breaks this getter. It is a trivial accessor; with its siblings at +0x4c (byte) and +0x8/+0x10 it shows the render object's field-access pattern: dword and byte loads and one address-of, each emitted as a single instruction under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy.
 */

struct AuroraRenderSubObject {
    uint8_t m_pad00[0x28];
    uint32_t m_field28;
};

uint32_t __fastcall sub_0064a4c0(AuroraRenderSubObject* self)
{
    return self->m_field28;
}
