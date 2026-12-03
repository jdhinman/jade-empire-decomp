// Function: je_render_005db390
// Address:  0x005db390 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:35.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db390
/*
 * Notes:
 * Purpose: Extracts a 32-bit binary mask (0 or 1 per pixel) from a 16-bit D3D9 texture (such as an alpha/collision/visibility mask texture in Aurora_Renderer_D3D9.cpp) into a caller-supplied int/uint32_t output array of size m_nWidth * m_nHeight. Struct layout of CAuroraTextureD3D9 (this in ecx): +0x00 unknown 4-byte field (vtable/header), +0x04 IDirect3DTexture9* m_pTexture, +0x08 int m_nWidth, +0x0c int m_nHeight. ABI and codegen details: __thiscall member function with one 4-byte stack argument (int* pOut, cleaned with ret 0x4) and 12-byte local frame (4-byte spilled pTex plus 8-byte D3DLOCKED_RECT). Caching m_pTexture in a local pointer allows MSVC 2003 to avoid reloading [edi+0x4] across writes to pOut, emitting the exact [esp+0x8]/[esp+0x10] spill and reload around the inner loop. Halving lockedRect.Pitch in-place via >>= 1 converts the byte pitch to a 16-bit word stride with a single memory sar instruction while keeping Pitch addressable so the optimizer retains the y * lockedRect.Pitch + x indexing rather than strength-reducing pointers. Edge cases: returns immediately without locking if m_pTexture is null; safely locks and immediately unlocks level 0 if m_nHeight <= 0; skips inner-loop texel reads and preserves ebx if m_nWidth <= 0; assumes mip level 0 LockRect succeeds and exposes 16-bit texels.
 */

#include "je_common.h"

struct D3DLOCKED_RECT {
    int Pitch;
    void* pBits;
};

struct IDirect3DTexture9 {
    virtual long __stdcall QueryInterface(const void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetDevice(void**) = 0;
    virtual long __stdcall SetPrivateData(const void*, const void*, unsigned long, unsigned long) = 0;
    virtual long __stdcall GetPrivateData(const void*, void*, unsigned long*) = 0;
    virtual long __stdcall FreePrivateData(const void*) = 0;
    virtual unsigned long __stdcall SetPriority(unsigned long) = 0;
    virtual unsigned long __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual int __stdcall GetType() = 0;
    virtual unsigned long __stdcall SetLOD(unsigned long) = 0;
    virtual unsigned long __stdcall GetLOD() = 0;
    virtual unsigned long __stdcall GetLevelCount() = 0;
    virtual long __stdcall SetAutoGenFilterType(int) = 0;
    virtual int __stdcall GetAutoGenFilterType() = 0;
    virtual void __stdcall GenerateMipSubLevels() = 0;
    virtual long __stdcall GetLevelDesc(unsigned int, void*) = 0;
    virtual long __stdcall GetSurfaceLevel(unsigned int, void**) = 0;
    virtual long __stdcall LockRect(unsigned int Level, D3DLOCKED_RECT* pLockedRect, const void* pRect, unsigned long Flags) = 0;
    virtual long __stdcall UnlockRect(unsigned int Level) = 0;
};

class CAuroraTextureD3D9 {
public:
    uint32_t m_nUnk00;
    IDirect3DTexture9* m_pTexture;
    int m_nWidth;
    int m_nHeight;

    void sub_005db390(int* pOut);
};

void CAuroraTextureD3D9::sub_005db390(int* pOut) {
    IDirect3DTexture9* pTex = m_pTexture;
    if (pTex != 0) {
        D3DLOCKED_RECT lockedRect;
        pTex->LockRect(0, &lockedRect, 0, 0);
        lockedRect.Pitch >>= 1;
        uint16_t* pBits = (uint16_t*)lockedRect.pBits;
        for (int y = 0; y < m_nHeight; ++y) {
            for (int x = 0; x < m_nWidth; ++x) {
                pOut[y * m_nWidth + x] = (pBits[y * lockedRect.Pitch + x] != 0);
            }
        }
        pTex->UnlockRect(0);
    }
}
