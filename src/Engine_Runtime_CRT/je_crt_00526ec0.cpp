// Function: je_crt_00526ec0
// Address:  0x00526ec0 (359 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:10:27.098Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526ec0
/*
 * Notes:
 * CGuiBorderQuad::RenderTiledQuad (Engine_Runtime_CRT.cpp, 0x00526ec0, 359 bytes) computes horizontal and vertical UV repeat factors for a GUI border/background quad, populates a stack-allocated CQuadRenderPacket, and submits it to the attached texture renderer.
 * 
 * Parameters (thiscall, ret 0x18):
 * - nHeight, nWidth, nLeft, nTop (int): Screen-space rectangle dimensions and origin.
 * - nDepthA, nDepthB (int): Depth/Z-order range forwarded to CQuadRenderPacket::SetDepthRange.
 * 
 * Key struct fields (CGuiBorderQuad):
 * - m_nColor (+0x60): Packed 32-bit tint color.
 * - m_nTilingFlags (+0x74): Bit 0x20 enables integer-rounded U tiling; bit 0x40 enables integer-rounded V tiling.
 * - m_bBlendFlag (+0xAC): Non-zero sets CQuadRenderPacket::m_bFlag (+0x35) to 1.
 * - m_pTexture (+0xBC): CGuiTexture* providing virtual GetHeight (+0x08), GetWidth (+0x0C), and DrawQuad (+0x1C).
 * - m_nAlpha (+0xC0): uint8_t alpha byte.
 * 
 * Algorithm and side effects:
 * Queries texture width and height; returns early if either is <= 0. For each axis, computes (float)dim / (float)texDim; if the corresponding tiling bit (0x20/0x40) is set, rounds to nearest integer via (int)(ratio + 0.5f), clamps 0 up to 1, and converts back to float. Constructs CQuadRenderPacket on the stack, configures rect, UV scale, color/alpha, depth range, and enable/blend bytes, and invokes m_pTexture->DrawQuad(&cPacket).
 * 
 * Compiler codegen notes:
 * Inline (int)(f + 0.5f) emits MSVC 7.1 /G7 fnstcw / or ah, 0xc / fldcw / fistp / fldcw sequences for both axes inside the 0x48-byte stack frame.
 */

class CQuadRenderPacket {
public:
    uint32_t m_pad00[0x34 / 4];
    uint8_t m_bEnabled; // +0x34 (at esp+0x4c - esp+0x18 = 0x34)
    uint8_t m_bFlag;    // +0x35 (at esp+0x4d - esp+0x18 = 0x35)
    uint16_t m_pad36;

    CQuadRenderPacket();
    void SetRect(int nX, int nY, int nW, int nH);
    void SetUVScale(float fScaleU, float fScaleV);
    void SetColorAndAlpha(int nLayer, uint32_t nColor, uint8_t nAlpha);
    void SetDepthRange(int nDepthA, int nDepthB);
};

class CGuiTexture {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual int GetHeight(); // +0x08 (slot 2)
    virtual int GetWidth();  // +0x0C (slot 3)
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void DrawQuad(CQuadRenderPacket* pPacket); // +0x1C (slot 7)
};

class CGuiBorderQuad {
public:
    uint32_t m_pad00[0x60 / 4];
    uint32_t m_nColor;          // +0x60
    uint32_t m_pad64[4];
    uint32_t m_nTilingFlags;    // +0x74 (0x20 = tile U, 0x40 = tile V)
    uint32_t m_pad78[(0xAC - 0x78) / 4];
    int m_bBlendFlag;           // +0xAC
    uint32_t m_padB0[3];
    CGuiTexture* m_pTexture;    // +0xBC
    uint8_t m_nAlpha;           // +0xC0
    uint8_t m_padC1[3];

    void RenderTiledQuad(int nHeight, int nWidth, int nLeft, int nTop, int nDepthA, int nDepthB);
};

void CGuiBorderQuad::RenderTiledQuad(int nHeight, int nWidth, int nLeft, int nTop, int nDepthA, int nDepthB)
{
    int nTexW = m_pTexture->GetWidth();
    int nTexH = m_pTexture->GetHeight();
    if (nTexW <= 0 || nTexH <= 0) {
        return;
    }

    float fScaleU;
    if ((m_nTilingFlags & 0x20) != 0) {
        int nTilesU = (int)((float)nWidth / (float)nTexW + 0.5f);
        if (nTilesU == 0) {
            nTilesU = 1;
        }
        fScaleU = (float)nTilesU;
    } else {
        fScaleU = (float)((float)nWidth / (double)nTexW);
    }

    float fScaleV;
    if ((m_nTilingFlags & 0x40) != 0) {
        int nTilesV = (int)((float)nHeight / (float)nTexH + 0.5f);
        if (nTilesV == 0) {
            nTilesV = 1;
        }
        fScaleV = (float)nTilesV;
    } else {
        fScaleV = (float)((float)nHeight / (double)nTexH);
    }

    uint8_t nAlpha = m_nAlpha;
    CQuadRenderPacket cPacket;
    cPacket.SetRect(nLeft, nTop, nWidth, nHeight);
    cPacket.SetUVScale(fScaleU, fScaleV);
    cPacket.SetColorAndAlpha(0, m_nColor, nAlpha);
    cPacket.SetDepthRange(nDepthB, nDepthA);
    cPacket.m_bFlag = (m_bBlendFlag != 0);
    cPacket.m_bEnabled = 1;
    m_pTexture->DrawQuad(&cPacket);
}
