// Function: je_render_005cab80
// Address:  0x005cab80 (1286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:03.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cab80
/*
 * Notes:
 * sub_005cab80 (je_render_005cab80, Aurora_Renderer_D3D9.cpp) uploads or updates a Direct3D 9 texture from an AuroraTexture descriptor into the active renderer texture slot (g_ppTextures[g_nCurrentTextureIndex]). It is a __cdecl free function taking (AuroraTexture* pTex, bool bUpdateExisting, int32_t nFrame, bool bClamp) with a 0x5c-byte stack frame and four callee-saved registers (ebx, ebp, esi, edi).
 * 
 * AuroraTexture vtable slots queried: +0x18 IsBumpMap(), +0x30 IsNormalMap(), +0x54 GetRawData(), +0x68 GetWidth(), +0x6c GetHeight(), +0x70 GetBytesPerPixel(), +0x74 GetMipCount(), +0x78 GetTilesX(), +0x7c GetTilesY(), +0x84 GetCompression(), +0x90 HasMipMaps(), +0x9c GetBumpScale() (x87 float return), +0xb0 GetCompressedFormat(), +0xbc GetUncompressedFormat().
 * 
 * Behavior and edge cases:
 * 1. Bump/normal maps (bSpecial) bail out early if SupportsBumpMaps() (je_render_0061d350) returns 0.
 * 2. Mipmap count is clamped to floor(log2(min(width, height))), and forced to 1 if bClamp is set or if an uncompressed non-special texture has non-power-of-two dimensions (which also forces bClamp = true).
 * 3. When bUpdateExisting is false, the current slot is released via ReleaseTextureSlots (je_render_0059a3b0) and recreated via IDirect3DDevice9::CreateTexture (+0x5c) in D3DPOOL_MANAGED (1) using g_D3DFormatTable[nFormat].
 * 4. Multi-tile sprite/animated textures (nTilesX != 1 || nTilesY != 1) extract the nFrame sub-rectangle via ExtractSubImage (je_render_00619ec0). Bump maps are converted via ConvertToBumpMap (je_render_005996e0) using GetBumpScale(), freeing any intermediate extracted buffer.
 * 5. Compressed non-special textures copy surfDesc.Height * lockedRect.Pitch bytes directly into level 0. Uncompressed and bump/normal textures upload level 0 via UploadPixelsToRect (je_render_005c82d0). For bump/normal maps, custom CPU mipmaps are generated iteratively via DownsampleBumpMip (je_render_00599850) into a temporary RGBA buffer; non-special textures instead call D3DXFilterTexture(..., D3DX_FILTER_BOX=5).
 * 6. Finally, a 0x28-byte TextureState object (zero-initialized at +0x00..+0x0c, 3 at +0x10..+0x18, 5 at +0x1c..+0x24) is lazily allocated for the slot, configured via ConfigureTextureState (je_render_005caaa0), and any temporary pixel buffer (pPixels != pRawData) is freed.
 * 
 * MSVC 2003 codegen notes: Wrapping the level-0 uncompressed surface lock/upload/unlock/release in a nested block allows the address-taken IDirect3DSurface9* locals (pSurface, pMipSurf) and nSlot to coalesce at esp+0x28 while packing nTilesX with pPixels at esp+0x18 and placing nBpp at esp+0x30. Declaring nMipLevel = 1 before nMipW/nMipH schedules the constant store between push edi and sar ebp/ebx,1, and using a loop-local pNextBuf assigned back to pCurBuf after nMipLevel++ matches the exact spill scheduling at esp+0x44.
 */

#include "je_common.h"
#include <stdlib.h>
#include <string.h>

struct D3DLOCKED_RECT {
    int32_t Pitch;
    void* pBits;
};

struct D3DSURFACE_DESC {
    uint32_t Format;
    uint32_t Type;
    uint32_t Usage;
    uint32_t Pool;
    uint32_t MultiSampleType;
    uint32_t MultiSampleQuality;
    uint32_t Width;
    uint32_t Height;
};

