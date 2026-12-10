// Function: je_game_0067e490
// Address:  0x0067e490 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:41:31.012Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0067e490
/*
 * Notes:
 * CreateMovieRenderResources (0x0067E490, located in .\exomovieplayer.cpp) lazily initializes the Direct3D 9 vertex buffer and video texture used by the Bink movie player, falling back from YUY2 to R5G6B5 when hardware YUY2 textures are unavailable.
 * 
 * Parameters (cdecl):
 * - nWidth ([esp+4]): uint32_t movie frame width in pixels.
 * - nHeight ([esp+8]): uint32_t movie frame height in pixels.
 * 
 * Key Globals:
 * - g_pD3DDevice (0x0076F4F8): external IDirect3DDevice9* device pointer.
 * - g_pMovieVertexBuffer (0x008885A4): static IDirect3DVertexBuffer9* quad vertex buffer (0x70 bytes, usage 0x208 = D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, pool 0 = D3DPOOL_DEFAULT).
 * - g_pMovieTexture (0x008885A8): static IDirect3DTexture9* backing texture for Bink frame decompression (pool 1 = D3DPOOL_MANAGED).
 * - g_nMovieFVF (0x00769D94): static uint32_t vertex FVF (0x144 = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1).
 * - g_nMovieFormat (0x00769DA0): static uint32_t D3DFORMAT initialized to 0x32595559 ('YUY2', D3DFMT_YUY2), falling back to 0x17 (D3DFMT_R5G6B5).
 * - g_nMovieBinkSurfaceType (0x008885A0): static uint32_t Bink surface type ID queried via BinkDX9SurfaceType.
 * 
 * Algorithm & Side Effects:
 * 1. If g_pMovieVertexBuffer is null, calls IDirect3DDevice9::CreateVertexBuffer(0x70, 0x208, g_nMovieFVF, 0, &g_pMovieVertexBuffer, 0) and validates the HRESULT via CheckD3DResult(hr, ".\\exomovieplayer.cpp", 0x1C9).
 * 2. If g_pMovieTexture is null, attempts CreateTexture(nWidth, nHeight, 1, 0, g_nMovieFormat, 1, &g_pMovieTexture, 0).
 * 3. If texture creation fails (hr < 0) and g_nMovieFormat is not already 0x17 (D3DFMT_R5G6B5), sets g_nMovieFormat = 0x17, retries CreateTexture with format 0x17, and checks the result at line 0x1DA.
 * 4. If the fallback texture succeeded, obtains level 0 via GetSurfaceLevel(0, &pSurface), updates g_nMovieBinkSurfaceType via BinkDX9SurfaceType(pSurface), and releases pSurface.
 * 
 * Compiler Codegen Notes:
 * Declaring the translation-unit movie globals (`g_pMovieVertexBuffer`, `g_pMovieTexture`, `g_nMovieFVF`, `g_nMovieFormat`, `g_nMovieBinkSurfaceType`) `static` allows MSVC 7.1 to prove that storing `g_nMovieFormat = 0x17` cannot alias the COM vtable pointer `[g_pD3DDevice]`, enabling it to schedule `mov DWORD PTR [g_nMovieFormat], ecx` right before `call DWORD PTR [edx+0x5c]`.
 */

#include "je_common.h"

class IDirect3DSurface9 {
public:
    virtual uint32_t __stdcall QueryInterface(void*, void**);
    virtual uint32_t __stdcall AddRef();
    virtual uint32_t __stdcall Release();
};

class IDirect3DVertexBuffer9;

class IDirect3DTexture9 {
public:
    virtual uint32_t __stdcall V00(); virtual uint32_t __stdcall V01();
    virtual uint32_t __stdcall V02(); virtual uint32_t __stdcall V03();
    virtual uint32_t __stdcall V04(); virtual uint32_t __stdcall V05();
    virtual uint32_t __stdcall V06(); virtual uint32_t __stdcall V07();
    virtual uint32_t __stdcall V08(); virtual uint32_t __stdcall V09();
    virtual uint32_t __stdcall V10(); virtual uint32_t __stdcall V11();
    virtual uint32_t __stdcall V12(); virtual uint32_t __stdcall V13();
    virtual uint32_t __stdcall V14(); virtual uint32_t __stdcall V15();
    virtual uint32_t __stdcall V16(); virtual uint32_t __stdcall V17();
    virtual int32_t __stdcall GetSurfaceLevel(uint32_t nLevel, IDirect3DSurface9** ppSurface);
};

