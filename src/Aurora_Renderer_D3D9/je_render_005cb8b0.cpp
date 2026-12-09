// Function: je_render_005cb8b0
// Address:  0x005cb8b0 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:09:58.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cb8b0
/*
 * Notes:
 * InitGammaLutTextures initializes the Direct3D 9 post-process gamma lookup-table textures and optionally resets the 256-entry red, green, and blue gamma ramps to identity curves.
 * 
 * It begins by clearing g_bGammaDirty (byte) and g_nGammaMode (dword) to zero. When bResetRamp is true, it fills g_aRedRamp[0..255], g_aGreenRamp[0..255], and g_aBlueRamp[0..255] with the identity ramp value (unsigned char)i. Next, it lazily creates three managed D3DFMT_A8R8G8B8 (format 0x15, pool 1 = D3DPOOL_MANAGED, 1 mip level) lookup textures via IDirect3DDevice9::CreateTexture (COM slot 23 at vtable +0x5c): g_pRedLutTex (1x256), g_pGreenLutTex (256x1), and g_pBlueLutTex (1x256). Finally, it calls UploadGammaLutTextures(g_aRedRamp, g_aGreenRamp, g_aBlueRamp, 0) to copy the ramp bytes into the GPU textures.
 */

class ID3DTexture;

class ID3DDevice {
public:
    virtual void __stdcall V0(); virtual void __stdcall V1(); virtual void __stdcall V2(); virtual void __stdcall V3();
    virtual void __stdcall V4(); virtual void __stdcall V5(); virtual void __stdcall V6(); virtual void __stdcall V7();
    virtual void __stdcall V8(); virtual void __stdcall V9(); virtual void __stdcall V10(); virtual void __stdcall V11();
    virtual void __stdcall V12(); virtual void __stdcall V13(); virtual void __stdcall V14(); virtual void __stdcall V15();
    virtual void __stdcall V16(); virtual void __stdcall V17(); virtual void __stdcall V18(); virtual void __stdcall V19();
    virtual void __stdcall V20(); virtual void __stdcall V21(); virtual void __stdcall V22();
    virtual int __stdcall CreateTexture(unsigned int nWidth, unsigned int nHeight, unsigned int nLevels, unsigned int nUsage, int nFormat, int nPool, ID3DTexture** ppTexture, void* pSharedHandle);
};

extern unsigned char g_bGammaDirty;
extern int g_nGammaMode;
extern unsigned char g_aRedRamp[256];
extern unsigned char g_aGreenRamp[256];
extern unsigned char g_aBlueRamp[256];
extern ID3DTexture* g_pRedLutTex;
extern ID3DTexture* g_pGreenLutTex;
extern ID3DTexture* g_pBlueLutTex;
extern ID3DDevice* g_pD3DDevice;

extern void UploadGammaLutTextures(unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue, int nFlags);

void InitGammaLutTextures(bool bResetRamp) {
    g_bGammaDirty = 0;
    g_nGammaMode = 0;

    if (bResetRamp) {
        for (unsigned int i = 0; i < 256; ++i) {
            g_aRedRamp[i] = (unsigned char)i;
            g_aGreenRamp[i] = (unsigned char)i;
            g_aBlueRamp[i] = (unsigned char)i;
        }
    }

    if (!g_pRedLutTex) {
        g_pD3DDevice->CreateTexture(1, 256, 1, 0, 0x15, 1, &g_pRedLutTex, 0);
    }
    if (!g_pGreenLutTex) {
        g_pD3DDevice->CreateTexture(256, 1, 1, 0, 0x15, 1, &g_pGreenLutTex, 0);
    }
    if (!g_pBlueLutTex) {
        g_pD3DDevice->CreateTexture(1, 256, 1, 0, 0x15, 1, &g_pBlueLutTex, 0);
    }

    UploadGammaLutTextures(g_aRedRamp, g_aGreenRamp, g_aBlueRamp, 0);
}
