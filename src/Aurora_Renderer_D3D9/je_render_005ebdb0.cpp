// Function: je_render_005ebdb0
// Address:  0x005ebdb0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:56:59.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebdb0
/*
 * Notes:
 * Purpose: returns the uint32 stored at +0x8 of an Aurora render object (Aurora_Renderer_D3D9.cpp). Inputs: `this` in ECX. Output: the value in EAX. Side effects: none; the function only reads. Invariant: the field offset is 0x8, so changing the owning object's layout before that offset breaks this accessor. It is a trivial getter; it pairs with sub_005ebda0 (+0x10 address-of) in the same class. Compiler note: under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy, a constant-offset load of a member through ECX becomes one mov, and the function body needs no frame.
 */

struct AuroraRenderSubObject {
    uint8_t m_pad00[0x8];
    uint32_t m_field08;
};

uint32_t __fastcall sub_005ebdb0(AuroraRenderSubObject* self)
{
    return self->m_field08;
}
