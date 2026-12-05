// Function: je_render_0061b290
// Address:  0x0061b290 (693 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T01:55:21.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061b290
/*
 * Notes:
 * CProceduralTextureMapper::ApplyChannelRamp (0x0061b290, 693 bytes) expands a single-channel 8-bit grayscale procedural texture buffer (pSrc) into a multi-channel color texture buffer (pDst) using per-channel scale (+0x1c) and bias (+0x28) float arrays. It queries the target surface (+0x04) via virtual calls for height (+0x6c), width (+0x68), and bytes per pixel (+0x70), allocating a new output buffer of nBpp * nWidth * nHeight bytes via operator new when pDst is null. For 32-bit RGBA surfaces (nBpp == 4), each pixel's 4 channels default to scale=1.0 and bias=0.0, override from m_aScales and m_aBiases when in bounds, scale the 8-bit input sample when fScale > 0, and add (uint8_t)(fBias * 255.0f) when fBias > 0. For lower bit-depth packed surfaces (e.g., 16-bit RGBA4444 where nBpp != 4), it shifts the source sample down to 4 bits (nSrc >> 4) and packs channel pairs (2*c and 2*c+1) into the low and high nibbles of each byte using 4-bit scaling and bias terms (-15.0f subtracted). Notably, the high-nibble path applies '& 0xf0' to the full byte after adding or subtracting the shifted nibble, which zeroes the previously written low nibble in the original binary.
 */

#include "je_common.h"

class CTextureSurface {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual int32_t GetWidth();          // +0x68
    virtual int32_t GetHeight();         // +0x6c
    virtual int32_t GetBytesPerPixel();  // +0x70
};

struct CFloatArray {
    float* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
};

class CProceduralTextureMapper {
public:
    uint8_t m_pad00[0x04];
    CTextureSurface* m_pSurface; // +0x04
    uint8_t m_pad08[0x14];
    CFloatArray m_aScales;       // +0x1c
    CFloatArray m_aBiases;       // +0x28

    uint8_t* ApplyChannelRamp(uint8_t* pSrc, uint8_t* pDst);
};

uint8_t* CProceduralTextureMapper::ApplyChannelRamp(uint8_t* pSrc, uint8_t* pDst) {
    int32_t nHeight = m_pSurface->GetHeight();
    int32_t nWidth = m_pSurface->GetWidth();
    int32_t nBpp = m_pSurface->GetBytesPerPixel();

    uint8_t* pOutBuf = pDst ? pDst : new uint8_t[nBpp * nWidth * nHeight];
    float fScale, fBias;

    for (int32_t y = 0; y < nHeight; ++y) {
        for (int32_t x = 0; x < nWidth; ++x) {
            if (nBpp == 4) {
                int32_t nPixel = y * nWidth + x;
                uint8_t nSrc = pSrc[nPixel];
                for (int32_t c = 0; c < 4; ++c) {
                    fScale = 1.0f;
                    fBias = 0.0f;
                    if (m_aScales.m_nCount > c) {
                        fScale = m_aScales.m_pData[c];
                    }
                    if (m_aBiases.m_nCount > c) {
                        fBias = m_aBiases.m_pData[c];
                    }
                    int32_t nOutIdx = nPixel * 4 + c;
                    pOutBuf[nOutIdx] = 0;
                    if (fScale > 0.0f) {
                        pOutBuf[nOutIdx] = (uint8_t)(int32_t)((float)nSrc * fScale);
                    }
                    if (fBias > 0.0f) {
                        pOutBuf[nOutIdx] += (uint8_t)(int32_t)(fBias * 255.0f);
                    }
                }
            } else {
                int32_t nPixel = y * nWidth + x;
                uint8_t nSrc = pSrc[nPixel] >> 4;
                for (int32_t c = 0; c < nBpp; ++c) {
                    fScale = 1.0f;
                    fBias = 0.0f;
                    if (m_aScales.m_nCount > c * 2) {
                        fScale = m_aScales.m_pData[c * 2];
                    }
                    if (m_aBiases.m_nCount > c * 2) {
                        fBias = m_aBiases.m_pData[c * 2];
                    }
                    int32_t nOutIdx = nPixel * nBpp + c;
                    pOutBuf[nOutIdx] = 0;
                    if (fScale > 0.0f) {
                        pOutBuf[nOutIdx] = (uint8_t)((int32_t)((float)nSrc * fScale) & 0x0f);
                    }
                    if (fBias > 0.0f) {
                        pOutBuf[nOutIdx] = (uint8_t)((pOutBuf[nOutIdx] - (uint8_t)(int32_t)(fBias * -15.0f)) & 0x0f);
                    }

                    fScale = 1.0f;
                    fBias = 0.0f;
                    if (m_aScales.m_nCount > c * 2 + 1) {
                        fScale = m_aScales.m_pData[c * 2 + 1];
                    }
                    if (m_aBiases.m_nCount > c * 2 + 1) {
                        fBias = m_aBiases.m_pData[c * 2 + 1];
                    }
                    if (fScale > 0.0f) {
                        pOutBuf[nOutIdx] = (uint8_t)((((uint8_t)(int32_t)((float)nSrc * fScale) << 4) + pOutBuf[nOutIdx]) & 0xf0);
                    }
                    if (fBias > 0.0f) {
                        pOutBuf[nOutIdx] = (uint8_t)((pOutBuf[nOutIdx] - ((uint8_t)(int32_t)(fBias * -15.0f) << 4)) & 0xf0);
                    }
                }
            }
        }
    }

    return pOutBuf;
}
