// Function: je_render_005cbbc0
// Address:  0x005cbbc0 (812 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:19:48.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cbbc0
/*
 * Notes:
 * CreateNormalizationCubeMap constructs and populates a Direct3D 9 normalization cube map (`D3DFMT_X8R8G8B8`, managed pool) for per-pixel lighting vector normalization in the Aurora renderer.
 * 
 * Parameters & Globals:
 * - `nSize` (`uint32_t`, `__cdecl`): Edge length in texels for each of the 6 square cube-map faces.
 * - `g_nCurrentTextureSlot` (`int`): Index into `g_ppTexInfoTable` (`CTextureInfo**`) and `g_ppTextureTable` (`IDirect3DCubeTexture9**`).
 * - `g_pActiveTexInfo` (`CTextureInfo*`): Updated with the current slot's metadata (`+0x08` `m_bIsCubeMap = 1`, `+0x10` `m_nMagFilter = 2`, `+0x14` `m_nMinFilter = 2`, `+0x1c/+0x20/+0x24` `m_nAddrU/V/W = 5`).
 * - `g_pD3DDevice` (`IDirect3DDevice9*`): Used to call `CreateCubeTexture(nSize, 1, 0, 0x16, 1, &pCubeTex, 0)`.
 * - `g_pActiveCubeTexture` (`IDirect3DCubeTexture9*`): Bound active cube texture handle.
 * 
 * Algorithm & Side Effects:
 * 1. Configures sampler/cube-map state flags on the current texture slot's `CTextureInfo`, creates the new `IDirect3DCubeTexture9`, installs it into `g_ppTextureTable[g_nCurrentTextureSlot]` (releasing any prior texture via COM `Release`), and stores it in `g_pActiveCubeTexture`.
 * 2. Allocates a temporary `nSize * nSize * 4`-byte pixel buffer via `malloc`.
 * 3. For each of the 6 cube faces (`0..5`: `+X, -X, +Y, -Y, +Z, -Z`), acquires the face surface via `GetCubeMapSurface(nFace, 0, &pSurface)` and iterates `y, x` in `[0, nSize)`:
 *    - Maps `u, v` to `[-1, 1]` via `((float)coord / (float)(int)(nSize - 1)) * 2.0f - 1.0f`.
 *    - Builds the face direction vector `vNorm` via a 6-case `switch (nFace)` and normalizes it in-place with `D3DXVec3Normalize(&vNorm, &vNorm)`.
 *    - Packs `(vNorm.x, vNorm.y, vNorm.z)` into `0x7Frrggbb` using `(uint32_t)((c + 1.0f) * 127.5)` shifted sequentially into a `uint32_t` pixel.
 * 4. Locks the surface (`LockRect`), copies the buffer with intrinsic `memcpy` (`rep movsd; rep movsb`), calls `UnlockRect` and `Release`, and frees the temporary buffer via `free`.
 * 
 * Codegen Details:
 * Casting `(vNorm.* + 1.0f) * 127.5` (double precision) to `uint32_t` triggers MSVC 7.1 `/G7` 8-byte stack alignment (`and esp, 0xfffffff8`) and inline 64-bit `fistp QWORD PTR [esp+0x30]` conversions, while `nPixel = (nPixel << 8) | ...` starting from `0x7f` produces the exact `or dh, 0x7f; shl edx, 8; or edx, eax; shl edx, 8; or edx, ecx` packing sequence across all 229 instructions.
 */

#include "je_common.h"

extern "C" void* __cdecl malloc(unsigned int nSize);
extern "C" void __cdecl free(void* pMem);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);

struct D3DXVECTOR3 {
    float x, y, z;
};

extern "C" D3DXVECTOR3* __stdcall D3DXVec3Normalize(D3DXVECTOR3* pOut, const D3DXVECTOR3* pV);

struct D3DLOCKED_RECT {
    int Pitch;
    void* pBits;
};

struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall VFunc0c() = 0;
    virtual long __stdcall VFunc10() = 0;
    virtual long __stdcall VFunc14() = 0;
    virtual long __stdcall VFunc18() = 0;
    virtual long __stdcall VFunc1c() = 0;
    virtual long __stdcall VFunc20() = 0;
    virtual long __stdcall VFunc24() = 0;
    virtual long __stdcall VFunc28() = 0;
    virtual long __stdcall VFunc2c() = 0;
    virtual long __stdcall VFunc30() = 0;
    virtual long __stdcall LockRect(D3DLOCKED_RECT* pLockedRect, const void* pRect, uint32_t Flags) = 0;
    virtual long __stdcall UnlockRect() = 0;
};

