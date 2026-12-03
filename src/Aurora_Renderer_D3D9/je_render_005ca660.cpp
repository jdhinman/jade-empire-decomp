// Function: je_render_005ca660
// Address:  0x005ca660 (1073 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:14:17.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca660
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl cubemap texture upload function (VA 0x005CA660, 1073 bytes, 355 instructions). Takes one AurTexture* argument and uploads all six cubemap faces and their mipmap chain into a newly created D3DPOOL_MANAGED IDirect3DCubeTexture9 via D3DXCreateCubeTexture (passing Levels = (numMipLevels == 1) ? 1 : 0). Queries source texture vtable slots +0x6c (height), +0x54 (pixel buffer), +0x68 (width/edge length), +0x70 (bytes per pixel), +0x78/+0x7c (auxiliary queries), +0x90 (hasMipMaps), +0x74 (numMipLevels), +0x94 (filterMode), +0x84 (format flag), and +0xb0 (explicit format). When format flag <= 0, maps bpp 4/3/2/other to internal formats 0/1/2/3; DXT formats 7 and 8 divide mip byte size by 6 and 4 respectively. For each of 6 faces and each mip level, locks the D3D9 cubemap surface (GetCubeMapSurface vtable +0x48, LockRect +0x34, UnlockRect +0x38, Release +0x08), unswizzles Xbox-swizzled formats via 8-bit (formats 3,5 -> 0x00595a40), 16-bit (formats 2,6,9 -> 0x00595b60), or 32-bit (formats 0,4 -> 0x00595c80) helpers followed by memcpy and delete[], or directly memcpy's format 1 (24-bit) and compressed formats, then pads pData to a 128-byte (0x80) boundary after each face. Binds the new cubemap into g_ppTextures[slot], lazily allocates a 40-byte (0x28) TexState with defaults (0,0,0,0, 3,3,3, 5,5,5), sets cubemap/wrap flags (+0x08/+0x10/+0x14 = 1, +0x04 = 1) and min/mag/mip filters (+0x1c/+0x20/+0x24) from filterMode and numMipLevels, releases any prior texture via IUnknown::Release (+0x08), and caches the active cubemap pointer.
 */

#include "je_common.h"
#include <string.h>
#include <stdlib.h>

struct D3DLOCKED_RECT {
    int32_t Pitch;
    void *pBits;
};

struct IDirect3DSurface9 {
    virtual int32_t __stdcall vfn_00();
    virtual uint32_t __stdcall vfn_04();
    virtual uint32_t __stdcall Release();
    virtual int32_t __stdcall vfn_0c();
    virtual int32_t __stdcall vfn_10();
    virtual int32_t __stdcall vfn_14();
    virtual int32_t __stdcall vfn_18();
    virtual int32_t __stdcall vfn_1c();
    virtual int32_t __stdcall vfn_20();
    virtual int32_t __stdcall vfn_24();
    virtual int32_t __stdcall vfn_28();
    virtual int32_t __stdcall vfn_2c();
    virtual int32_t __stdcall vfn_30();
    virtual int32_t __stdcall LockRect(D3DLOCKED_RECT *pLockedRect, const void *pRect, uint32_t Flags);
    virtual int32_t __stdcall UnlockRect();
};

struct IDirect3DBaseTexture9 {
    virtual int32_t __stdcall vfn_00();
    virtual uint32_t __stdcall vfn_04();
    virtual uint32_t __stdcall Release();
};

struct IDirect3DCubeTexture9 : public IDirect3DBaseTexture9 {
    virtual int32_t __stdcall vfn_0c();
    virtual int32_t __stdcall vfn_10();
    virtual int32_t __stdcall vfn_14();
    virtual int32_t __stdcall vfn_18();
    virtual int32_t __stdcall vfn_1c();
    virtual int32_t __stdcall vfn_20();
    virtual int32_t __stdcall vfn_24();
    virtual int32_t __stdcall vfn_28();
    virtual int32_t __stdcall vfn_2c();
    virtual int32_t __stdcall vfn_30();
    virtual int32_t __stdcall vfn_34();
    virtual int32_t __stdcall vfn_38();
    virtual int32_t __stdcall vfn_3c();
    virtual int32_t __stdcall vfn_40();
    virtual int32_t __stdcall vfn_44();
    virtual int32_t __stdcall GetCubeMapSurface(uint32_t FaceType, uint32_t Level, IDirect3DSurface9 **ppCubeMapSurface);
};

struct IDirect3DDevice9;

struct AurTexture {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual uint8_t *GetData();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual int32_t GetWidth();
    virtual int32_t GetHeight();
    virtual int32_t GetBPP();
    virtual int32_t GetNumMipMaps();
    virtual int32_t GetUnk78();
    virtual int32_t GetUnk7C();
    virtual void vfn_80();
    virtual int32_t GetFormatFlag();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual bool HasMipMaps();
    virtual int32_t GetFilterMode();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual int32_t GetTexFormat();
};

struct TexState {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t wrapU;
    uint32_t wrapV;
    uint32_t wrapW;
    uint32_t minFilter;
    uint32_t magFilter;
    uint32_t mipFilter;

    TexState() throw()
        : field_00(0), field_04(0), field_08(0), field_0c(0),
          wrapU(3), wrapV(3), wrapW(3),
          minFilter(5), magFilter(5), mipFilter(5) {}
};

extern IDirect3DDevice9 *g_pD3DDevice;
extern IDirect3DBaseTexture9 **g_ppTextures;
extern TexState **g_ppTexStates;
extern int32_t g_nCurrentTexSlot;
extern TexState *g_pCurrentTexState;
extern IDirect3DBaseTexture9 *g_pCurrentTexture;
extern uint32_t g_aD3DFormats[16];
extern const char g_szFileName[];