class IDirect3DDevice9 {
public:
    virtual uint32_t __stdcall V00(); virtual uint32_t __stdcall V01();
    virtual uint32_t __stdcall V02(); virtual uint32_t __stdcall V03();
    virtual uint32_t __stdcall V04(); virtual uint32_t __stdcall V05();
    virtual uint32_t __stdcall V06(); virtual uint32_t __stdcall V07();
    virtual uint32_t __stdcall V08(); virtual uint32_t __stdcall V09();
    virtual uint32_t __stdcall V10(); virtual uint32_t __stdcall V11();
    virtual uint32_t __stdcall V12(); virtual uint32_t __stdcall V13();
    virtual uint32_t __stdcall V14(); virtual uint32_t __stdcall V15();
    virtual uint32_t __stdcall V16(); virtual uint32_t __stdcall V17();
    virtual uint32_t __stdcall V18(); virtual uint32_t __stdcall V19();
    virtual uint32_t __stdcall V20(); virtual uint32_t __stdcall V21();
    virtual uint32_t __stdcall V22();
    virtual int32_t __stdcall CreateTexture(uint32_t nWidth, uint32_t nHeight, uint32_t nLevels, uint32_t nUsage, uint32_t nFormat, uint32_t nPool, IDirect3DTexture9** ppTexture, void* pSharedHandle);
    virtual uint32_t __stdcall V24(); virtual uint32_t __stdcall V25();
    virtual int32_t __stdcall CreateVertexBuffer(uint32_t nLength, uint32_t nUsage, uint32_t nFVF, uint32_t nPool, IDirect3DVertexBuffer9** ppVertexBuffer, void* pSharedHandle);
};

extern IDirect3DDevice9* g_pD3DDevice;
static IDirect3DVertexBuffer9* g_pMovieVertexBuffer = 0;
static IDirect3DTexture9* g_pMovieTexture = 0;
static uint32_t g_nMovieFVF = 0x144;
static uint32_t g_nMovieFormat = 0x32595559;
static uint32_t g_nMovieBinkSurfaceType = 0;

extern "C" void CheckD3DResult(int32_t hr, const char* szFile, int32_t nLine);
extern "C" __declspec(dllimport) uint32_t __stdcall BinkDX9SurfaceType(IDirect3DSurface9* pSurface);

void CreateMovieRenderResources(uint32_t nWidth, uint32_t nHeight) {
    if (!g_pMovieVertexBuffer) {
        int32_t hr = g_pD3DDevice->CreateVertexBuffer(0x70, 0x208, g_nMovieFVF, 0, &g_pMovieVertexBuffer, 0);
        CheckD3DResult(hr, ".\\exomovieplayer.cpp", 0x1C9);
    }

    if (!g_pMovieTexture) {
        int32_t hr = g_pD3DDevice->CreateTexture(nWidth, nHeight, 1, 0, g_nMovieFormat, 1, &g_pMovieTexture, 0);
        if (hr < 0 && g_nMovieFormat != 0x17) {
            g_nMovieFormat = 0x17;
            hr = g_pD3DDevice->CreateTexture(nWidth, nHeight, 1, 0, 0x17, 1, &g_pMovieTexture, 0);
            CheckD3DResult(hr, ".\\exomovieplayer.cpp", 0x1DA);
            if (g_pMovieTexture) {
                IDirect3DSurface9* pSurface = 0;
                if (g_pMovieTexture->GetSurfaceLevel(0, &pSurface) == 0) {
                    g_nMovieBinkSurfaceType = BinkDX9SurfaceType(pSurface);
                }
                pSurface->Release();
            }
        }
    }
}
