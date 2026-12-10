// Function: je_render_005dac80
// Address:  0x005dac80 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:59:40.365Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dac80
/*
 * Notes:
 * Subsystem: Aurora D3D9 viewport and normalized UI coordinate conversion (Aurora_Renderer_D3D9 / CAurViewportRect).
 * Role: CAurViewportRect::SetNormalizedPosition(float fNormX, float fNormY) converts normalized [0..1] horizontal and vertical viewport coordinates into integer pixel coordinates using the active display mode's width and height and stores them into m_nX and m_nY.
 * Parameters and struct layout:
 * - this (ecx): CAurViewportRect with pixel origin m_nX (+0x04), m_nY (+0x08), and pixel dimensions m_nWidth (+0x0C), m_nHeight (+0x10).
 * - fNormX ([esp+0x04]), fNormY ([esp+0x08]): normalized screen coordinates.
 * - Globals: g_nActiveDisplayMode (16-bit index into g_aDisplayModes[], 10-byte CDisplayModeEntry records containing 16-bit m_nWidth at +0x00 and m_nHeight at +0x02).
 * Algorithm and side effects:
 * Reads the 16-bit width and height from g_aDisplayModes[g_nActiveDisplayMode], multiplies each by fNormX and fNormY respectively on the x87 FPU, truncates both products to 32-bit signed integers, and stores them into m_nX (+0x04) and m_nY (+0x08).
 * Modding hooks and codegen details:
 * Widescreen and ultrawide HUD scaling mods rely on this normalized-to-pixel conversion (paired with twin SetNormalizedSize). Under MSVC 7.1 /G7, the float-to-int truncations are inlined directly as `fnstcw / or ah, 0xC / fldcw / fistp / fldcw` without calling __ftol2.
 */

#include "je_common.h"

struct CDisplayModeEntry {
    short m_nWidth;
    short m_nHeight;
    short m_nReserved[3];
};

extern short g_nActiveDisplayMode;
extern CDisplayModeEntry g_aDisplayModes[];

class CAurViewportRect {
public:
    unsigned char m_pad00[0x4];
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;

    void SetNormalizedPosition(float fNormX, float fNormY);
};

void CAurViewportRect::SetNormalizedPosition(float fNormX, float fNormY) {
    m_nX = (int)((float)g_aDisplayModes[g_nActiveDisplayMode].m_nWidth * fNormX);
    m_nY = (int)((float)g_aDisplayModes[g_nActiveDisplayMode].m_nHeight * fNormY);
}
