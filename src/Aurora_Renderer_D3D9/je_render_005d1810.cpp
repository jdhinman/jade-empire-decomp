// Function: je_render_005d1810
// Address:  0x005d1810 (741 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:54:26.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d1810
/*
 * Notes:
 * Role & Subsystem: D3D9 renderer helper (Aurora_Renderer_D3D9.cpp) that creates and binds an IDirect3DVolumeTexture9 from a CAuroraTexture, falling back to 2D texture upload when depth is zero.
 * 
 * Parameters & Key Structures:
 * - pTexture (CAuroraTexture*): Queried via virtual methods for pixel data (+0x54), depth (+0x8c), width (+0x68), height (+0x6c), bytes per pixel (+0x70), mip/flag/wrap metadata (+0x78, +0x7c, +0x90), filter mode (+0x94), and format table index (+0xbc).
 * - bUpdate (bool): When false, allocates a new 40-byte D3DSamplerState (+0x00..+0x24) with default address modes (3, W set to 2) and filter states (+0x1c..+0x24).
 * - nParam2 (int): Forwarded to UploadD3D9Texture2D when nDepth == 0.
 * 
 * Algorithm & Side Effects:
 * 1. If nDepth == 0, calls UploadD3D9Texture2D(pTexture, bUpdate, nParam2, 0) and returns.
 * 2. Creates a managed 1-level volume texture via IDirect3DDevice9::CreateVolumeTexture (+0x60) using g_aD3DFormatTable[nFormatIndex].
 * 3. Installs the texture into g_apTextureSlots[g_nCurrentTextureSlot], sets sampler filters from nFilterMode (min: 1->5, nonzero->8, 0->4; mag/mip: nonzero->5, 0->4), and releases any prior texture (+0x08).
 * 4. Updates g_pCurrentVolumeTexture, calls GetLevelDesc (+0x44) and LockBox (+0x4c), stages pixels in a temporary heap buffer (expanding 3-byte RGB to zero-padded 4-byte RGBA or copying raw bytes), calls UnlockBox (+0x50), and frees the buffer.
 * 
 * Edge Cases & Codegen:
 * - Preserves original port quirks: checking == 0 before deleting the sampler slot and staging into a freed temp buffer without copying into lockedBox.pBits.
 * - MSVC 7.1 /G7 tuning matches loop alignment, sub-by-1 counters, and register layout when the byte size expression is inlined directly into new[] and memset/memcpy.
 */

#include "je_common.h"
#include <string.h>

struct D3DVOLUME_DESC {
    unsigned int Format;
    unsigned int Type;
    unsigned int Usage;
    unsigned int Pool;
    unsigned int Width;
    unsigned int Height;
    unsigned int Depth;
};

struct D3DLOCKED_BOX {
    int RowPitch;
    int SlicePitch;
    void* pBits;
};

struct IDirect3DBaseTexture9 {
    virtual int __stdcall QueryInterface(void*, void**) = 0;
    virtual unsigned int __stdcall AddRef() = 0;
    virtual unsigned int __stdcall Release() = 0; // +0x08
};

struct IDirect3DVolumeTexture9 : public IDirect3DBaseTexture9 {
    virtual int __stdcall GetDevice(void**) = 0;          // +0x0c
    virtual int __stdcall SetPrivateData() = 0;           // +0x10
    virtual int __stdcall GetPrivateData() = 0;           // +0x14
    virtual int __stdcall FreePrivateData() = 0;          // +0x18
    virtual unsigned int __stdcall SetPriority(unsigned int) = 0; // +0x1c
    virtual unsigned int __stdcall GetPriority() = 0;     // +0x20
    virtual void __stdcall PreLoad() = 0;                 // +0x24
    virtual int __stdcall GetType() = 0;                  // +0x28
    virtual unsigned int __stdcall SetLOD(unsigned int) = 0; // +0x2c
    virtual unsigned int __stdcall GetLOD() = 0;          // +0x30
    virtual unsigned int __stdcall GetLevelCount() = 0;   // +0x34
    virtual int __stdcall SetAutoGenFilterType(int) = 0;  // +0x38
    virtual int __stdcall GetAutoGenFilterType() = 0;     // +0x3c
    virtual void __stdcall GenerateMipSubLevels() = 0;    // +0x40
    virtual int __stdcall GetLevelDesc(unsigned int Level, D3DVOLUME_DESC* pDesc) = 0; // +0x44
    virtual int __stdcall GetVolumeLevel(unsigned int Level, void** ppVolumeLevel) = 0; // +0x48
    virtual int __stdcall LockBox(unsigned int Level, D3DLOCKED_BOX* pLockedVolume, const void* pBox, unsigned int Flags) = 0; // +0x4c
    virtual int __stdcall UnlockBox(unsigned int Level) = 0; // +0x50
};

