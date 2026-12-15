// Function: je_render_005993a0
// Address:  0x005993a0 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:25:47.313Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005993a0
/*
 * Notes:
 * CAuroraRendererD3D9::GetResolvedQualityLevel (Aurora_Renderer_D3D9.cpp, vtable slot 0x00705e7c) lazily resolves and returns the cached renderer quality level for the Direct3D 9 backend.
 * 
 * Parameters & Key Fields (this in ECX, 0 stack args):
 * - +0x54 (uint8_t m_bManualQualityOverride): non-zero when an explicit override is active, bypassing auto-resolution.
 * - +0x64 (int m_nShaderModelTier): detected hardware/shader capability tier used to select the default quality preset.
 * - +0x68 (int m_nResolvedQualityLevel): cached quality level; sentinel value 7 marks an unresolved/auto state.
 * 
 * Algorithm & Side Effects:
 * When m_bManualQualityOverride is zero and m_nResolvedQualityLevel == 7, the method maps m_nShaderModelTier in reverse order: tier 4 -> 0 (highest), tier 3 -> 1, tier 2 -> 2, and any other value -> 3 (fallback). The result is cached into m_nResolvedQualityLevel so subsequent calls return it directly without recomputing. If overridden or already resolved (!= 7), no fields are modified.
 * 
 * Codegen Notes:
 * Assigning through a local int nLevel before storing to m_nResolvedQualityLevel causes MSVC 7.1 (/O2) to route every branch through EAX, tail-duplicating store-and-ret for tiers 4 and 3 and emitting setne dl; add edx, 2 for tier 2 vs fallback.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    unsigned char m_pad00[0x54];
    unsigned char m_bManualQualityOverride;
    unsigned char m_pad55[0x0F];
    int m_nShaderModelTier;
    int m_nResolvedQualityLevel;

    int GetResolvedQualityLevel();
};

int CAuroraRendererD3D9::GetResolvedQualityLevel() {
    if (!m_bManualQualityOverride && m_nResolvedQualityLevel == 7) {
        int nLevel;
        if (m_nShaderModelTier == 4) {
            nLevel = 0;
        } else if (m_nShaderModelTier == 3) {
            nLevel = 1;
        } else if (m_nShaderModelTier == 2) {
            nLevel = 2;
        } else {
            nLevel = 3;
        }
        m_nResolvedQualityLevel = nLevel;
    }
    return m_nResolvedQualityLevel;
}