struct IDirect3DCubeTexture9 {
    virtual long __stdcall QueryInterface(void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall VFunc0c() = 0;
    virtual long __stdcall VFunc10() = 0;
    virtual long __stdcall VFunc14() = 0;
    virtual long __stdcall VFunc18() = 0;
    virtual long __stdcall VFunc1c() = 0;
    virtual long __stdcall VFunc20() = 0;
    virtual long __stdcall VFunc24() = 0;
    virtual long __stdcall VFunc28() = 0;
    virtual long __stdcall VFunc2c() = 0;
    virtual long __stdcall VFunc30() = 0;
    virtual long __stdcall VFunc34() = 0;
    virtual long __stdcall VFunc38() = 0;
    virtual long __stdcall VFunc3c() = 0;
    virtual long __stdcall VFunc40() = 0;
    virtual long __stdcall VFunc44() = 0;
    virtual long __stdcall GetCubeMapSurface(uint32_t FaceType, uint32_t Level, IDirect3DSurface9** ppCubeMapSurface) = 0;
};

struct IDirect3DDevice9 {
    virtual long __stdcall VFunc00() = 0;
    virtual long __stdcall VFunc04() = 0;
    virtual long __stdcall VFunc08() = 0;
    virtual long __stdcall VFunc0c() = 0;
    virtual long __stdcall VFunc10() = 0;
    virtual long __stdcall VFunc14() = 0;
    virtual long __stdcall VFunc18() = 0;
    virtual long __stdcall VFunc1c() = 0;
    virtual long __stdcall VFunc20() = 0;
    virtual long __stdcall VFunc24() = 0;
    virtual long __stdcall VFunc28() = 0;
    virtual long __stdcall VFunc2c() = 0;
    virtual long __stdcall VFunc30() = 0;
    virtual long __stdcall VFunc34() = 0;
    virtual long __stdcall VFunc38() = 0;
    virtual long __stdcall VFunc3c() = 0;
    virtual long __stdcall VFunc40() = 0;
    virtual long __stdcall VFunc44() = 0;
    virtual long __stdcall VFunc48() = 0;
    virtual long __stdcall VFunc4c() = 0;
    virtual long __stdcall VFunc50() = 0;
    virtual long __stdcall VFunc54() = 0;
    virtual long __stdcall VFunc58() = 0;
    virtual long __stdcall VFunc5c() = 0;
    virtual long __stdcall VFunc60() = 0;
    virtual long __stdcall CreateCubeTexture(uint32_t EdgeLength, uint32_t Levels, uint32_t Usage, uint32_t Format, uint32_t Pool, IDirect3DCubeTexture9** ppCubeTexture, void* pSharedHandle) = 0;
};

struct CTextureInfo {
    uint8_t m_pad00[0x8];
    int m_bIsCubeMap;
    uint8_t m_pad0c[0x4];
    int m_nMagFilter;
    int m_nMinFilter;
    uint8_t m_pad18[0x4];
    int m_nAddrU;
    int m_nAddrV;
    int m_nAddrW;
};

extern CTextureInfo** g_ppTexInfoTable;
extern IDirect3DCubeTexture9** g_ppTextureTable;
extern int g_nCurrentTextureSlot;
extern CTextureInfo* g_pActiveTexInfo;
extern IDirect3DCubeTexture9* g_pActiveCubeTexture;
extern IDirect3DDevice9* g_pD3DDevice;

void __cdecl CreateNormalizationCubeMap(uint32_t nSize) {
    CTextureInfo* pInfo = g_ppTexInfoTable[g_nCurrentTextureSlot];
    g_pActiveTexInfo = pInfo;
    pInfo->m_nMagFilter = 2;
    pInfo->m_nMinFilter = 2;
    pInfo->m_nAddrV = 5;
    pInfo->m_nAddrW = 5;
    pInfo->m_nAddrU = 5;
    pInfo->m_bIsCubeMap = 1;

    IDirect3DCubeTexture9* pCubeTex;
    g_pD3DDevice->CreateCubeTexture(nSize, 1, 0, 0x16, 1, &pCubeTex, 0);

    IDirect3DCubeTexture9* pOldTex = g_ppTextureTable[g_nCurrentTextureSlot];
    g_ppTextureTable[g_nCurrentTextureSlot] = pCubeTex;
    if (pOldTex) {
        pOldTex->Release();
    }
    g_pActiveCubeTexture = pCubeTex;

    uint32_t nByteSize = nSize * nSize * 4;
    uint32_t* pBuffer = (uint32_t*)malloc(nByteSize);

    for (uint32_t nFace = 0; nFace < 6; ++nFace) {
        IDirect3DSurface9* pSurface;
        pCubeTex->GetCubeMapSurface(nFace, 0, &pSurface);

        uint32_t* pDst = pBuffer;
        for (uint32_t y = 0; y < nSize; ++y) {
            float v = ((float)y / (float)(int)(nSize - 1)) * 2.0f - 1.0f;
            for (uint32_t x = 0; x < nSize; ++x) {
                float u = ((float)x / (float)(int)(nSize - 1)) * 2.0f - 1.0f;
                D3DXVECTOR3 vNorm;
                switch (nFace) {
                    case 0:
                        vNorm.x = 1.0f;
                        vNorm.y = -v;
                        vNorm.z = -u;
                        break;
                    case 1:
                        vNorm.x = -1.0f;
                        vNorm.y = -v;
                        vNorm.z = u;
                        break;
                    case 2:
                        vNorm.x = u;
                        vNorm.y = 1.0f;
                        vNorm.z = v;
                        break;
                    case 3:
                        vNorm.x = u;
                        vNorm.y = -1.0f;
                        vNorm.z = -v;
                        break;
                    case 4:
                        vNorm.x = u;
                        vNorm.y = -v;
                        vNorm.z = 1.0f;
                        break;
                    case 5:
                        vNorm.x = -u;
                        vNorm.y = -v;
                        vNorm.z = -1.0f;
                        break;
                }
                D3DXVec3Normalize(&vNorm, &vNorm);

                uint32_t nPixel = 0x7f;
                nPixel = (nPixel << 8) | (uint32_t)((vNorm.x + 1.0f) * 127.5);
                nPixel = (nPixel << 8) | (uint32_t)((vNorm.y + 1.0f) * 127.5);
                nPixel = (nPixel << 8) | (uint32_t)((vNorm.z + 1.0f) * 127.5);
                *pDst++ = nPixel;
            }
        }

        D3DLOCKED_RECT lockedRect;
        pSurface->LockRect(&lockedRect, 0, 0);
        memcpy(lockedRect.pBits, pBuffer, nByteSize);
        pSurface->UnlockRect();
        pSurface->Release();
    }

    free(pBuffer);
}
