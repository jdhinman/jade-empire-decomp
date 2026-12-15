// Function: je_ui_00525700
// Address:  0x00525700 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:28:26.820Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525700
/*
 * Notes:
 * CGuiBarControl::ConfigureBarTextures (VA 0x00525700, 129 bytes, UI_GUI_Menus.cpp) configures the blend mode, texture resources, and tiling flags for a three-part Aurora GUI bar/slider control composed of bottom, middle, and top CGuiTextureQuad subobjects.
 * 
 * Struct layout and offsets:
 * - CGuiBarControl +0x31C (m_quadBottom, CGuiTextureQuad, 0xC4 bytes): lower cap/end-piece quad.
 * - CGuiBarControl +0x3E0 (m_quadMiddle, CGuiTextureQuad, 0xC4 bytes): center fill/stretchable quad.
 * - CGuiBarControl +0x4A4 (m_quadTop, CGuiTextureQuad, 0xC4 bytes): upper cap/end-piece quad.
 * - CGuiTextureQuad +0x1C: 32-bit flags word containing a 2-bit m_nBlendMode bitfield (bits 0..1) and 3 single-bit tiling/stretch flags (bits 2..4, updated by SetTilingFlags at 0x00526C50).
 * 
 * Parameters (0x38 bytes, callee-cleaned __thiscall):
 * - resTop, resMiddle, resBottom (three 16-byte CResRef values passed by value on the stack at +0x04, +0x14, +0x24): texture ResRefs forwarded by const reference to CGuiTextureQuad::SetTexture (0x00526B70) with bForce = 0.
 * - bTile (+0x34, int32_t): passed as the first flag to m_quadMiddle.SetTilingFlags(bTile, 0, 1).
 * - nBlendMode (+0x38, uint32_t): low 2 bits written to m_nBlendMode on all three quads.
 * 
 * Compiler codegen notes:
 * Using an inline member setter CGuiTextureQuad::SetBlendMode(uint32_t) causes MSVC 7.1 (/O2) to materialize the three subobject pointers directly into EDX (+0x4A4), EDI (+0x31C), and ESI (+0x3E0) without ever saving this, writing to [reg+0x1C] and reusing those exact registers for the subsequent SetTexture and SetTilingFlags calls (43/43 instructions exact, stack_delta=0).
 */

#include "je_common.h"

class CGuiTextureQuad {
public:
    uint8_t m_pad00[0x1C];
    uint32_t m_nBlendMode : 2;
    uint32_t m_nFlags : 30;
    uint8_t m_pad20[0xA4];

    inline void SetBlendMode(uint32_t nMode) {
        m_nBlendMode = nMode;
    }

    void SetTexture(const CResRef& resTexture, int32_t bForce);
    void SetTilingFlags(int32_t bTileX, int32_t bTileY, int32_t bStretch);
};

class CGuiBarControl {
public:
    uint8_t m_pad00[0x31C];
    CGuiTextureQuad m_quadBottom;
    CGuiTextureQuad m_quadMiddle;
    CGuiTextureQuad m_quadTop;

    void ConfigureBarTextures(CResRef resTop, CResRef resMiddle, CResRef resBottom, int32_t bTile, uint32_t nBlendMode);
};

void CGuiBarControl::ConfigureBarTextures(CResRef resTop, CResRef resMiddle, CResRef resBottom, int32_t bTile, uint32_t nBlendMode) {
    m_quadTop.SetBlendMode(nBlendMode);
    m_quadBottom.SetBlendMode(nBlendMode);
    m_quadMiddle.SetBlendMode(nBlendMode);

    m_quadTop.SetTexture(resTop, 0);
    m_quadMiddle.SetTexture(resMiddle, 0);
    m_quadBottom.SetTexture(resBottom, 0);
    m_quadMiddle.SetTilingFlags(bTile, 0, 1);
}