extern "C" {
    int32_t __stdcall D3DXCreateCubeTexture(IDirect3DDevice9 *pDevice, uint32_t Size, uint32_t MipLevels, uint32_t Usage, uint32_t Format, uint32_t Pool, IDirect3DCubeTexture9 **ppCubeTexture);
    void CheckD3DResult(int32_t hr, const char *file, int32_t line);
    uint8_t *Unswizzle8(int32_t w, int32_t h, uint8_t *data, int32_t flags);
    uint8_t *Unswizzle16(int32_t w, int32_t h, uint8_t *data, int32_t flags);
    uint8_t *Unswizzle32(int32_t w, int32_t h, uint8_t *data, int32_t flags);
}

void sub_005ca660(AurTexture *pTex) {
    pTex->GetHeight();
    uint8_t *pData = pTex->GetData();
    int32_t width = pTex->GetWidth();
    int32_t bpp = pTex->GetBPP();
    pTex->GetUnk78();
    pTex->GetUnk7C();

    int32_t maxMips = 0;
    while (width >= (1 << maxMips)) {
        maxMips++;
    }

    int32_t numMipLevels;
    if (pTex->HasMipMaps()) {
        numMipLevels = pTex->GetNumMipMaps();
    } else {
        numMipLevels = 1;
    }

    int32_t filterMode = pTex->GetFilterMode();

    int32_t texFormat;
    if (pTex->GetFormatFlag() > 0) {
        texFormat = pTex->GetTexFormat();
    } else if (bpp == 4) {
        texFormat = 0;
    } else if (bpp == 3) {
        texFormat = 1;
    } else if (bpp == 2) {
        texFormat = 2;
    } else {
        texFormat = 3;
    }

    IDirect3DBaseTexture9 *pOldTex = g_ppTextures[g_nCurrentTexSlot];
    IDirect3DCubeTexture9 *pCubeTex;
    int32_t hr = D3DXCreateCubeTexture(
        g_pD3DDevice,
        width,
        (numMipLevels == 1) ? 1 : 0,
        0,
        g_aD3DFormats[texFormat],
        1,
        &pCubeTex
    );
    CheckD3DResult(hr, g_szFileName, 0x1129);

    for (int32_t face = 0; face < 6; face++) {
        int32_t faceBytes = 0;
        for (int32_t mip = 0; mip < numMipLevels; mip++) {
            int32_t mipSize = width >> mip;
            int32_t mipBytes = mipSize * mipSize * bpp;
            if (texFormat == 7) {
                mipBytes /= 6;
            } else if (texFormat == 8) {
                mipBytes /= 4;
            }

            if (mip < numMipLevels) {
                IDirect3DSurface9 *pSurface;
                hr = pCubeTex->GetCubeMapSurface(face, mip, &pSurface);
                CheckD3DResult(hr, g_szFileName, 0x1142);
                D3DLOCKED_RECT lockedRect;
                hr = pSurface->LockRect(&lockedRect, 0, 0);
                CheckD3DResult(hr, g_szFileName, 0x1145);
                void *pDst = lockedRect.pBits;

                if (texFormat == 3 || texFormat == 5) {
                    uint8_t *pTemp = Unswizzle8(mipSize, mipSize, pData, 0);
                    memcpy(pDst, pTemp, mipBytes);
                    delete[] pTemp;
                } else if (texFormat == 2 || texFormat == 6 || texFormat == 9) {
                    uint8_t *pTemp = Unswizzle16(mipSize, mipSize, pData, 0);
                    memcpy(pDst, pTemp, mipBytes);
                    delete[] pTemp;
                } else if (texFormat == 1) {
                    memcpy(pDst, pData, mipBytes);
                } else if (texFormat == 0 || texFormat == 4) {
                    uint8_t *pTemp = Unswizzle32(mipSize, mipSize, pData, 0);
                    memcpy(pDst, pTemp, mipBytes);
                    delete[] pTemp;
                } else {
                    memcpy(pDst, pData, mipBytes);
                }

                pSurface->UnlockRect();
                pSurface->Release();
            }

            pData += mipBytes;
            faceBytes += mipBytes;
        }

        int32_t rem = faceBytes % 128;
        if (rem != 0) {
            pData += 128 - rem;
        }
    }

    g_ppTextures[g_nCurrentTexSlot] = pCubeTex;
    if (g_ppTexStates[g_nCurrentTexSlot] == 0) {
        g_ppTexStates[g_nCurrentTexSlot] = new TexState();
    }
    g_pCurrentTexState = g_ppTexStates[g_nCurrentTexSlot];
    g_ppTexStates[g_nCurrentTexSlot]->field_08 = 1;
    g_ppTexStates[g_nCurrentTexSlot]->wrapU = 1;
    g_ppTexStates[g_nCurrentTexSlot]->wrapV = 1;
    if (filterMode == 1) {
        g_ppTexStates[g_nCurrentTexSlot]->minFilter = 5;
    } else if (filterMode == 0) {
        g_ppTexStates[g_nCurrentTexSlot]->minFilter = 4;
    } else {
        g_ppTexStates[g_nCurrentTexSlot]->minFilter = 8;
    }
    g_ppTexStates[g_nCurrentTexSlot]->magFilter = (filterMode == 0) ? 4 : 5;
    g_ppTexStates[g_nCurrentTexSlot]->mipFilter = (numMipLevels != 1)
        ? ((filterMode == 0) ? 7 : 6)
        : ((filterMode == 0) ? 4 : 5);
    if (pOldTex != 0) {
        pOldTex->Release();
    }
    g_ppTexStates[g_nCurrentTexSlot]->field_04 = 1;
    g_pCurrentTexture = pCubeTex;
}
