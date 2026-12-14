// Function: je_render_005e15a0
// Address:  0x005e15a0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:36.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e15a0
/*
 * Notes:
 * CAurEmitterNode::GetScaledRangeY (Aurora_Renderer_D3D9.cpp, VA 0x005e15a0, 33 bytes) computes the owner-scaled Y range/extent float by multiplying the parameter block's float at +0x4c by the owning object's scale factor at +0x238 (defaulting to 1.0f when no owner is attached).
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 particle/emitter or render node subsystem (`Aurora_Renderer_D3D9.cpp`). Directly pairs with `GetScaledRangeX` (0x005e1570), which applies the identical owner-scale lookup to the preceding float parameter at offset +0x48.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CAurEmitterNode` instance.
 * - `+0x04` (`m_pParams`): non-null pointer to `CAurEmitterParams`; `+0x4c` (`m_fRangeY`) holds the unscaled Y float parameter.
 * - `+0x38` (`m_pOwner`): nullable pointer to `CAurEmitterOwner`; `+0x238` (`m_fScale`) holds the owner's uniform scale float.
 * - Returns `float` on x87 `ST(0)`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pOwner` (`[ecx+0x38]`) into EAX and tests for null.
 * 2. If non-null, loads `m_pOwner->m_fScale` (`[eax+0x238]`) onto `ST(0)`; otherwise loads `1.0f` from `.rdata` (`0x006e1910`).
 * 3. Loads `m_pParams` (`[ecx+0x4]`) into EAX, multiplies `ST(0)` by `m_pParams->m_fRangeY` (`[eax+0x4c]`), and returns. Pure read-only accessor with no state changes.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Because the ternary expression selects the left operand of the multiplication, MSVC tail-duplicates `mov eax, [ecx+0x4]; fmul DWORD PTR [eax+0x4c]; ret` into both branches and retains the explicit `fld 1.0f; fmul` on the null-owner path.
 */

struct CAurEmitterOwner {
    unsigned char m_pad000[0x238];
    float m_fScale;
};

struct CAurEmitterParams {
    unsigned char m_pad00[0x48];
    float m_fRangeX;
    float m_fRangeY;
};

class CAurEmitterNode {
public:
    unsigned char m_pad00[0x04];
    CAurEmitterParams* m_pParams;
    unsigned char m_pad08[0x30];
    CAurEmitterOwner* m_pOwner;

    float GetScaledRangeY();
};

float CAurEmitterNode::GetScaledRangeY() {
    float fScale = (m_pOwner != 0) ? m_pOwner->m_fScale : 1.0f;
    return fScale * m_pParams->m_fRangeY;
}
