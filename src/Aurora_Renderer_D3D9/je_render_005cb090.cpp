// Function: je_render_005cb090
// Address:  0x005cb090 (1334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:41:50.533Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cb090
/*
 * Notes:
 * D3DRender::CreateProcessedTexture(CAurTextureData* pTexData, int nUnused, int nLayer, bool bLinear) creates and uploads a Direct3D 9 managed texture from processed Aurora texture data (aurdxcore.cpp).
 * 
 * Parameters & Globals:
 * - pTexData: virtual texture descriptor queried for pixel buffer (+0x54), width (+0x68), height (+0x6C), bytes-per-pixel (+0x70), mip count (+0x74), depth (+0x78), layer count (+0x7C), compression type (+0x84), mipmap flag (+0x90), compressed format index (+0xB0), and A8R8G8B8 override (+0x40).
 * - Globals: g_pOverridePixelData (one-shot pixel override cleared on use), g_nCurrentTextureSlot, g_pD3DDevice, g_apD3DTextures, g_pCurrentD3DTexture, g_apTextureStates, g_pCurrentTextureState, and g_aD3DFormats[] (mapping format indices to D3DFORMAT values including A8R8G8B8, DXT1, DXT5).
 * 
 * Algorithm:
 * Computes max uploadable mip levels (clamped by min(width, height) power-of-two, minus 2 for compressed formats), checks special texture support, allocates a texture slot, selects format index (flagging non-power-of-two dimensions as linear with OutputDebugStringA warning), computes layer offset if depth/layers != 1, calls IDirect3DDevice9::CreateTexture, uploads each mip via LockRect (handling DXT1/DXT5 block sizes, 1/2/4-byte unswizzling, and 1-byte-to-RGBA expansion), filters remaining mips via D3DXFilterTexture, allocates a 0x28-byte STextureState if needed (clamp=3, filter=5), and calls FinalizeTextureState.
 */

#include <string.h>
#include <stdlib.h>

struct D3DLOCKED_RECT {
    int Pitch;
    void* pBits;
};

class IDirect3DSurface9 {
public:
    virtual unsigned int __stdcall QueryInterface(void*, void**) = 0;
    virtual unsigned int __stdcall AddRef() = 0;
    virtual unsigned int __stdcall Release() = 0;
    virtual void __stdcall VFunc03() = 0;
    virtual void __stdcall VFunc04() = 0;
    virtual void __stdcall VFunc05() = 0;
    virtual void __stdcall VFunc06() = 0;
    virtual void __stdcall VFunc07() = 0;
    virtual void __stdcall VFunc08() = 0;
    virtual void __stdcall VFunc09() = 0;
    virtual void __stdcall VFunc10() = 0;
    virtual void __stdcall VFunc11() = 0;
    virtual void __stdcall VFunc12() = 0;
    virtual int __stdcall LockRect(D3DLOCKED_RECT* pLockedRect, const void* pRect, unsigned int Flags) = 0;
    virtual int __stdcall UnlockRect() = 0;
};

class IDirect3DTexture9 {
public:
    virtual void __stdcall VFunc00() = 0;
    virtual void __stdcall VFunc01() = 0;
    virtual void __stdcall VFunc02() = 0;
    virtual void __stdcall VFunc03() = 0;
    virtual void __stdcall VFunc04() = 0;
    virtual void __stdcall VFunc05() = 0;
    virtual void __stdcall VFunc06() = 0;
    virtual void __stdcall VFunc07() = 0;
    virtual void __stdcall VFunc08() = 0;
    virtual void __stdcall VFunc09() = 0;
    virtual void __stdcall VFunc10() = 0;
    virtual void __stdcall VFunc11() = 0;
    virtual void __stdcall VFunc12() = 0;
    virtual void __stdcall VFunc13() = 0;
    virtual void __stdcall VFunc14() = 0;
    virtual void __stdcall VFunc15() = 0;
    virtual void __stdcall VFunc16() = 0;
    virtual void __stdcall VFunc17() = 0;
    virtual int __stdcall GetSurfaceLevel(unsigned int Level, IDirect3DSurface9** ppSurfaceLevel) = 0;
};

class IDirect3DDevice9 {
public:
    virtual void __stdcall VFunc00() = 0;
    virtual void __stdcall VFunc01() = 0;
    virtual void __stdcall VFunc02() = 0;
    virtual void __stdcall VFunc03() = 0;
    virtual void __stdcall VFunc04() = 0;
    virtual void __stdcall VFunc05() = 0;
    virtual void __stdcall VFunc06() = 0;
    virtual void __stdcall VFunc07() = 0;
    virtual void __stdcall VFunc08() = 0;
    virtual void __stdcall VFunc09() = 0;
    virtual void __stdcall VFunc10() = 0;
    virtual void __stdcall VFunc11() = 0;
    virtual void __stdcall VFunc12() = 0;
    virtual void __stdcall VFunc13() = 0;
    virtual void __stdcall VFunc14() = 0;
    virtual void __stdcall VFunc15() = 0;
    virtual void __stdcall VFunc16() = 0;
    virtual void __stdcall VFunc17() = 0;
    virtual void __stdcall VFunc18() = 0;
    virtual void __stdcall VFunc19() = 0;
    virtual void __stdcall VFunc20() = 0;
    virtual void __stdcall VFunc21() = 0;
    virtual void __stdcall VFunc22() = 0;
    virtual int __stdcall CreateTexture(unsigned int Width, unsigned int Height, unsigned int Levels, unsigned int Usage, unsigned int Format, unsigned int Pool, IDirect3DTexture9** ppTexture, void** pSharedHandle) = 0;
};

