// Function: je_render_005a0830
// Address:  0x005a0830 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:32:04.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0830
/*
 * Notes:
 * CAuroraMaterialState::SetColor (Aurora_Renderer_D3D9.cpp, 0x005a0830) updates a 16-byte 4-component Vector4 field at offset 0x84 of the renderer material/state object and returns the updated value by value.
 * 
 * Parameters & Key Fields (this in ECX, 5 stack DWORDs cleaned via ret 0x14):
 * - hidden SRET pointer ([esp+0x4] on entry): caller-allocated 16-byte Vector4 destination buffer returned in EAX.
 * - vColor (Vector4 by value, [esp+0x8..0x17] on entry): four 32-bit components (x, y, z, w) passed directly on the stack.
 * - +0x84 (Vector4 m_vColor): 16-byte target field stored in the renderer state object.
 * 
 * Algorithm & Side Effects:
 * Copies all four 32-bit components of vColor into this->m_vColor (at this+0x84..0x93) and then writes the same four components into the caller's SRET output buffer, returning the SRET pointer in EAX. No branches, heap allocations, or global side effects occur.
 * 
 * Codegen Notes:
 * Passing and returning a 16-byte POD Vector4 by value causes MSVC 7.1 (/O2) to load all four DWORDs into ECX, EDX, ESI, and EDI once, store them sequentially into [eax+0..0xC] (where EAX = this + 0x84), and immediately reuse the same four registers to populate the SRET buffer via EBX without reloading from memory.
 */

#include "je_common.h"

class CAuroraMaterialState {
public:
    unsigned char m_pad00[0x84];
    Vector4 m_vColor;

    Vector4 SetColor(Vector4 vColor);
};

Vector4 CAuroraMaterialState::SetColor(Vector4 vColor) {
    m_vColor = vColor;
    return m_vColor;
}
