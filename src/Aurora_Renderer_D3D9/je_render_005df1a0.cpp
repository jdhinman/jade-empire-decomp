// Function: je_render_005df1a0
// Address:  0x005df1a0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:31:57.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df1a0
/*
 * Notes:
 * CAuroraSceneViewport::SetViewportRect (Aurora_Renderer_D3D9.cpp) updates a D3D9 scene/camera viewport rectangle while clamping width and height to a minimum of 1 pixel.
 * 
 * Parameters and struct layout:
 * - Uses __thiscall (this pointer in ECX, four 32-bit signed integer stack parameters cleaned via ret 0x10).
 * - nX (int): Viewport left origin stored directly into m_nViewportX at offset +0x2B4.
 * - nY (int): Viewport top origin stored directly into m_nViewportY at offset +0x2B8.
 * - nWidth (int): Requested viewport width; stored at m_nViewportWidth (+0x2BC) after clamping to >= 1.
 * - nHeight (int): Requested viewport height; stored at m_nViewportHeight (+0x2C0) after clamping to >= 1.
 * 
 * Algorithm and side effects:
 * - Writes nX and nY unconditionally to +0x2B4 and +0x2B8.
 * - Tests nWidth > 0; if non-positive, substitutes 1 before writing +0x2BC.
 * - Tests nHeight > 0; if non-positive, substitutes 1 before writing +0x2C0.
 * - No device state or dirty flags are modified by this setter; downstream render passes consume the stored bounds.
 * 
 * Edge cases and invariants:
 * - Signed comparisons ensure both zero and negative widths or heights clamp safely to 1, preventing degenerate zero-area D3D9 viewports or division-by-zero in aspect-ratio calculations.
 * - Negative or arbitrary nX/nY origins are stored without clamping.
 * 
 * Compiler codegen details:
 * - MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) schedules the store of nY (`[ecx+0x2b8]`) between `test eax, eax` and `jg` for nWidth, and compiles each conditional clamp as `test eax, eax; jg skip; mov eax, 1`.
 */

#include "je_common.h"

class CAuroraSceneViewport {
public:
    unsigned char m_pad000[0x2B4];
    int m_nViewportX;
    int m_nViewportY;
    int m_nViewportWidth;
    int m_nViewportHeight;

    void SetViewportRect(int nX, int nY, int nWidth, int nHeight);
};

void CAuroraSceneViewport::SetViewportRect(int nX, int nY, int nWidth, int nHeight) {
    m_nViewportX = nX;
    m_nViewportY = nY;
    m_nViewportWidth = (nWidth > 0) ? nWidth : 1;
    m_nViewportHeight = (nHeight > 0) ? nHeight : 1;
}