struct IDirect3DDevice9 {
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1C() = 0;
    virtual void V20() = 0;
    virtual void V24() = 0;
    virtual void V28() = 0;
    virtual void V2C() = 0;
    virtual void V30() = 0;
    virtual void V34() = 0;
    virtual void V38() = 0;
    virtual void V3C() = 0;
    virtual void V40() = 0;
    virtual void V44() = 0;
    virtual void V48() = 0;
    virtual void V4C() = 0;
    virtual void V50() = 0;
    virtual void V54() = 0;
    virtual void V58() = 0;
    virtual void V5C() = 0;
    virtual int __stdcall CreateVolumeTexture(
        unsigned int Width,
        unsigned int Height,
        unsigned int Depth,
        unsigned int Levels,
        unsigned int Usage,
        unsigned int Format,
        unsigned int Pool,
        IDirect3DVolumeTexture9** ppVolumeTexture,
        void** pSharedHandle
    ) = 0; // +0x60
};

struct CAuroraTexture {
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1C() = 0;
    virtual void V20() = 0;
    virtual void V24() = 0;
    virtual void V28() = 0;
    virtual void V2C() = 0;
    virtual void V30() = 0;
    virtual void V34() = 0;
    virtual void V38() = 0;
    virtual void V3C() = 0;
    virtual void V40() = 0;
    virtual void V44() = 0;
    virtual void V48() = 0;
    virtual void V4C() = 0;
    virtual void V50() = 0;
    virtual unsigned char* GetPixelData() = 0; // +0x54
    virtual void V58() = 0;
    virtual void V5C() = 0;
    virtual void V60() = 0;
    virtual void V64() = 0;
    virtual int GetWidth() = 0;                // +0x68
    virtual int GetHeight() = 0;               // +0x6c
    virtual int GetBytesPerPixel() = 0;        // +0x70
    virtual void V74() = 0;
    virtual int GetMipCount() = 0;             // +0x78
    virtual int GetFlags() = 0;                // +0x7c
    virtual void V80() = 0;
    virtual void V84() = 0;
    virtual void V88() = 0;
    virtual int GetDepth() = 0;                // +0x8c
    virtual int GetWrapMode() = 0;             // +0x90
    virtual int GetFilterMode() = 0;           // +0x94
    virtual void V98() = 0;
    virtual void V9C() = 0;
    virtual void VA0() = 0;
    virtual void VA4() = 0;
    virtual void VA8() = 0;
    virtual void VAC() = 0;
    virtual void VB0() = 0;
    virtual void VB4() = 0;
    virtual void VB8() = 0;
    virtual int GetFormatIndex() = 0;          // +0xbc
};

struct D3DSamplerState {
    unsigned int m_nField00;
    unsigned int m_nField04;
    unsigned int m_nField08;
    unsigned int m_nField0C;
    unsigned int m_nAddressU;
    unsigned int m_nAddressV;
    unsigned int m_nAddressW;
    unsigned int m_nMinFilter;
    unsigned int m_nMagFilter;
    unsigned int m_nMipFilter;

    D3DSamplerState()
        : m_nField00(0),
          m_nField04(0),
          m_nField08(0),
          m_nField0C(0),
          m_nAddressU(3),
          m_nAddressV(3),
          m_nAddressW(3),
          m_nMinFilter(5),
          m_nMagFilter(5),
          m_nMipFilter(5) {}
};

