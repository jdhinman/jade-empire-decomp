// Function: je_render_005d1b00
// Address:  0x005d1b00 (1035 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:14:08.228Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d1b00
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl volume (3D) texture creation and slice upload routine (VA 0x005D1B00, 1035 bytes, 347 instructions, local frame 0x28). Takes (AuroraTexture *pTex, int32_t unusedArg, int32_t fallbackArg); despite being a renderer helper, ECX is not read on entry and it returns with plain ret. Queries pTex virtual accessors for pixel data (+0x54), depth (+0x8c), width (+0x68), height (+0x6c), bytes-per-pixel (+0x70), three unused metadata getters (+0x78, +0x7c, +0x90), filter mode (+0x94), and compression flag (+0x84). Determines internal format index via compressed format (+0xb0) when compressed > 0, otherwise maps bpp 4/3/2/other to indices 0/1/2/3, looks up the D3DFORMAT table, and overrides to D3DFMT_A8R8G8B8 (0x15) if vfn +0x40 returns true. Computes slice byte size as bpp * height * width, dividing by 6 for format 7 (DXT1) or 4 for format 8 (DXT3/5). Calls IDirect3DDevice9::CreateVolumeTexture (vtable +0x60, 1 mip level, usage 0, D3DPOOL_MANAGED=1). On failure (HRESULT < 0), logs pTex->GetName() (+0x58) and depth, stores pData in a global pointer, and falls back to Load2DTextureFallback(pTex, 0, fallbackArg, 0). On success, stores the volume texture in the global slot array, locks level 0 via LockBox (+0x4c), validates the HRESULT at source line 0xF8B (3979), and uploads each depth slice using format-specific conversion helpers (3|5 expands 8-bit to 4-byte grayscale RGBA while mutating pDst directly; 2|6|9 converts 16-bit; 1 and default memcpy directly; 0|4 converts 32-bit; all converted buffers freed via operator delete[]). After UnlockBox (+0x50), lazily allocates and initializes a 40-byte (0x28) TextureState object (fields +0x00..+0x0c = 0, +0x10..+0x18 = 3, +0x1c..+0x24 = 5), updates flags (+0x04=1, +0x0c=1, +0x18=2), and configures filter states (+0x1c = 5/4/8 for mode 1/0/other; +0x20 and +0x24 = 4 if mode 0 else 5). Edge cases: depth <= 0 skips the slice loop cleanly; 8-bit volume textures with depth > 1 advance pDst by both width*height*4 and lockedBox.slicePitch.
 */

#include "je_common.h"
#include <string.h>

struct D3DLockedBox {
    int32_t rowPitch;
    int32_t slicePitch;
    void *pBits;
};

struct IDirect3DVolumeTexture9 {
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0c() = 0;
    virtual void v10() = 0;
    virtual void v14() = 0;
    virtual void v18() = 0;
    virtual void v1c() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void v2c() = 0;
    virtual void v30() = 0;
    virtual void v34() = 0;
    virtual void v38() = 0;
    virtual void v3c() = 0;
    virtual void v40() = 0;
    virtual void v44() = 0;
    virtual void v48() = 0;
    virtual int32_t __stdcall LockBox(uint32_t level, D3DLockedBox *pLockedVolume, const void *pBox, uint32_t flags) = 0;
    virtual int32_t __stdcall UnlockBox(uint32_t level) = 0;
};

struct IDirect3DDevice9 {
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0c() = 0;
    virtual void v10() = 0;
    virtual void v14() = 0;
    virtual void v18() = 0;
    virtual void v1c() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void v2c() = 0;
    virtual void v30() = 0;
    virtual void v34() = 0;
    virtual void v38() = 0;
    virtual void v3c() = 0;
    virtual void v40() = 0;
    virtual void v44() = 0;
    virtual void v48() = 0;
    virtual void v4c() = 0;
    virtual void v50() = 0;
    virtual void v54() = 0;
    virtual void v58() = 0;
    virtual void v5c() = 0;
    virtual int32_t __stdcall CreateVolumeTexture(uint32_t width, uint32_t height, uint32_t depth, uint32_t levels, uint32_t usage, uint32_t format, uint32_t pool, IDirect3DVolumeTexture9 **ppVolumeTexture, void **pSharedHandle) = 0;
};

struct AuroraTexture {
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0c() = 0;
    virtual void v10() = 0;
    virtual void v14() = 0;
    virtual void v18() = 0;
    virtual void v1c() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void v2c() = 0;
    virtual void v30() = 0;
    virtual void v34() = 0;
    virtual void v38() = 0;
    virtual void v3c() = 0;
    virtual bool ForceA8R8G8B8() = 0;
    virtual void v44() = 0;
    virtual void v48() = 0;
    virtual void v4c() = 0;
    virtual void v50() = 0;
    virtual uint8_t *GetImageData() = 0;
    virtual const char *GetName() = 0;
    virtual void v5c() = 0;
    virtual void v60() = 0;
    virtual void v64() = 0;
    virtual int32_t GetWidth() = 0;
    virtual int32_t GetHeight() = 0;
    virtual int32_t GetBytesPerPixel() = 0;
    virtual void v74() = 0;
    virtual int32_t GetVfn78() = 0;
    virtual int32_t GetVfn7c() = 0;
    virtual void v80() = 0;
    virtual int32_t IsCompressed() = 0;
    virtual void v88() = 0;
    virtual int32_t GetDepth() = 0;
    virtual int32_t GetVfn90() = 0;
    virtual int32_t GetFilterMode() = 0;
    virtual void v98() = 0;
    virtual void v9c() = 0;
    virtual void va0() = 0;
    virtual void va4() = 0;
    virtual void va8() = 0;
    virtual void vac() = 0;
    virtual int32_t GetCompressedFormat() = 0;
};

