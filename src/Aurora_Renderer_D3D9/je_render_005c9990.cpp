// Function: je_render_005c9990
// Address:  0x005c9990 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:15:41.233Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9990
/*
 * Notes:
 * AllocateOffscreenRenderTargets (0x005c9990, 193 bytes) recreates the Direct3D 9 offscreen render-target textures and matching depth-stencil surface used by the post-processing / screen-capture renderer.
 * 
 * Parameters:
 * - int nTargetMode ([esp+0x4]): Render-target sizing mode stored to g_nRenderTargetMode (0x0076f8f8). Mode 0 selects full back-buffer dimensions (g_nBackBufferWidth at 0x0075b3b0 x g_nBackBufferHeight at 0x0075b3b4); mode 2 selects double-wide dimensions (g_nBackBufferWidth * 2 x g_nBackBufferHeight).
 * 
 * Algorithm and side effects:
 * 1. Computes nWidth and nHeight for mode 0 or mode 2 (leaving them uninitialized on any other mode value, matching the original source).
 * 2. Records g_nRenderTargetMode = nTargetMode and sets g_bRenderTargetsInitialized = 1 (0x0075ec24).
 * 3. Releases existing g_pMainRenderTargetTexture (0x0076f8e4) and g_pSmallRenderTargetTexture (0x0076f8ec) via IUnknown::Release (vtable +0x8) if non-null.
 * 4. Calls IDirect3DDevice9::CreateTexture (vtable +0x5c on g_pDx9Device at 0x0076f4f8) to allocate the main D3DFMT_A8R8G8B8 (0x15) render-target texture (nWidth x nHeight, 1 mip, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT) and a fixed 200x150 (0xc8 x 0x96) secondary render-target texture.
 * 5. Calls IDirect3DDevice9::CreateDepthStencilSurface (vtable +0x74) to create a D3DFMT_D24S8 (0x4b) depth-stencil surface of size nWidth x nHeight into g_pRenderTargetDepthSurface (0x0076f8f4).
 * 
 * Compiler notes:
 * Leaving nWidth and nHeight uninitialized with no else branch reproduces the exact fallback loads mov esi/edi, [esp+0xc] generated when MSVC 7.1 omits a local stack frame and reads the zero-offset slot. Matches all 69 instructions at 100.00%.
 */

class IDirect3DTexture9 {
public:
    virtual long __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class IDirect3DSurface9 {
public:
    virtual long __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class IDirect3DDevice9 {
public:
    virtual long __stdcall Method00();
    virtual long __stdcall Method01();
    virtual long __stdcall Method02();
    virtual long __stdcall Method03();
    virtual long __stdcall Method04();
    virtual long __stdcall Method05();
    virtual long __stdcall Method06();
    virtual long __stdcall Method07();
    virtual long __stdcall Method08();
    virtual long __stdcall Method09();
    virtual long __stdcall Method10();
    virtual long __stdcall Method11();
    virtual long __stdcall Method12();
    virtual long __stdcall Method13();
    virtual long __stdcall Method14();
    virtual long __stdcall Method15();
    virtual long __stdcall Method16();
    virtual long __stdcall Method17();
    virtual long __stdcall Method18();
    virtual long __stdcall Method19();
    virtual long __stdcall Method20();
    virtual long __stdcall Method21();
    virtual long __stdcall Method22();
    virtual long __stdcall CreateTexture(unsigned int nWidth, unsigned int nHeight, unsigned int nLevels, unsigned long nUsage, int nFormat, int nPool, IDirect3DTexture9** ppTexture, void** pSharedHandle);
    virtual long __stdcall Method24();
    virtual long __stdcall Method25();
    virtual long __stdcall Method26();
    virtual long __stdcall Method27();
    virtual long __stdcall Method28();
    virtual long __stdcall CreateDepthStencilSurface(unsigned int nWidth, unsigned int nHeight, int nFormat, int nMultiSample, unsigned long nMultisampleQuality, int bDiscard, IDirect3DSurface9** ppSurface, void** pSharedHandle);
};

extern int g_nBackBufferWidth;
extern int g_nBackBufferHeight;
extern int g_nRenderTargetMode;
extern int g_bRenderTargetsInitialized;
extern IDirect3DTexture9* g_pMainRenderTargetTexture;
extern IDirect3DTexture9* g_pSmallRenderTargetTexture;
extern IDirect3DSurface9* g_pRenderTargetDepthSurface;
extern IDirect3DDevice9* g_pDx9Device;

void __cdecl AllocateOffscreenRenderTargets(int nTargetMode) {
    int nWidth;
    int nHeight;
    if (nTargetMode == 0) {
        nWidth = g_nBackBufferWidth;
        nHeight = g_nBackBufferHeight;
    } else if (nTargetMode == 2) {
        nWidth = g_nBackBufferWidth * 2;
        nHeight = g_nBackBufferHeight;
    }

    g_nRenderTargetMode = nTargetMode;
    g_bRenderTargetsInitialized = 1;

    if (g_pMainRenderTargetTexture != 0) {
        g_pMainRenderTargetTexture->Release();
    }
    if (g_pSmallRenderTargetTexture != 0) {
        g_pSmallRenderTargetTexture->Release();
    }

    g_pDx9Device->CreateTexture(nWidth, nHeight, 1, 1, 0x15, 0, &g_pMainRenderTargetTexture, 0);
    g_pDx9Device->CreateTexture(200, 150, 1, 1, 0x15, 0, &g_pSmallRenderTargetTexture, 0);
    g_pDx9Device->CreateDepthStencilSurface(nWidth, nHeight, 0x4b, 0, 0, 0, &g_pRenderTargetDepthSurface, 0);
}