class CAurTextureData {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual bool IsProcedural() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual bool IsSpecialFormat() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual bool IsForceA8R8G8B8() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual unsigned char* GetPixelData() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual int GetWidth() = 0;
    virtual int GetHeight() = 0;
    virtual int GetBytesPerPixel() = 0;
    virtual int GetNumMipLevels() = 0;
    virtual int GetDepth() = 0;
    virtual int GetNumLayers() = 0;
    virtual int GetFormatFlag() = 0;
    virtual int GetCompressionType() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc35() = 0;
    virtual bool HasMipMaps() = 0;
    virtual int GetExtraFlag() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc39() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc41() = 0;
    virtual void VFunc42() = 0;
    virtual void VFunc43() = 0;
    virtual int GetCompressedFormatIndex() = 0;
};

struct STextureState {
    int m_nTextureType;
    int m_nStateFlags;
    int m_nReserved08;
    int m_nReserved0C;
    int m_nAddressU;
    int m_nAddressV;
    int m_nAddressW;
    int m_nMinFilter;
    int m_nMagFilter;
    int m_nMipFilter;

    STextureState() {
        m_nAddressU = 3;
        m_nAddressV = 3;
        m_nAddressW = 3;
        m_nTextureType = 0;
        m_nStateFlags = 0;
        m_nReserved08 = 0;
        m_nReserved0C = 0;
        m_nMinFilter = 5;
        m_nMagFilter = 5;
        m_nMipFilter = 5;
    }
};

extern unsigned char* g_pOverridePixelData;
extern int g_nCurrentTextureSlot;
extern IDirect3DDevice9* g_pD3DDevice;
extern IDirect3DTexture9** g_apD3DTextures;
extern IDirect3DTexture9* g_pCurrentD3DTexture;
extern STextureState** g_apTextureStates;
extern STextureState* g_pCurrentTextureState;
extern unsigned int g_aD3DFormats[];

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
extern "C" int __stdcall D3DXFilterTexture(IDirect3DTexture9* pBaseTexture, const void* pPalette, unsigned int SrcLevel, unsigned int Filter);

int CheckSpecialTextureSupport();
void AllocateTextureSlot(int nCount, int* pSlot);
inline void AllocateSingleTexture(int nSlot) { AllocateTextureSlot(1, &nSlot); }
int CalcLayerOffset(int nLayer, int nWidth, int nHeight, int nBytesPerPixel, int nNumMips, bool bIsCompressed);
void CheckD3DResult(int hr, const char* szFile, int nLine);
unsigned char* Unswizzle4Byte(int nWidth, int nHeight, unsigned char* pSrc, int nFlag);
unsigned char* Unswizzle2Byte(int nWidth, int nHeight, unsigned char* pSrc, int nFlag);
unsigned char* Unswizzle1Byte(int nWidth, int nHeight, unsigned char* pSrc, int nFlag);
void FinalizeTextureState(STextureState* pState, CAurTextureData* pTexData, bool bLinear, int nFlag);

