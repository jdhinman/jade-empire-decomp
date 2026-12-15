// Function: je_render_005e03f0
// Address:  0x005e03f0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:37:50.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e03f0
/*
 * Notes:
 * Copies a pair of 16-byte `Vector4` parameters (such as primary and secondary RGBA colors or shader constants) into an Aurora D3D9 renderer state object (`CAurMaterialState::SetColorPair`, `Aurora_Renderer_D3D9.cpp`, VA 0x005e03f0, 69 bytes, __thiscall void).
 * 
 * Parameters & layout:
 * - `this` (ECX): Renderer state object storing two contiguous 16-byte `Vector4` fields: `m_vPrimaryColor` at +0x2e4..+0x2f3 and `m_vSecondaryColor` at +0x2f4..+0x303.
 * - `vPrimary` ([esp+4]): `const Vector4&` copied into `m_vPrimaryColor`.
 * - `vSecondary` ([esp+8]): `const Vector4&` copied into `m_vSecondaryColor`.
 * 
 * Algorithm & edge cases:
 * - Performs two unconditional 16-byte POD struct assignments (4 DWORD loads/stores each) with no null-pointer checks (reference parameters are assumed valid) and no other state mutation.
 * 
 * Codegen details:
 * - MSVC 7.1 `/O2` computes `lea eax, [ecx+0x2e4]` and saves `esi` to copy the first 16-byte `Vector4` in 4 DWORD transfers (reusing `edx` for the 4th DWORD), then advances `ecx` directly (`add ecx, 0x2f4`) and copies the second `Vector4` using `edx`/`eax` before `pop esi; ret 8`.
 */

#include "je_common.h"

class CAurMaterialState {
public:
    unsigned char m_pad000[0x2e4];
    Vector4 m_vPrimaryColor;
    Vector4 m_vSecondaryColor;

    void SetColorPair(const Vector4& vPrimary, const Vector4& vSecondary);
};

void CAurMaterialState::SetColorPair(const Vector4& vPrimary, const Vector4& vSecondary) {
    m_vPrimaryColor = vPrimary;
    m_vSecondaryColor = vSecondary;
}
