// Function: je_render_005ef430
// Address:  0x005ef430 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:05:02.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef430
/*
 * Notes:
 * CAurRendererState::SetPrimaryColor (VA 0x005ef430, 43 bytes) is a __thiscall setter in the Direct3D 9 Aurora renderer subsystem (`Aurora_Renderer_D3D9.cpp`) that assigns a 16-byte four-component float vector (such as an RGBA color or shader constant) at offset 0x330 of the owning renderer state object.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the renderer state object (`CAurRendererState`).
 * - `r, g, b, a` (`[esp+0x4]` through `[esp+0x10]`): Four 32-bit IEEE-754 floating-point components (or a by-value 16-byte `Vector4`), cleaned by the callee via `ret 0x10`.
 * - `this + 0x330..0x33c`: Target `Vector4` member (`m_vPrimaryColor`). The immediately adjacent function at VA 0x005ef460 implements the same 4-component setter pattern for the companion `Vector4` at `this + 0x340..0x34c`.
 * 
 * Algorithm and Side Effects:
 * - Copies the four 32-bit stack arguments directly into `this + 0x330`, `this + 0x334`, `this + 0x338`, and `this + 0x33c` with no clamping, normalization, or side effects.
 * 
 * Compiler Codegen:
 * - Because the floats are merely moved from stack arguments to memory without arithmetic, MSVC 7.1 `/O2` avoids x87 `fld`/`fstp` and instead uses integer registers `eax` and `edx` in an interleaved load/store pipeline (`mov eax,[esp+4]; mov edx,[esp+8]; mov [ecx+330h],eax; mov eax,[esp+0Ch]; mov [ecx+334h],edx; ...`), yielding a leaf 9-instruction function with zero frame overhead.
 */

#include "je_common.h"

class CAurRendererState {
public:
    unsigned char m_pad0000[0x330];
    Vector4 m_vPrimaryColor;

    void SetPrimaryColor(float r, float g, float b, float a);
};

void CAurRendererState::SetPrimaryColor(float r, float g, float b, float a) {
    m_vPrimaryColor.x = r;
    m_vPrimaryColor.y = g;
    m_vPrimaryColor.z = b;
    m_vPrimaryColor.w = a;
}
