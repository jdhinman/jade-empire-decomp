// Function: je_render_005ef260
// Address:  0x005ef260 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:18:52.554Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef260
/*
 * Notes:
 * Subsystem & Role:
 * `CAuroraRenderer::GetViewportBounds` (`Aurora_Renderer_D3D9.cpp`, VA `0x005ef260`, 51 bytes) is a `__thiscall` getter on the Aurora D3D9 renderer/context class that copies four contiguous 32-bit state fields (`+0x330` through `+0x33C`) out through caller-supplied pointers.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CAuroraRenderer*` instance.
 *   - `+0x330`: `int m_nViewportX` — first 32-bit output component.
 *   - `+0x334`: `int m_nViewportY` — second 32-bit output component.
 *   - `+0x338`: `int m_nViewportWidth` — third 32-bit output component.
 *   - `+0x33C`: `int m_nViewportHeight` — fourth 32-bit output component.
 * - `int* pX` (`[esp+0x4]`), `int* pY` (`[esp+0x8]`), `int* pWidth` (`[esp+0xC]`), `int* pHeight` (`[esp+0x10]`): four non-null output pointers (`ret 0x10`).
 * 
 * Algorithm & Edge Cases:
 * 1. Reads each 32-bit field sequentially from `this+0x330..+0x33C` and writes it to the corresponding output pointer.
 * 2. Performs no null-pointer validation; callers must pass four valid writable 32-bit addresses. No heap, global, or D3D device side effects.
 * 
 * Compiler Codegen:
 * Leaf function with zero stack frame or callee-saved pushes; MSVC 7.1 (`/O2`) uses `eax` and `edx` for the first three loads/stores, then reuses `ecx` (dead after reading `[ecx+0x33C]`) for the fourth output pointer `[esp+0x10]` before `ret 0x10`.
 */

#include "je_common.h"

class CAuroraRenderer {
public:
    uint8_t m_pad00[0x330];
    int m_nViewportX;      // +0x330
    int m_nViewportY;      // +0x334
    int m_nViewportWidth;  // +0x338
    int m_nViewportHeight; // +0x33C

    void GetViewportBounds(int* pX, int* pY, int* pWidth, int* pHeight);
};

void CAuroraRenderer::GetViewportBounds(int* pX, int* pY, int* pWidth, int* pHeight) {
    *pX = m_nViewportX;
    *pY = m_nViewportY;
    *pWidth = m_nViewportWidth;
    *pHeight = m_nViewportHeight;
}
