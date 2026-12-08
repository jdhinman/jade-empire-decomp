// Function: je_render_00599c60
// Address:  0x00599c60 (1156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:22:05.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599c60
/*
 * Notes:
 * Screenshot capture for the Aurora D3D9 renderer. Builds an output path in a 260-byte stack buffer: a caller filename is copied with strncpy (256 chars, forced terminator), or an AUTO name is generated from an incrementing counter with sprintf. Extension handling then writes candidate extensions (.txi/.tga/.jpg) into scratch buffers at the path length (len-4 when the name already ends in .tga, tested with _stricmp); those scratch buffers are never read afterwards, only tgaPath is passed on. The viewport is fetched, its width aligned up to a multiple of 4, and the destination size computed: -1/-1 unless the aligned width exceeds the height, then either square (requested width for both axes) or aspect-preserved height via float math (height * width / alignedW). A scene object is looked up, device buffers cleared, and a texture plus depth-stencil plus offscreen surface are created (format 21) and bound as render targets. The current-area environment (or a looked-up fallback) supplies clear RGB with alpha 1.0, the scene renders between Begin/EndSceneObjects with global render flags saved, toggled and restored, the offscreen surface is copied from the texture, locked, every fourth byte (alpha) forced to 0xFF, flipped vertically and saved with SaveTgaImage (bpp 4), then surfaces are released in reverse order, the back buffer and old depth surface restored, render-target state reset, and the texture released as a tail call. ABI: plain frame with 0x264 bytes of locals, EBX/EBP/ESI/EDI saved; the pixel loop is 16-byte aligned (lea esp filler).
 */

#include "je_common.h"
#include <string.h>
#include <stdio.h>

struct D3DSURFACE_DESC {
    uint32_t Format;
    uint32_t Type;
    uint32_t Usage;
    uint32_t Pool;
    uint32_t MultiSampleType;
    uint32_t MultiSampleQuality;
    uint32_t Width;
    uint32_t Height;
};

struct D3DLOCKED_RECT {
    int Pitch;
    void* pBits;
};

struct ViewportRect {
    int x;
    int y;
    int width;
    int height;
};

struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(const void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual long __stdcall GetDevice(void**) = 0;
    virtual long __stdcall SetPrivateData(const void*, const void*, uint32_t, uint32_t) = 0;
    virtual long __stdcall GetPrivateData(const void*, void*, uint32_t*) = 0;
    virtual long __stdcall FreePrivateData(const void*) = 0;
    virtual uint32_t __stdcall SetPriority(uint32_t) = 0;
    virtual uint32_t __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual uint32_t __stdcall GetType() = 0;
    virtual long __stdcall GetContainer(const void*, void**) = 0;
    virtual long __stdcall GetDesc(D3DSURFACE_DESC* pDesc) = 0;
    virtual long __stdcall LockRect(D3DLOCKED_RECT* pLockedRect, const void* pRect, uint32_t Flags) = 0;
    virtual long __stdcall UnlockRect() = 0;
};