void CreateProcessedTexture(CAurTextureData* pTexData, int nUnused, int nLayer, bool bLinear) {
    unsigned char* pPixels = pTexData->GetPixelData();
    int nHeight = pTexData->GetHeight();
    int nWidth = pTexData->GetWidth();
    int nBytesPerPixel = pTexData->GetBytesPerPixel();
    int nDepth = pTexData->GetDepth();
    int nNumLayers = pTexData->GetNumLayers();
    bool bHasMips = pTexData->HasMipMaps();
    pTexData->GetFormatFlag();
    pTexData->GetExtraFlag();

    bool bIsSpecial = pTexData->IsProcedural() || pTexData->IsSpecialFormat();
    int nNumMips;
    if (bHasMips) {
        nNumMips = pTexData->GetNumMipLevels();
    } else {
        nNumMips = 1;
    }

    bool bIsCompressed = pTexData->GetCompressionType() > 0;
    if (g_pOverridePixelData != 0) {
        pPixels = g_pOverridePixelData;
        g_pOverridePixelData = 0;
    }

    int nMaxMips = 0;
    while (nWidth >= (1 << nMaxMips) && nHeight >= (1 << nMaxMips)) {
        nMaxMips++;
    }
    nMaxMips--;
    if (bIsCompressed) {
        nMaxMips = (nMaxMips - 2 >= 1) ? (nMaxMips - 2) : 1;
    }

    int nUploadMips = nNumMips;
    if (nNumMips >= nMaxMips) {
        nUploadMips = nMaxMips;
    }

    if (bIsSpecial) {
        if (!CheckSpecialTextureSupport()) {
            return;
        }
    }

    AllocateSingleTexture(g_nCurrentTextureSlot);

    int nFormatIndex;
    if (bIsSpecial) {
        nFormatIndex = 0;
    } else if (bIsCompressed) {
        nFormatIndex = pTexData->GetCompressedFormatIndex();
    } else {
        bLinear = bLinear || (nWidth & (nWidth - 1)) != 0 || (nHeight & (nHeight - 1)) != 0;
        if (nBytesPerPixel == 4) {
            nFormatIndex = 0;
        } else if (nBytesPerPixel == 3) {
            nFormatIndex = 1;
        } else if (nBytesPerPixel == 2) {
            nFormatIndex = 2;
        } else {
            nFormatIndex = 3;
        }
    }

    if (bLinear) {
        OutputDebugStringA("D3DRender::CreateProcessedTexture(): Linear texture format is used!\n");
    }

    IDirect3DTexture9* pD3DTexture = 0;
    unsigned char* pSrcData = pPixels;
    pTexData->GetCompressionType();
    if (nDepth != 1 || nNumLayers != 1) {
        pSrcData = pPixels + CalcLayerOffset(nLayer, nWidth, nHeight, nBytesPerPixel, nNumMips, bIsCompressed);
    }

    unsigned int d3dFmt = g_aD3DFormats[nFormatIndex];
    if (pTexData->IsForceA8R8G8B8()) {
        d3dFmt = 0x15;
        nUploadMips = nNumMips;
    }

    int hr = g_pD3DDevice->CreateTexture(
        nWidth,
        nHeight,
        (nNumMips == 1) ? 1 : 0,
        0,
        d3dFmt,
        1,
        &pD3DTexture,
        0
    );
    CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x147a);

    g_apD3DTextures[g_nCurrentTextureSlot] = pD3DTexture;
    g_pCurrentD3DTexture = pD3DTexture;

    int nFilterFlags = 5;
    for (int nMip = 0; nMip < nNumMips; nMip++) {
        int nMipW = nWidth >> nMip;
        int nMipH = nHeight >> nMip;
        IDirect3DSurface9* pSurface;
        hr = pD3DTexture->GetSurfaceLevel(nMip, &pSurface);
        CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x148e);

        if (nMip < nUploadMips) {
            D3DLOCKED_RECT lockedRect;
            hr = pSurface->LockRect(&lockedRect, 0, 0);
            CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x1493);

            unsigned char* pDst = (unsigned char*)lockedRect.pBits;
            int nMipSize = nMipH * nMipW * nBytesPerPixel;
            if (nFormatIndex == 7) {
                nMipSize /= 6;
            } else if (nFormatIndex == 8) {
                nMipSize /= 4;
            }
            if (nFormatIndex == 3 || nFormatIndex == 5) {
                nFilterFlags = 2;
                unsigned char* pTemp = Unswizzle1Byte(nMipW, nMipH, pSrcData, 0);
                for (int y = 0; y < nMipH; y++) {
                    unsigned char* pRow = pTemp + y * nMipW;
                    for (int x = 0; x < nMipW; x++) {
                        unsigned char val = pRow[x];
                        pDst[3] = val;
                        pDst[2] = val;
                        pDst[1] = val;
                        pDst[0] = val;
                        pDst += 4;
                    }
                }
                free(pTemp);
            } else if (nFormatIndex == 2 || nFormatIndex == 6 || nFormatIndex == 9) {
                unsigned char* pTemp = Unswizzle2Byte(nMipW, nMipH, pSrcData, 0);
                memcpy(pDst, pTemp, nMipSize);
                free(pTemp);
            } else if (nFormatIndex == 1) {
                memcpy(pDst, pSrcData, nMipSize);
            } else if (nFormatIndex == 0 || nFormatIndex == 4) {
                unsigned char* pTemp = Unswizzle4Byte(nMipW, nMipH, pSrcData, 0);
                memcpy(pDst, pTemp, nMipSize);
                free(pTemp);
            } else {
                memcpy(pDst, pSrcData, nMipSize);
            }
            pSrcData += nMipSize;
            pSurface->UnlockRect();
        }
        pSurface->Release();
    }

    if (nNumMips > nUploadMips) {
        D3DXFilterTexture(pD3DTexture, 0, nUploadMips - 1, nFilterFlags);
    }

    if (g_apTextureStates[g_nCurrentTextureSlot] == 0) {
        g_apTextureStates[g_nCurrentTextureSlot] = new STextureState();
    }
    g_pCurrentTextureState = g_apTextureStates[g_nCurrentTextureSlot];
    g_apTextureStates[g_nCurrentTextureSlot]->m_nStateFlags = 1;
    g_apTextureStates[g_nCurrentTextureSlot]->m_nTextureType = 4;
    FinalizeTextureState(g_pCurrentTextureState, pTexData, bLinear, 0);
}
