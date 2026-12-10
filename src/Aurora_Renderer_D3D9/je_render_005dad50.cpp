// Function: je_render_005dad50
// Address:  0x005dad50 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:00:00.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dad50
/*
 * Notes:
 * Subsystem: Aurora D3D9 viewport and normalized UI dimension conversion (Aurora_Renderer_D3D9 / CAurViewportRect).
 * Role: CAurViewportRect::SetNormalizedSize(float fNormWidth, float fNormHeight) converts normalized [0..1] viewport width and height fractions into integer pixel dimensions using the active display mode's width and height and stores them into m_nWidth and m_nHeight.
 * Parameters and struct layout:
 * - this (ecx): CAurViewportRect with pixel origin m_nX (+0x04), m_nY (+0x08), and pixel dimensions m_nWidth (+0x0C), m_nHeight (+0x10).
 * - fNormWidth ([esp+0x04]), fNormHeight ([esp+0x08]): normalized screen dimensions.
 * - Globals: g_nActiveDisplayMode (16-bit index into g_aDisplayModes[], 10-byte CDisplayModeEntry records containing 16-bit m_nWidth at +0x00 and m_nHeight at +0x02).
 * Algorithm and side effects:
 * Reads the 16-bit width and height from g_aDisplayModes[g_nActiveDisplayMode], multiplies each by fNormWidth and fNormHeight respectively on the x87 FPU, truncates both products to 32-bit signed integers, and stores them into m_nWidth (+0x0C) and m_nHeight (+0x10).
 * Modding hooks and codegen details:
 * Twin of SetNormalizedPosition for HUD/viewport sizing in widescreen and aspect-ratio patches. Under MSVC 7.1 /G7, both float-to-int truncations inline directly as `fnstcw / or ah, 0xC / fldcw / fistp / fldcw` using a single 4-byte scratch slot.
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

    void SetNormalizedSize(float fNormWidth, float fNormHeight);
};

void CAurViewportRect::SetNormalizedSize(float fNormWidth, float fNormHeight) {
    m_nWidth = (int)((float)g_aDisplayModes[g_nActiveDisplayMode].m_nWidth * fNormWidth);
    m_nHeight = (int)((float)g_aDisplayModes[g_nActiveDisplayMode].m_nHeight * fNormHeight);
}