struct IDirect3DTexture9 {
    virtual long __stdcall QueryInterface(const void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual long __stdcall GetDevice(void**) = 0;
    virtual long __stdcall SetPrivateData(const void*, const void*, uint32_t, uint32_t) = 0;
    virtual long __stdcall GetPrivateData(const void*, void*, uint32_t*) = 0;
    virtual long __stdcall FreePrivateData(const void*) = 0;
    virtual uint32_t __stdcall SetPriority(uint32_t) = 0;
    virtual uint32_t __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual uint32_t __stdcall GetType() = 0;
    virtual uint32_t __stdcall SetLOD(uint32_t) = 0;
    virtual uint32_t __stdcall GetLOD() = 0;
    virtual uint32_t __stdcall GetLevelCount() = 0;
    virtual long __stdcall SetAutoGenFilterType(uint32_t) = 0;
    virtual uint32_t __stdcall GetAutoGenFilterType() = 0;
    virtual void __stdcall GenerateMipSubLevels() = 0;
    virtual long __stdcall GetLevelDesc(uint32_t, D3DSURFACE_DESC*) = 0;
    virtual long __stdcall GetSurfaceLevel(uint32_t Level, IDirect3DSurface9** ppSurfaceLevel) = 0;
};

struct IDirect3DDevice9 {
    virtual long __stdcall QueryInterface(const void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual long __stdcall TestCooperativeLevel() = 0;
    virtual uint32_t __stdcall GetAvailableTextureMem() = 0;
    virtual long __stdcall EvictManagedResources() = 0;
    virtual long __stdcall GetDirect3D(void**) = 0;
    virtual long __stdcall GetDeviceCaps(void*) = 0;
    virtual long __stdcall GetDisplayMode(uint32_t, void*) = 0;
    virtual long __stdcall GetCreationParameters(void*) = 0;
    virtual long __stdcall SetCursorProperties(uint32_t, uint32_t, IDirect3DSurface9*) = 0;
    virtual void __stdcall SetCursorPosition(int, int, uint32_t) = 0;
    virtual int __stdcall ShowCursor(int) = 0;
    virtual long __stdcall CreateAdditionalSwapChain(void*, void**) = 0;
    virtual long __stdcall GetSwapChain(uint32_t, void**) = 0;
    virtual uint32_t __stdcall GetNumberOfSwapChains() = 0;
    virtual long __stdcall Reset(void*) = 0;
    virtual long __stdcall Present(const void*, const void*, void*, const void*) = 0;
    virtual long __stdcall GetBackBuffer(uint32_t, uint32_t, uint32_t, IDirect3DSurface9**) = 0;
    virtual long __stdcall GetRasterStatus(uint32_t, void*) = 0;
    virtual long __stdcall SetDialogBoxMode(int) = 0;
    virtual void __stdcall SetGammaRamp(uint32_t, uint32_t, const void*) = 0;
    virtual void __stdcall GetGammaRamp(uint32_t, void*) = 0;
    virtual long __stdcall CreateTexture(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, IDirect3DTexture9**, void**) = 0;
    virtual long __stdcall CreateVolumeTexture(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, void**, void**) = 0;
    virtual long __stdcall CreateCubeTexture(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, void**, void**) = 0;
    virtual long __stdcall CreateVertexBuffer(uint32_t, uint32_t, uint32_t, uint32_t, void**, void**) = 0;
    virtual long __stdcall CreateIndexBuffer(uint32_t, uint32_t, uint32_t, uint32_t, void**, void**) = 0;
    virtual long __stdcall CreateRenderTarget(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, int, IDirect3DSurface9**, void**) = 0;
    virtual long __stdcall CreateDepthStencilSurface(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, int, IDirect3DSurface9**, void**) = 0;
    virtual long __stdcall UpdateSurface(IDirect3DSurface9*, const void*, IDirect3DSurface9*, const void*) = 0;
    virtual long __stdcall UpdateTexture(void*, void*) = 0;
    virtual long __stdcall GetRenderTargetData(IDirect3DSurface9*, IDirect3DSurface9*) = 0;
    virtual long __stdcall GetFrontBufferData(uint32_t, IDirect3DSurface9*) = 0;
    virtual long __stdcall StretchRect(IDirect3DSurface9*, const void*, IDirect3DSurface9*, const void*, uint32_t) = 0;
    virtual long __stdcall ColorFill(IDirect3DSurface9*, const void*, uint32_t) = 0;
    virtual long __stdcall CreateOffscreenPlainSurface(uint32_t, uint32_t, uint32_t, uint32_t, IDirect3DSurface9**, void**) = 0;
    virtual long __stdcall SetRenderTarget(uint32_t, IDirect3DSurface9*) = 0;
    virtual long __stdcall GetRenderTarget(uint32_t, IDirect3DSurface9**) = 0;
    virtual long __stdcall SetDepthStencilSurface(IDirect3DSurface9*) = 0;
    virtual long __stdcall GetDepthStencilSurface(IDirect3DSurface9**) = 0;
    virtual long __stdcall BeginScene() = 0;
    virtual long __stdcall EndScene() = 0;
    virtual long __stdcall Clear(uint32_t, const void*, uint32_t, uint32_t, float, uint32_t) = 0;
};

struct IRenderCallback {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void Render() = 0;
};

struct INamedObject {
    virtual void namedSlot0() = 0;
};

struct SceneRenderObject : public IRenderCallback, public INamedObject {
};

struct WorldEnvironment {
    uint8_t pad[0x434];
    float clearR;
    float clearG;
    float clearB;
};

extern int g_screenshotCounter;
extern IDirect3DDevice9* g_pD3DDevice;
extern uint32_t g_nClearColor;
extern uint32_t g_nClearStencil;
extern WorldEnvironment* g_pCurrentArea;
extern int g_renderFlagA;
extern int g_renderFlagB;
extern int g_renderFlagC;
extern int g_renderFlagD;
extern int g_renderFlagE;
extern int g_renderFlagF;

extern "C" {
    int _stricmp(const char*, const char*);
    void GetViewportRect(ViewportRect* outRect);
    INamedObject* FindSceneObject(const char* name);
    void CheckD3DResult(long hr, const char* file, int line);
    void ResetRenderTargetState();
    WorldEnvironment* FindEnvironment(const char* name);
    void SetClearColor(float r, float g, float b, float a);
    void BeginRenderPass();
    void BeginSceneObjects();
    void EndSceneObjects(int flags);
    long __stdcall D3DXLoadSurfaceFromSurface(IDirect3DSurface9*, const void*, const void*, IDirect3DSurface9*, const void*, const void*, uint32_t, uint32_t);
    void FlipImageVertically(void* pixels, int w, int h, int bpp);
    void SaveTgaImage(const char* path, int w, int h, int bpp, void* pixels);
}

static inline void ClearDeviceBuffers() {
    long hr = g_pD3DDevice->Clear(0, NULL, 7, g_nClearColor, 1.0f, g_nClearStencil);
    CheckD3DResult(hr, "Aurora_Renderer_D3D9.cpp", 89);
}

void sub_00599c60(const char* filename, int width, bool bSquare) {
    char tgaPath[260];

    if (filename != NULL && strcmp(filename, "AUTO") != 0) {
        strncpy(tgaPath, filename, 256);
        tgaPath[256] = '\0';
    } else {
        g_screenshotCounter++;
        sprintf(tgaPath, "Screenshot%04d", g_screenshotCounter);
    }

    int len = (int)strlen(tgaPath);
    char buf3[260];
    if (len > 3 && _stricmp(&tgaPath[len - 4], ".tga") == 0) {
        char buf1[260];
        len -= 4;
        strcpy(&buf1[len], ".txi");
        strcpy(&buf3[len], ".jpg");
    } else {
        char buf2[260];
        strcpy(&buf2[len], ".txi");
        strcpy(&tgaPath[len], ".tga");
        strcpy(&buf3[len], ".jpg");
    }

    ViewportRect vp;
    GetViewportRect(&vp);
    int alignedW = vp.width;
    int rem = alignedW % 4;
    if (rem != 0) {
        alignedW = alignedW - rem + 4;
    }

    int dstW = -1;
    int dstH = -1;
    if (alignedW > vp.height) {
        if (bSquare) {
            dstW = width;
            dstH = width;
        } else {
            dstW = width;
            dstH = (int)((float)vp.height * (float)width / (float)alignedW);
        }
    }

    SceneRenderObject* pSceneObj = static_cast<SceneRenderObject*>(FindSceneObject("scene"));
    ClearDeviceBuffers();

    IDirect3DSurface9* pBackBuffer;
    IDirect3DSurface9* pOldDS;
    D3DSURFACE_DESC desc;
    IDirect3DTexture9* pTexture;
    IDirect3DSurface9* pTexSurface;
    IDirect3DSurface9* pNewDS;
    IDirect3DSurface9* pOffscreenSurf;

    g_pD3DDevice->GetBackBuffer(0, 0, 0, &pBackBuffer);
    g_pD3DDevice->GetDepthStencilSurface(&pOldDS);
    pOldDS->GetDesc(&desc);
    g_pD3DDevice->CreateTexture(dstW, dstH, 0, 1, 21, 0, &pTexture, NULL);
    pTexture->GetSurfaceLevel(0, &pTexSurface);
    g_pD3DDevice->CreateDepthStencilSurface(dstW, dstH, desc.Format, 0, 0, 0, &pNewDS, NULL);
    g_pD3DDevice->CreateOffscreenPlainSurface(dstW, dstH, 21, 2, &pOffscreenSurf, NULL);
    g_pD3DDevice->Clear(0, NULL, 1, 0, 0.0f, 0);
    g_pD3DDevice->SetRenderTarget(0, pTexSurface);
    g_pD3DDevice->SetDepthStencilSurface(pNewDS);
    ResetRenderTargetState();

    WorldEnvironment* env = g_pCurrentArea;
    if (!env) {
        env = FindEnvironment("default");
        if (!env) {
            env = FindEnvironment("fallback");
        }
    }
    SetClearColor(env->clearR, env->clearG, env->clearB, 1.0f);
    ClearDeviceBuffers();
    BeginRenderPass();

    int savedA = g_renderFlagA;
    g_renderFlagB = 0;
    g_renderFlagC = 0;
    int savedD = g_renderFlagD;
    g_renderFlagE = 1;
    g_renderFlagF = 0;

    BeginSceneObjects();
    pSceneObj->Render();
    EndSceneObjects(0);

    g_renderFlagE = 0;
    g_renderFlagF = 1;
    g_renderFlagA = savedA;
    g_renderFlagD = savedD;

    D3DXLoadSurfaceFromSurface(pOffscreenSurf, NULL, NULL, pTexSurface, NULL, NULL, 0xFFFFFFFF, 0);

    D3DLOCKED_RECT locked;
    pOffscreenSurf->LockRect(&locked, NULL, 0x10);
    uint8_t* pBits = (uint8_t*)locked.pBits;
    int total = dstH * dstW;
    for (int i = 0; i < total; ++i) {
        pBits[i * 4 + 3] = 0xFF;
    }
    FlipImageVertically(pBits, dstW, dstH, 4);
    SaveTgaImage(tgaPath, dstW, dstH, 4, pBits);
    pOffscreenSurf->UnlockRect();

    pOffscreenSurf->Release();
    pTexSurface->Release();
    pNewDS->Release();
    g_pD3DDevice->SetRenderTarget(0, pBackBuffer);
    g_pD3DDevice->SetDepthStencilSurface(pOldDS);
    ResetRenderTargetState();
    pBackBuffer->Release();
    pOldDS->Release();
    pTexture->Release();
}