extern unsigned int g_aD3DFormatTable[];
extern IDirect3DDevice9* g_pD3DDevice;
extern IDirect3DBaseTexture9** g_apTextureSlots;
extern int g_nCurrentTextureSlot;
extern D3DSamplerState** g_apSamplerStates;
extern D3DSamplerState* g_pCurrentSamplerState;
extern IDirect3DVolumeTexture9* g_pCurrentVolumeTexture;

void UploadD3D9Texture2D(CAuroraTexture* pTexture, bool bUpdate, int nParam2, int nParam3);

void UploadD3D9VolumeTexture(CAuroraTexture* pTexture, bool bUpdate, int nParam2) {
    unsigned char* pSrcPixels = pTexture->GetPixelData();
    int nDepth = pTexture->GetDepth();
    int nWidth = pTexture->GetWidth();
    int nHeight = pTexture->GetHeight();
    int nBpp = pTexture->GetBytesPerPixel();
    pTexture->GetMipCount();
    pTexture->GetFlags();
    pTexture->GetWrapMode();
    int nFilterMode = pTexture->GetFilterMode();
    int nFormatIndex = pTexture->GetFormatIndex();

    if (nDepth == 0) {
        UploadD3D9Texture2D(pTexture, bUpdate, nParam2, 0);
        return;
    }

    IDirect3DVolumeTexture9* pVolTex;
    g_pD3DDevice->CreateVolumeTexture(
        nWidth,
        nHeight,
        nDepth,
        1,
        0,
        g_aD3DFormatTable[nFormatIndex],
        1,
        &pVolTex,
        0
    );

    IDirect3DBaseTexture9* pOldTex = g_apTextureSlots[g_nCurrentTextureSlot];
    g_apTextureSlots[g_nCurrentTextureSlot] = pVolTex;

    if (!bUpdate) {
        if (g_apSamplerStates[g_nCurrentTextureSlot] == 0) {
            delete g_apSamplerStates[g_nCurrentTextureSlot];
        }
        g_apSamplerStates[g_nCurrentTextureSlot] = new D3DSamplerState();
    }

    g_apSamplerStates[g_nCurrentTextureSlot]->m_nField0C = 1;
    g_apSamplerStates[g_nCurrentTextureSlot]->m_nField04 = 0;
    g_pCurrentSamplerState = g_apSamplerStates[g_nCurrentTextureSlot];
    g_pCurrentSamplerState->m_nAddressW = 2;

    if (nFilterMode == 1) {
        g_pCurrentSamplerState->m_nMinFilter = 5;
    } else {
        g_pCurrentSamplerState->m_nMinFilter = (nFilterMode != 0) ? 8 : 4;
    }

    unsigned int nMagMip = (nFilterMode != 0) ? 5 : 4;
    g_pCurrentSamplerState->m_nMagFilter = nMagMip;
    g_pCurrentSamplerState->m_nMipFilter = nMagMip;

    if (pOldTex != 0) {
        pOldTex->Release();
    }

    g_pCurrentVolumeTexture = pVolTex;

    D3DVOLUME_DESC desc;
    pVolTex->GetLevelDesc(0, &desc);

    D3DLOCKED_BOX lockedBox;
    pVolTex->LockBox(0, &lockedBox, 0, 0);

    unsigned char* pTempBuf;
    if (nBpp == 3) {
        pTempBuf = new unsigned char[nHeight * nWidth * nDepth * 4];
        memset(pTempBuf, 0, nHeight * nWidth * nDepth * 4);

        for (int y = 0; y < nHeight * nDepth; ++y) {
            for (int x = 0; x < nWidth; ++x) {
                pTempBuf[y * nWidth * 4 + x * 4 + 0] = pSrcPixels[y * nWidth * 3 + x * 3 + 0];
                pTempBuf[y * nWidth * 4 + x * 4 + 1] = pSrcPixels[y * nWidth * 3 + x * 3 + 1];
                pTempBuf[y * nWidth * 4 + x * 4 + 2] = pSrcPixels[y * nWidth * 3 + x * 3 + 2];
            }
        }
    } else {
        pTempBuf = new unsigned char[nBpp * nHeight * nWidth * nDepth];
        memcpy(pTempBuf, pSrcPixels, nBpp * nHeight * nWidth * nDepth);
    }

    pVolTex->UnlockBox(0);
    delete[] pTempBuf;
}