struct TextureState {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
    int32_t field_1c;
    int32_t field_20;
    int32_t field_24;

    TextureState() {
        field_00 = 0;
        field_04 = 0;
        field_08 = 0;
        field_0c = 0;
        field_10 = 3;
        field_14 = 3;
        field_18 = 3;
        field_1c = 5;
        field_20 = 5;
        field_24 = 5;
    }
};

extern uint32_t g_aD3DFormats[];
extern IDirect3DDevice9 *g_pD3DDevice;
extern const char g_szCreateVolErr[];
extern const char g_szSourceFile[];
extern uint8_t *g_pFallbackData;
extern IDirect3DVolumeTexture9 **g_ppVolumeTextures;
extern int32_t g_nCurTexSlot;
extern TextureState **g_ppTexStates;
extern TextureState *g_pCurTexState;

extern "C" {
    void LogError(const char *fmt, ...);
    void Load2DTextureFallback(AuroraTexture *pTex, int32_t a, int32_t b, int32_t c);
    void CheckD3DResult(int32_t hr, const char *file, int32_t line);
    uint8_t *ConvertSlice32(int32_t width, int32_t height, uint8_t *pData, int32_t flags);
    uint8_t *ConvertSlice16(int32_t width, int32_t height, uint8_t *pData, int32_t flags);
    uint8_t *ConvertSlice8(int32_t width, int32_t height, uint8_t *pData, int32_t flags);
}

void sub_005d1b00(AuroraTexture *pTex, int32_t unusedArg, int32_t fallbackArg) {
    uint8_t *pData = pTex->GetImageData();
    int32_t depth = pTex->GetDepth();
    int32_t width = pTex->GetWidth();
    int32_t height = pTex->GetHeight();
    int32_t bpp = pTex->GetBytesPerPixel();
    pTex->GetVfn78();
    pTex->GetVfn7c();
    pTex->GetVfn90();
    int32_t filterMode = pTex->GetFilterMode();
    int32_t isCompressed = pTex->IsCompressed();

    int32_t formatIdx;
    if (isCompressed > 0) {
        formatIdx = pTex->GetCompressedFormat();
    } else if (bpp == 4) {
        formatIdx = 0;
    } else if (bpp == 3) {
        formatIdx = 1;
    } else if (bpp == 2) {
        formatIdx = 2;
    } else {
        formatIdx = 3;
    }

    uint32_t d3dFormat = g_aD3DFormats[formatIdx];
    if (pTex->ForceA8R8G8B8()) {
        d3dFormat = 21;
    }

    int32_t sliceSize = bpp * height * width;
    if (formatIdx == 7) {
        sliceSize /= 6;
    } else if (formatIdx == 8) {
        sliceSize /= 4;
    }

    IDirect3DVolumeTexture9 *pVolTex;
    int32_t hr = g_pD3DDevice->CreateVolumeTexture(width, height, depth, 1, 0, d3dFormat, 1, &pVolTex, 0);
    if (hr < 0) {
        LogError(g_szCreateVolErr, pTex->GetName(), depth);
        g_pFallbackData = pData;
        Load2DTextureFallback(pTex, 0, fallbackArg, 0);
        return;
    }

    g_ppVolumeTextures[g_nCurTexSlot] = pVolTex;
    D3DLockedBox lockedBox;
    hr = pVolTex->LockBox(0, &lockedBox, 0, 0);
    CheckD3DResult(hr, g_szSourceFile, 0xf8b);

    uint8_t *pDst = (uint8_t *)lockedBox.pBits;
    for (int32_t z = 0; z < depth; z++) {
        if (formatIdx == 3 || formatIdx == 5) {
            uint8_t *pConv = ConvertSlice8(width, height, pData, 0);
            for (int32_t y = 0; y < height; y++) {
                for (int32_t x = 0; x < width; x++) {
                    uint8_t val = pConv[y * width + x];
                    pDst[3] = val;
                    pDst[2] = val;
                    pDst[1] = val;
                    pDst[0] = val;
                    pDst += 4;
                }
            }
            delete[] pConv;
        } else if (formatIdx == 2 || formatIdx == 6 || formatIdx == 9) {
            uint8_t *pConv = ConvertSlice16(width, height, pData, 0);
            memcpy(pDst, pConv, sliceSize);
            delete[] pConv;
        } else if (formatIdx == 1) {
            memcpy(pDst, pData, sliceSize);
        } else if (formatIdx == 0 || formatIdx == 4) {
            uint8_t *pConv = ConvertSlice32(width, height, pData, 0);
            memcpy(pDst, pConv, sliceSize);
            delete[] pConv;
        } else {
            memcpy(pDst, pData, sliceSize);
        }
        pData += sliceSize;
        pDst += lockedBox.slicePitch;
    }

    pVolTex->UnlockBox(0);

    if (g_ppTexStates[g_nCurTexSlot] == 0) {
        g_ppTexStates[g_nCurTexSlot] = new TextureState();
    }
    g_pCurTexState = g_ppTexStates[g_nCurTexSlot];
    g_ppTexStates[g_nCurTexSlot]->field_0c = 1;
    g_ppTexStates[g_nCurTexSlot]->field_04 = 1;
    g_ppTexStates[g_nCurTexSlot]->field_18 = 2;

    if (filterMode == 1) {
        g_pCurTexState->field_1c = 5;
    } else {
        g_pCurTexState->field_1c = (filterMode == 0) ? 4 : 8;
    }
    g_pCurTexState->field_20 = (filterMode == 0) ? 4 : 5;
    g_pCurTexState->field_24 = (filterMode == 0) ? 4 : 5;
}
