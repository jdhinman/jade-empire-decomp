// Function: je_render_0059aa80
// Address:  0x0059aa80 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:11:52.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059aa80
/*
 * Notes:
 * CTextureResource::FinalizeSurface (Aurora_Renderer_D3D9.cpp, 0x0059aa80, 290 bytes) completes texture pixel buffer preparation after loading, enforcing minimum surface dimensions, optionally synthesizing a mid-grey 0x7F RGBA fallback texture, computing average luminance, and applying optional global surface tinting.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CTextureResource* instance:
 *   - +0x18: m_fAvgLuminance (float) computed average pixel luminance.
 *   - +0x1C: m_nProcessFlags (int32_t) pixel processing flags.
 *   - +0x2C: m_bCreateFallback (int32_t) enables 4-bpp grey fallback allocation when m_pPixels is NULL.
 *   - +0x38: m_pPixels (uint8_t*) raw pixel buffer pointer.
 *   - +0x5C/+0x60/+0x64: m_nWidth, m_nHeight, m_nBytesPerPixel (int32_t).
 *   - +0x9C/+0x9E: m_nFallbackWidth, m_nFallbackHeight (int16_t) fallback dimensions.
 *   - +0xA8: m_bForceSingleChannel (int32_t) sets m_nBytesPerPixel = 1 when buffer is NULL.
 *   - +0xAE: m_bApplyTint (uint8_t) enables global tinting pass.
 *   - +0xB7: m_bEmptySurface (uint8_t) marked 1 when no fallback buffer is allocated.
 *   - +0xC1: m_bNeedsPostProcess (uint8_t) invokes PostProcessSurface().
 * 
 * Algorithm & Side Effects:
 * Calls ProcessSurfacePixels, then PostProcessSurface if m_bNeedsPostProcess is set. If m_pPixels is NULL, forces m_nBytesPerPixel = 1 if m_bForceSingleChannel is set and clamps m_nWidth and m_nHeight to at least 2. Then, if m_pPixels is still NULL, sets bGeneratedFallback = true and either allocates a 4-bpp buffer sized m_nFallbackWidth x m_nFallbackHeight filled with 0x7F via memset, or marks m_bEmptySurface = 1. If a fallback buffer was created, computes m_fAvgLuminance via ComputeSurfaceLuminance. Finally, if both m_bApplyTint and g_bGlobalSurfaceTint are non-zero, applies ApplySurfaceTint.
 * 
 * Compiler Codegen Notes:
 * Writing the minimum-2 clamps as unconditional ternaries (m_nWidth = m_nWidth >= 2 ? m_nWidth : 2) produces the exact mov eax / cmp / jge / mov / store sequence and shifts m_pPixels into ecx, matching all 103 instructions.
 */

#include "je_common.h"

struct SSurfaceTint {
    uint32_t m_aColor[4];
};

extern void __cdecl ProcessSurfacePixels(int32_t nWidth, int32_t nHeight, int32_t nBpp, uint8_t* pPixels, int32_t nFlags);
extern float __cdecl ComputeSurfaceLuminance(uint8_t* pPixels, int32_t nWidth, int32_t nHeight, int32_t nBpp, int32_t nPitch);
extern void __cdecl ApplySurfaceTint(uint8_t* pPixels, int32_t nWidth, int32_t nHeight, int32_t nBpp, SSurfaceTint* pTint);

extern uint8_t g_bGlobalSurfaceTint;
extern SSurfaceTint g_GlobalSurfaceTint;

class CTextureResource {
public:
    uint8_t m_pad00[0x18];
    float m_fAvgLuminance;
    int32_t m_nProcessFlags;
    uint8_t m_pad20[0x0C];
    int32_t m_bCreateFallback;
    uint8_t m_pad30[0x08];
    uint8_t* m_pPixels;
    uint8_t m_pad3C[0x20];
    int32_t m_nWidth;
    int32_t m_nHeight;
    int32_t m_nBytesPerPixel;
    uint8_t m_pad68[0x34];
    int16_t m_nFallbackWidth;
    int16_t m_nFallbackHeight;
    uint8_t m_padA0[0x08];
    int32_t m_bForceSingleChannel;
    uint8_t m_padAC[0x02];
    uint8_t m_bApplyTint;
    uint8_t m_padAF[0x08];
    uint8_t m_bEmptySurface;
    uint8_t m_padB8[0x09];
    uint8_t m_bNeedsPostProcess;

    void PostProcessSurface();
    void FinalizeSurface();
};

void CTextureResource::FinalizeSurface() {
    ProcessSurfacePixels(m_nWidth, m_nHeight, m_nBytesPerPixel, m_pPixels, m_nProcessFlags);
    if (m_bNeedsPostProcess) {
        PostProcessSurface();
    }

    if (!m_pPixels) {
        if (m_bForceSingleChannel) {
            m_nBytesPerPixel = 1;
        }
        m_nWidth = (m_nWidth >= 2) ? m_nWidth : 2;
        m_nHeight = (m_nHeight >= 2) ? m_nHeight : 2;
    }

    bool bGeneratedFallback = false;
    if (!m_pPixels) {
        bGeneratedFallback = true;
        if (m_bCreateFallback) {
            m_nWidth = m_nFallbackWidth;
            m_nHeight = m_nFallbackHeight;
            m_nBytesPerPixel = 4;
            m_pPixels = new uint8_t[m_nHeight * m_nWidth * 4];
            memset(m_pPixels, 0x7F, m_nBytesPerPixel * m_nHeight * m_nWidth);
        } else {
            m_bEmptySurface = 1;
        }
    }

    if (m_pPixels && bGeneratedFallback) {
        m_fAvgLuminance = ComputeSurfaceLuminance(m_pPixels, m_nWidth, m_nHeight, m_nBytesPerPixel, m_nWidth);
    }

    if (m_bApplyTint && g_bGlobalSurfaceTint) {
        ApplySurfaceTint(m_pPixels, m_nWidth, m_nHeight, m_nBytesPerPixel, &g_GlobalSurfaceTint);
    }
}
