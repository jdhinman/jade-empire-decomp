// Function: je_render_005db490
// Address:  0x005db490 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:39:14.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db490
/*
 * Notes:
 * Purpose: Uploads a 2D 32-bit integer visibility/mask buffer (pSrc, stride = m_nWidth) into a 16-bit Direct3D 9 texture (m_pTexture) in Aurora_Renderer_D3D9.cpp. Each non-zero source texel is written as 0xFFFF (-1) and each zero texel is written as 0x0000, matching a 16-bit mask/alpha/R5G6B5/A4R4G4B4/L16 texture format.
 * Struct layout (CAuroraTextureD3D9): +0x00 m_unk0 (4B, header/flags or vptr); +0x04 m_pTexture (IDirect3DTexture9*); +0x08 m_nWidth (int, texels); +0x0C m_nHeight (int, texels). IDirect3DTexture9 COM vtable calls LockRect at +0x4C (index 19, __stdcall, 4 args + this) and UnlockRect at +0x50 (index 20, __stdcall, 1 arg + this).
 * ABI & codegen rationale: __thiscall member function taking one stack argument (const int* pSrc, ret 0x4) with a 12-byte local frame (sub esp, 0xC) holding the spilled local IDirect3DTexture9* pTexture (-0x0C) and D3DLOCKED_RECT lockedRect (-0x08). Caching m_pTexture in a local pointer prevents MSVC 2003 from reloading [esi+0x4] after writes through pDst (alias safety) and matches the prologue spill and post-loop reload. Shifting lockedRect.Pitch >>= 1 converts byte pitch to 16-bit element pitch in place (sar DWORD PTR [esp+0x10], 1). Casting the ternary (val ? -1 : 0) to signed int16_t lets MSVC emit neg ecx / sbb ecx, ecx followed directly by mov WORD PTR [edi+ebp*2], cx without an extra 0xFFFF mask.
 * Edge cases: If m_pTexture is NULL the function returns immediately without locking. If m_nHeight <= 0 the loops are skipped entirely and UnlockRect(0) is called directly. If m_nWidth <= 0 the inner loop is skipped per row without clobbering ebp. Note that LockRect return HRESULT is unchecked and pSrc is assumed non-null with at least m_nWidth * m_nHeight ints when both dimensions are positive.
 */

#include "je_common.h"

struct D3DLOCKED_RECT {
    int Pitch;
    void* pBits;
};

struct IDirect3DTexture9 {
    virtual int __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int __stdcall GetDevice(void**) = 0;
    virtual int __stdcall SetPrivateData(void*, const void*, uint32_t, uint32_t) = 0;
    virtual int __stdcall GetPrivateData(void*, void*, uint32_t*) = 0;
    virtual int __stdcall FreePrivateData(void*) = 0;
    virtual uint32_t __stdcall SetPriority(uint32_t) = 0;
    virtual uint32_t __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual int __stdcall GetType() = 0;
    virtual uint32_t __stdcall SetLOD(uint32_t) = 0;
    virtual uint32_t __stdcall GetLOD() = 0;
    virtual uint32_t __stdcall GetLevelCount() = 0;
    virtual int __stdcall SetAutoGenFilterType(int) = 0;
    virtual int __stdcall GetAutoGenFilterType() = 0;
    virtual void __stdcall GenerateMipSubLevels() = 0;
    virtual int __stdcall GetLevelDesc(uint32_t, void*) = 0;
    virtual int __stdcall GetSurfaceLevel(uint32_t, void**) = 0;
    virtual int __stdcall LockRect(uint32_t Level, D3DLOCKED_RECT* pLockedRect, const void* pRect, uint32_t Flags) = 0;
    virtual int __stdcall UnlockRect(uint32_t Level) = 0;
};

struct CAuroraTextureD3D9 {
    uint32_t m_unk0;
    IDirect3DTexture9* m_pTexture;
    int m_nWidth;
    int m_nHeight;

    void sub_005db490(const int* pSrc);
};

void CAuroraTextureD3D9::sub_005db490(const int* pSrc) {
    IDirect3DTexture9* pTexture = m_pTexture;
    if (pTexture == 0) {
        return;
    }
    D3DLOCKED_RECT lockedRect;
    pTexture->LockRect(0, &lockedRect, 0, 0);
    lockedRect.Pitch >>= 1;
    int16_t* pDst = (int16_t*)lockedRect.pBits;
    for (int y = 0; y < m_nHeight; ++y) {
        for (int x = 0; x < m_nWidth; ++x) {
            pDst[y * lockedRect.Pitch + x] = (int16_t)(pSrc[y * m_nWidth + x] ? -1 : 0);
        }
    }
    pTexture->UnlockRect(0);
}
