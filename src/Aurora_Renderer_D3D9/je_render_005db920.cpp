// Function: je_render_005db920
// Address:  0x005db920 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:27:12.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db920
/*
 * Notes:
 * Dispatches a draw packet on a Direct3D 9 surface renderer while temporarily disabling multisample anti-aliasing (`D3DRS_MULTISAMPLEANTIALIAS`, state ID `0xa1` / 161) if antialiasing is globally enabled.
 * 
 * Parameters and globals:
 * - `this` (`ecx`): pointer to `CDx9SurfaceRenderer`, which exposes virtual draw dispatch slots `RenderStandard` at vtable `+0x24` and `RenderAlternate` at vtable `+0x28`.
 * - `pPacket`: pointer to `CDrawPacket` whose boolean byte flag `m_bUseAltPath` at offset `+0x34` selects between the alternate and standard virtual draw methods.
 * - `g_bAntialiasEnabled`: global integer flag indicating whether MSAA is active.
 * - `g_pDx9Context`: global pointer to `CDx9Context` with `IDirect3DDevice9*` at offset `+0x5e8` (`SetRenderState` at vtable `+0xe4`).
 * - `g_aRenderStateCache`: global 256-entry shadow cache whose slot `161` is updated alongside each device state change.
 * 
 * Algorithm and side effects:
 * - If `g_bAntialiasEnabled` is non-zero, calls `SetDx9RenderState(161, 0)` (invoking `IDirect3DDevice9::SetRenderState`, checking the `HRESULT` via `CheckDx9Result` at 0x00596e00 with `..\\commoninclude\\Lti\\Dx9_State.h` line 111, and storing `0` in `g_aRenderStateCache[161]`).
 * - Tests `pPacket->m_bUseAltPath` and invokes `this->RenderAlternate(pPacket)` if non-zero, otherwise `this->RenderStandard(pPacket)`.
 * - If `g_bAntialiasEnabled` is non-zero, restores `SetDx9RenderState(161, 1)`.
 * 
 * Compiler codegen notes:
 * - Because state ID `161` is a compile-time constant (`!= 0x7fffffff`), MSVC 7.1 folds away the `D3DRS_FORCE_DWORD` guard inside `SetDx9RenderState` and emits direct constant-offset stores into `g_aRenderStateCache[161]`. Both branches share the argument push and `this` setup before selecting `call [edx+0x28]` vs `call [edx+0x24]`.
 */

struct IDirect3DDevice9 {
    virtual long __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall TestCooperativeLevel();
    virtual unsigned int __stdcall GetAvailableTextureMem();
    virtual long __stdcall EvictManagedResources();
    virtual long __stdcall GetDirect3D();
    virtual long __stdcall GetDeviceCaps();
    virtual long __stdcall GetDisplayMode();
    virtual long __stdcall GetCreationParameters();
    virtual long __stdcall SetCursorProperties();
    virtual void __stdcall SetCursorPosition();
    virtual int __stdcall ShowCursor();
    virtual long __stdcall CreateAdditionalSwapChain();
    virtual long __stdcall GetSwapChain();
    virtual unsigned int __stdcall GetNumberOfSwapChains();
    virtual long __stdcall Reset();
    virtual long __stdcall Present();
    virtual long __stdcall GetBackBuffer();
    virtual long __stdcall GetRasterStatus();
    virtual long __stdcall SetDialogBoxMode();
    virtual void __stdcall SetGammaRamp();
    virtual void __stdcall GetGammaRamp();
    virtual long __stdcall CreateTexture();
    virtual long __stdcall CreateVolumeTexture();
    virtual long __stdcall CreateCubeTexture();
    virtual long __stdcall CreateVertexBuffer();
    virtual long __stdcall CreateIndexBuffer();
    virtual long __stdcall CreateRenderTarget();
    virtual long __stdcall CreateDepthStencilSurface();
    virtual long __stdcall UpdateSurface();
    virtual long __stdcall UpdateTexture();
    virtual long __stdcall GetRenderTargetData();
    virtual long __stdcall GetFrontBufferData();
    virtual long __stdcall StretchRect();
    virtual long __stdcall ColorFill();
    virtual long __stdcall CreateOffscreenPlainSurface();
    virtual long __stdcall SetRenderTarget();
    virtual long __stdcall GetRenderTarget();
    virtual long __stdcall SetDepthStencilSurface();
    virtual long __stdcall GetDepthStencilSurface();
    virtual long __stdcall BeginScene();
    virtual long __stdcall EndScene();
    virtual long __stdcall Clear();
    virtual long __stdcall SetTransform();
    virtual long __stdcall GetTransform();
    virtual long __stdcall MultiplyTransform();
    virtual long __stdcall SetViewport();
    virtual long __stdcall GetViewport();
    virtual long __stdcall SetMaterial();
    virtual long __stdcall GetMaterial();
    virtual long __stdcall SetLight();
    virtual long __stdcall GetLight();
    virtual long __stdcall LightEnable();
    virtual long __stdcall GetLightEnable();
    virtual long __stdcall SetClipPlane();
    virtual long __stdcall GetClipPlane();
    virtual long __stdcall SetRenderState(unsigned int eState, unsigned int nValue);
};

struct CDx9Context {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

struct CDrawPacket {
    unsigned char m_pad00[0x34];
    unsigned char m_bUseAltPath;
};

class CDx9SurfaceRenderer {
public:
    virtual void Destroy();
    virtual void Init();
    virtual void Shutdown();
    virtual void Reset();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void Prepare();
    virtual void Flush();
    virtual void Commit();
    virtual void RenderStandard(CDrawPacket* pPacket);
    virtual void RenderAlternate(CDrawPacket* pPacket);

    void DrawPacketWithoutAntialias(CDrawPacket* pPacket);
};

extern int g_bAntialiasEnabled;
extern CDx9Context* g_pDx9Context;
extern unsigned int g_aRenderStateCache[256];
extern void CheckDx9Result(long hr, const char* sFile, int nLine);

static inline void SetDx9RenderState(unsigned int eState, unsigned int nValue) {
    if (eState != 0x7fffffff) {
        long hr = g_pDx9Context->m_pD3DDevice->SetRenderState(eState, nValue);
        CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[eState] = nValue;
    }
}

void CDx9SurfaceRenderer::DrawPacketWithoutAntialias(CDrawPacket* pPacket) {
    if (g_bAntialiasEnabled) {
        SetDx9RenderState(161, 0);
    }
    if (pPacket->m_bUseAltPath) {
        RenderAlternate(pPacket);
    } else {
        RenderStandard(pPacket);
    }
    if (g_bAntialiasEnabled) {
        SetDx9RenderState(161, 1);
    }
}
