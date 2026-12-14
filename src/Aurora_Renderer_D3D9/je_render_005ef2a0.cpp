// Function: je_render_005ef2a0
// Address:  0x005ef2a0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:18:48.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef2a0
/*
 * Notes:
 * Four-component rectangle/viewport getter `CAuroraD3D9Renderer::GetViewportRect(int& nX, int& nY, int& nWidth, int& nHeight) const` in the Aurora D3D9 renderer subsystem (`Aurora_Renderer_D3D9.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to the D3D9 renderer object (`__thiscall`, 4 stack arguments cleaned via `ret 0x10`).
 *   - Offset `+0x340`: `int m_nViewportX` — first 32-bit viewport/rect component.
 *   - Offset `+0x344`: `int m_nViewportY` — second 32-bit viewport/rect component.
 *   - Offset `+0x348`: `int m_nViewportWidth` — third 32-bit viewport/rect component.
 *   - Offset `+0x34C`: `int m_nViewportHeight` — fourth 32-bit viewport/rect component.
 * - `nX`, `nY`, `nWidth`, `nHeight` (`[esp+0x4]`, `[esp+0x8]`, `[esp+0xC]`, `[esp+0x10]`): non-null output references receiving the four contiguous 32-bit values in order.
 * 
 * Algorithm and invariants:
 * Reads each of the four consecutive 32-bit fields from `this + 0x340..+0x34C` and writes them directly through the corresponding output reference parameters. No null checks are performed because the parameters are C++ references, and no object state is modified.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy`), the function is a pure leaf routine with zero stack frame and no callee-saved register spills. It reuses `EAX` and `EDX` for the first three loads/stores, then overwrites `ECX` with the fourth output pointer (`[esp+0x10]`) after reading `[ecx+0x34c]` before returning with `ret 0x10`.
 */

class CAuroraD3D9Renderer {
public:
    unsigned char m_pad00[0x340];
    int m_nViewportX;
    int m_nViewportY;
    int m_nViewportWidth;
    int m_nViewportHeight;

    void GetViewportRect(int& nX, int& nY, int& nWidth, int& nHeight) const;
};

void CAuroraD3D9Renderer::GetViewportRect(int& nX, int& nY, int& nWidth, int& nHeight) const {
    nX = m_nViewportX;
    nY = m_nViewportY;
    nWidth = m_nViewportWidth;
    nHeight = m_nViewportHeight;
}