struct IDirect3DSurface9 {
    virtual int32_t __stdcall QueryInterface(const void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual void __stdcall vfn_0c() = 0;
    virtual void __stdcall vfn_10() = 0;
    virtual void __stdcall vfn_14() = 0;
    virtual void __stdcall vfn_18() = 0;
    virtual void __stdcall vfn_1c() = 0;
    virtual void __stdcall vfn_20() = 0;
    virtual void __stdcall vfn_24() = 0;
    virtual void __stdcall vfn_28() = 0;
    virtual void __stdcall vfn_2c() = 0;
    virtual void __stdcall vfn_30() = 0;
    virtual int32_t __stdcall LockRect(D3DLOCKED_RECT* pLockedRect, const void* pRect, uint32_t Flags) = 0;
    virtual int32_t __stdcall UnlockRect() = 0;
};

struct IDirect3DTexture9 {
    virtual void __stdcall vfn_00() = 0;
    virtual void __stdcall vfn_04() = 0;
    virtual void __stdcall vfn_08() = 0;
    virtual void __stdcall vfn_0c() = 0;
    virtual void __stdcall vfn_10() = 0;
    virtual void __stdcall vfn_14() = 0;
    virtual void __stdcall vfn_18() = 0;
    virtual void __stdcall vfn_1c() = 0;
    virtual void __stdcall vfn_20() = 0;
    virtual void __stdcall vfn_24() = 0;
    virtual void __stdcall vfn_28() = 0;
    virtual void __stdcall vfn_2c() = 0;
    virtual void __stdcall vfn_30() = 0;
    virtual void __stdcall vfn_34() = 0;
    virtual void __stdcall vfn_38() = 0;
    virtual void __stdcall vfn_3c() = 0;
    virtual void __stdcall vfn_40() = 0;
    virtual int32_t __stdcall GetLevelDesc(uint32_t Level, D3DSURFACE_DESC* pDesc) = 0;
    virtual int32_t __stdcall GetSurfaceLevel(uint32_t Level, IDirect3DSurface9** ppSurfaceLevel) = 0;
};

struct IDirect3DDevice9 {
    virtual void __stdcall vfn_00() = 0;
    virtual void __stdcall vfn_04() = 0;
    virtual void __stdcall vfn_08() = 0;
    virtual void __stdcall vfn_0c() = 0;
    virtual void __stdcall vfn_10() = 0;
    virtual void __stdcall vfn_14() = 0;
    virtual void __stdcall vfn_18() = 0;
    virtual void __stdcall vfn_1c() = 0;
    virtual void __stdcall vfn_20() = 0;
    virtual void __stdcall vfn_24() = 0;
    virtual void __stdcall vfn_28() = 0;
    virtual void __stdcall vfn_2c() = 0;
    virtual void __stdcall vfn_30() = 0;
    virtual void __stdcall vfn_34() = 0;
    virtual void __stdcall vfn_38() = 0;
    virtual void __stdcall vfn_3c() = 0;
    virtual void __stdcall vfn_40() = 0;
    virtual void __stdcall vfn_44() = 0;
    virtual void __stdcall vfn_48() = 0;
    virtual void __stdcall vfn_4c() = 0;
    virtual void __stdcall vfn_50() = 0;
    virtual void __stdcall vfn_54() = 0;
    virtual void __stdcall vfn_58() = 0;
    virtual int32_t __stdcall CreateTexture(uint32_t Width, uint32_t Height, uint32_t Levels, uint32_t Usage, uint32_t Format, uint32_t Pool, IDirect3DTexture9** ppTexture, void** pSharedHandle) = 0;
};

struct AuroraTexture {
    virtual void vfn_00() = 0;
    virtual void vfn_04() = 0;
    virtual void vfn_08() = 0;
    virtual void vfn_0c() = 0;
    virtual void vfn_10() = 0;
    virtual void vfn_14() = 0;
    virtual bool IsBumpMap() = 0;
    virtual void vfn_1c() = 0;
    virtual void vfn_20() = 0;
    virtual void vfn_24() = 0;
    virtual void vfn_28() = 0;
    virtual void vfn_2c() = 0;
    virtual bool IsNormalMap() = 0;
    virtual void vfn_34() = 0;
    virtual void vfn_38() = 0;
    virtual void vfn_3c() = 0;
    virtual void vfn_40() = 0;
    virtual void vfn_44() = 0;
    virtual void vfn_48() = 0;
    virtual void vfn_4c() = 0;
    virtual void vfn_50() = 0;
    virtual void* GetRawData() = 0;
    virtual void vfn_58() = 0;
    virtual void vfn_5c() = 0;
    virtual void vfn_60() = 0;
    virtual void vfn_64() = 0;
    virtual int32_t GetWidth() = 0;
    virtual int32_t GetHeight() = 0;
    virtual int32_t GetBytesPerPixel() = 0;
    virtual int32_t GetMipCount() = 0;
    virtual int32_t GetTilesX() = 0;
    virtual int32_t GetTilesY() = 0;
    virtual void vfn_80() = 0;
    virtual int32_t GetCompression() = 0;
    virtual void vfn_88() = 0;
    virtual void vfn_8c() = 0;
    virtual bool HasMipMaps() = 0;
    virtual void vfn_94() = 0;
    virtual void vfn_98() = 0;
    virtual float GetBumpScale() = 0;
    virtual void vfn_a0() = 0;
    virtual void vfn_a4() = 0;
    virtual void vfn_a8() = 0;
    virtual void vfn_ac() = 0;
    virtual int32_t GetCompressedFormat() = 0;
    virtual void vfn_b4() = 0;
    virtual void vfn_b8() = 0;
    virtual int32_t GetUncompressedFormat() = 0;
};

struct TextureState {
    int32_t m_00;
    int32_t m_04;
    int32_t m_08;
    int32_t m_0c;
    int32_t m_10;
    int32_t m_14;
    int32_t m_18;
    int32_t m_1c;
    int32_t m_20;
    int32_t m_24;
    TextureState()
        : m_00(0), m_04(0), m_08(0), m_0c(0),
          m_10(3), m_14(3), m_18(3),
          m_1c(5), m_20(5), m_24(5) {}
};

extern "C" int32_t SupportsBumpMaps();
extern "C" void ReleaseTextureSlots(int32_t count, int32_t* ids);
extern "C" void* ExtractSubImage(void* rawData, int32_t totalW, int32_t totalH, int32_t bpp, int32_t x, int32_t y, int32_t w, int32_t h);
extern "C" void* ConvertToBumpMap(void* data, int32_t w1, int32_t h1, int32_t w2, int32_t h2, float scale);
extern "C" void UploadPixelsToRect(void* pixels, D3DLOCKED_RECT* rect, int32_t w, int32_t h, int32_t fmt);
extern "C" void* DownsampleBumpMip(void* data, int32_t prevW, int32_t prevH, int32_t mipW, int32_t mipH);
extern "C" int32_t __stdcall D3DXFilterTexture(IDirect3DTexture9* pTex, const void* pPalette, uint32_t srcLevel, uint32_t filter);
extern "C" void ConfigureTextureState(TextureState* state, AuroraTexture* tex, bool clamp, bool flag);

extern IDirect3DDevice9* g_pD3DDevice;
extern IDirect3DTexture9** g_ppTextures;
extern IDirect3DTexture9* g_pCurrentTexture;
extern TextureState** g_ppTextureStates;
extern TextureState* g_pCurrentTextureState;
extern int32_t g_nCurrentTextureIndex;
extern uint32_t g_D3DFormatTable[];

void __cdecl sub_005cab80(AuroraTexture* pTex, bool bUpdateExisting, int32_t nFrame, bool bClamp) {
    void* pRawData = pTex->GetRawData();
    int32_t nWidth = pTex->GetWidth();
    int32_t nHeight = pTex->GetHeight();
    int32_t nBpp = pTex->GetBytesPerPixel();
    int32_t nTilesX = pTex->GetTilesX();
    int32_t nTilesY = pTex->GetTilesY();
    bool bSpecial = pTex->IsBumpMap() || pTex->IsNormalMap();
    int32_t nMips = pTex->HasMipMaps() ? pTex->GetMipCount() : 1;
    bool bCompressed = (pTex->GetCompression() > 0);
    int32_t nTotalWidth = nTilesX * nWidth;
    int32_t nTotalHeight = nTilesY * nHeight;

    if (bSpecial && !SupportsBumpMaps()) {
        return;
    }

    int32_t nMaxMips = 0;
    while (nWidth >= (1 << nMaxMips) && nHeight >= (1 << nMaxMips)) {
        nMaxMips++;
    }
    nMaxMips--;
    if (nMips >= nMaxMips) {
        nMips = nMaxMips;
    }

    IDirect3DTexture9* pD3DTex = 0;
    int32_t nFormat;
    if (bSpecial) {
        nFormat = 0;
    } else if (bCompressed) {
        nFormat = pTex->GetCompressedFormat();
    } else {
        if ((nWidth & (nWidth - 1)) || (nHeight & (nHeight - 1))) {
            bClamp = true;
        }
        nFormat = pTex->GetUncompressedFormat();
    }

    if (bClamp) {
        nMips = 1;
    }

    if (bUpdateExisting) {
        pD3DTex = g_ppTextures[g_nCurrentTextureIndex];
    } else {
        int32_t nSlot = g_nCurrentTextureIndex;
        ReleaseTextureSlots(1, &nSlot);
        g_pD3DDevice->CreateTexture(
            nWidth,
            nHeight,
            (nMips == 1) ? 1 : 0,
            0,
            g_D3DFormatTable[nFormat],
            1,
            &pD3DTex,
            0
        );
        g_ppTextures[g_nCurrentTextureIndex] = pD3DTex;
        g_pCurrentTexture = pD3DTex;
    }

    void* pPixels;
    if (nTilesX == 1 && nTilesY == 1) {
        pPixels = pRawData;
    } else {
        int32_t nSrcX = (nFrame % nTilesX) * nWidth;
        int32_t nSrcY = (nFrame / nTilesX) * nHeight;
        pPixels = ExtractSubImage(pRawData, nTotalWidth, nTotalHeight, nBpp, nSrcX, nSrcY, nWidth, nHeight);
    }

    if (pTex->IsBumpMap()) {
        void* pBump = ConvertToBumpMap(pPixels, nWidth, nHeight, nWidth, nHeight, pTex->GetBumpScale());
        if (pPixels != pRawData) {
            free(pPixels);
        }
        pPixels = pBump;
    }

    if (!bSpecial && bCompressed) {
        IDirect3DSurface9* pSurface;
        D3DLOCKED_RECT lockedRect;
        D3DSURFACE_DESC surfDesc;
        pD3DTex->GetSurfaceLevel(0, &pSurface);
        pSurface->LockRect(&lockedRect, 0, 0);
        pD3DTex->GetLevelDesc(0, &surfDesc);
        memcpy(lockedRect.pBits, pPixels, surfDesc.Height * lockedRect.Pitch);
        pSurface->UnlockRect();
        pSurface->Release();
    } else {
        {
            IDirect3DSurface9* pSurface;
            D3DLOCKED_RECT lockedRect;
            pD3DTex->GetSurfaceLevel(0, &pSurface);
            pSurface->LockRect(&lockedRect, 0, 0);
            UploadPixelsToRect(pPixels, &lockedRect, nWidth, nHeight, nFormat);
            pSurface->UnlockRect();
            pSurface->Release();
        }

        if (bSpecial) {
            int32_t nMipLevel = 1;
            int32_t nMipW = nWidth / 2;
            int32_t nMipH = nHeight / 2;
            void* pCurBuf = malloc(nWidth * nHeight * 4);
            memcpy(pCurBuf, pPixels, nWidth * nHeight * 4);
            int32_t nPrevW = nWidth;
            int32_t nPrevH = nHeight;
            while ((nMips == 0 || nMipLevel < nMips) && (nMipW > 0 || nMipH > 0)) {
                if (nMipW < 1) nMipW = 1;
                if (nMipH < 1) nMipH = 1;
                void* pNextBuf = DownsampleBumpMip(pCurBuf, nPrevW, nPrevH, nMipW, nMipH);
                IDirect3DSurface9* pMipSurf;
                D3DLOCKED_RECT mipRect;
                pD3DTex->GetSurfaceLevel(nMipLevel, &pMipSurf);
                pMipSurf->LockRect(&mipRect, 0, 0);
                UploadPixelsToRect(pNextBuf, &mipRect, nMipW, nMipH, nFormat);
                pMipSurf->UnlockRect();
                pMipSurf->Release();
                nPrevW = nMipW;
                nMipW /= 2;
                nMipLevel++;
                pCurBuf = pNextBuf;
                nPrevH = nMipH;
                nMipH /= 2;
            }
            free(pCurBuf);
        }
    }

    if (!bSpecial) {
        D3DXFilterTexture(pD3DTex, 0, 0, 5);
    }

    if (g_ppTextureStates[g_nCurrentTextureIndex] == 0) {
        g_ppTextureStates[g_nCurrentTextureIndex] = new TextureState();
    }
    g_pCurrentTextureState = g_ppTextureStates[g_nCurrentTextureIndex];
    ConfigureTextureState(g_pCurrentTextureState, pTex, bClamp, false);

    if (pPixels != pRawData) {
        free(pPixels);
    }
}
