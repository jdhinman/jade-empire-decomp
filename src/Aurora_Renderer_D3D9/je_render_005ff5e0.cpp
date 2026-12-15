// Function: je_render_005ff5e0
// Address:  0x005ff5e0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:52:59.362Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff5e0
/*
 * Notes:
 * Subsystem & Role:
 * `CAuroraRenderer::SetViewportDimensions` updates the renderer's active viewport width and height in `Aurora_Renderer_D3D9.cpp`, synchronizing both the renderer instance fields and global screen dimension state before applying the hardware viewport via the D3D9/OpenGL-style viewport wrapper.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` method taking `(int nWidth, int nHeight)` (callee cleans 8 bytes via `ret 0x8`).
 * - `CAuroraRenderer` member fields:
 *   - `+0xA0`: `int m_nViewportWidth`
 *   - `+0xA4`: `int m_nViewportHeight`
 * - Global viewport dimensions:
 *   - `g_nViewportWidth` (`0x75b3b0`, default `0x280` = 640)
 *   - `g_nViewportHeight` (`0x75b3b4`, default `0x1E0` = 480)
 * - Calls `extern "C" void AurSetViewport(int nX, int nY, int nWidth, int nHeight)` (`0x5ceb90`, cdecl with `add esp, 0x10`).
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Unconditionally stores `nWidth` and `nHeight` into both `this->m_nViewportWidth` / `this->m_nViewportHeight` and `g_nViewportWidth` / `g_nViewportHeight`.
 * - Skips calling `AurSetViewport` when either `nWidth == 1` or `nHeight == 1` (used as a 1x1 dummy/minimized sentinel).
 * - Otherwise calls `AurSetViewport(0, 0, nWidth ? nWidth : 1, nHeight ? nHeight : 1)`, clamping zero dimensions to 1 to prevent invalid 0-sized viewports.
 * - Using inline ternary expressions in the call arguments causes MSVC 7.1 `/O2` to evaluate the `nHeight` ternary before `nWidth` (right-to-left cdecl argument order), assigning `nHeight` to `eax` and `nWidth` to `edx` for an exact 23-instruction match.
 */

#include "je_common.h"

extern int g_nViewportWidth;
extern int g_nViewportHeight;

extern "C" void AurSetViewport(int nX, int nY, int nWidth, int nHeight);

class CAuroraRenderer {
public:
    unsigned char m_pad00[0xA0];
    int m_nViewportWidth;
    int m_nViewportHeight;

    void SetViewportDimensions(int nWidth, int nHeight);
};

void CAuroraRenderer::SetViewportDimensions(int nWidth, int nHeight) {
    m_nViewportWidth = nWidth;
    m_nViewportHeight = nHeight;
    g_nViewportWidth = nWidth;
    g_nViewportHeight = nHeight;

    if (nWidth != 1 && nHeight != 1) {
        AurSetViewport(0, 0, nWidth ? nWidth : 1, nHeight ? nHeight : 1);
    }
}
