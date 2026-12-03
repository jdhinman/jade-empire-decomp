// Function: je_render_00614ac0
// Address:  0x00614ac0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:57:34.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614ac0
/*
 * Notes:
 * Purpose: returns a one-byte flag stored at +0x4c of an Aurora render object (Aurora_Renderer_D3D9.cpp). Inputs: `this` in ECX. Output: the byte in AL; the caller must treat it as a byte (EAX upper bits are not defined by this function). Side effects: none. Invariant: the flag lives at +0x4c, so changes to the owning layout before that offset break it. Compiler note: under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy a byte-typed member load returns through AL with no extension, which is why the return type has to be uint8_t, not int or uint32_t.
 */

struct AuroraRenderSubObject {
    uint8_t m_pad00[0x4c];
    uint8_t m_flag4c;
};

uint8_t __fastcall sub_00614ac0(AuroraRenderSubObject* self)
{
    return self->m_flag4c;
}
