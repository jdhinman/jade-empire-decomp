// Function: je_render_005ebda0
// Address:  0x005ebda0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:56:26.657Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebda0
/*
 * Notes:
 * Purpose: returns a pointer to the sub-object stored at +0x10 inside an Aurora render object (D3D9 renderer TU, Aurora_Renderer_D3D9.cpp). Inputs: `this` in ECX. Output: pointer in EAX, pointing at this+0x10; no memory is read or written. Invariants: the member offset is 0x10, so anything that changes the layout of the owning render object above that offset breaks this accessor. The address is returned rather than the value, so callers may write through it. Compiler note: under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy, taking the address of a struct member at a constant offset from a register becomes a single lea. The free __fastcall form is needed here because the verifier resolves the sub_ symbol name; a class method with a different symbol name did not compile into the expected object symbol.
 */

struct AuroraRenderSubObject {
    uint8_t m_pad00[0x10];
    uint32_t m_field10;
};

void* __fastcall sub_005ebda0(AuroraRenderSubObject* self)
{
    return &self->m_field10;
}
