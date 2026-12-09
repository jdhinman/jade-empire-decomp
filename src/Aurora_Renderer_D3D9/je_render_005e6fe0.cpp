// Function: je_render_005e6fe0
// Address:  0x005e6fe0 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:44:05.063Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6fe0
/*
 * Notes:
 * CSceneAreaRenderer::RenderScenePasses orchestrates the opaque and transparent Direct3D 9 scene geometry render passes, toggling depth-buffer writes around transparent geometry and resetting exposure scaling afterward.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CSceneAreaRenderer`, with virtual `RenderOpaqueGeometry()` at vtable `+0x11c` (slot 71), virtual `RenderTransparentGeometry()` at vtable `+0x124` (slot 73), and exposure state data at `+0x44c`.
 * - Global `g_pDx9Context` (`0x76ea40`) stores `IDirect3DDevice9* m_pD3DDevice` at `+0x5e8` (`SetRenderState` at vtable `+0xe4`, slot 57, `__stdcall`).
 * - Globals `g_bEnableTransparentPass` (`0x79e23c`) and `g_nCachedZWriteEnable` (`0x76ccf0`) control transparent pass execution and shadow the D3D9 `D3DRS_ZWRITEENABLE` (`0xe`) state.
 * 
 * Algorithm & Side Effects:
 * - Calls `SetShaderPassActive(1)` and virtual `RenderOpaqueGeometry()`.
 * - When `g_bEnableTransparentPass != 0`, disables `D3DRS_ZWRITEENABLE` (`0xe -> 0`), verifies the HRESULT via `CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f)`, updates `g_nCachedZWriteEnable = 0`, invokes virtual `RenderTransparentGeometry()`, then restores `D3DRS_ZWRITEENABLE` (`0xe -> 1`), checks HRESULT, and sets `g_nCachedZWriteEnable = 1`.
 * - Calls `SetShaderPassActive(0)` and applies `1.0f` (`0x3f800000`) via `ApplyExposureScale(&m_nExposureState, &fScale)`.
 * 
 * Compiler Codegen:
 * - Storing `SetRenderState` return values in local `hr`/`hr2` variables before `CheckDx9Result` avoids hoisting debug line/file pushes across the COM call (`52/52`).
 */

#include "je_common.h"

class IDirect3DDevice9 {
public:
    virtual int __stdcall QueryInterface();
    virtual int __stdcall AddRef();
    virtual int __stdcall Release();
    virtual int __stdcall TestCooperativeLevel();
    virtual int __stdcall GetAvailableTextureMem();
    virtual int __stdcall EvictManagedResources();
    virtual int __stdcall GetDirect3D();
    virtual int __stdcall GetDeviceCaps();
    virtual int __stdcall GetDisplayMode();
    virtual int __stdcall GetCreationParameters();
    virtual int __stdcall SetCursorProperties();
    virtual int __stdcall SetCursorPosition();
    virtual int __stdcall ShowCursor();
    virtual int __stdcall CreateAdditionalSwapChain();
    virtual int __stdcall GetSwapChain();
    virtual int __stdcall GetNumberOfSwapChains();
    virtual int __stdcall Reset();
    virtual int __stdcall Present();
    virtual int __stdcall GetBackBuffer();
    virtual int __stdcall GetRasterStatus();
    virtual int __stdcall SetDialogBoxMode();
    virtual int __stdcall SetGammaRamp();
    virtual int __stdcall GetGammaRamp();
    virtual int __stdcall CreateTexture();
    virtual int __stdcall CreateVolumeTexture();
    virtual int __stdcall CreateCubeTexture();
    virtual int __stdcall CreateVertexBuffer();
    virtual int __stdcall CreateIndexBuffer();
    virtual int __stdcall CreateRenderTarget();
    virtual int __stdcall CreateDepthStencilSurface();
    virtual int __stdcall UpdateSurface();
    virtual int __stdcall UpdateTexture();
    virtual int __stdcall GetRenderTargetData();
    virtual int __stdcall GetFrontBufferData();
    virtual int __stdcall StretchRect();
    virtual int __stdcall ColorFill();
    virtual int __stdcall CreateOffscreenPlainSurface();
    virtual int __stdcall SetRenderTarget();
    virtual int __stdcall GetRenderTarget();
    virtual int __stdcall SetDepthStencilSurface();
    virtual int __stdcall GetDepthStencilSurface();
    virtual int __stdcall BeginScene();
    virtual int __stdcall EndScene();
    virtual int __stdcall Clear();
    virtual int __stdcall SetTransform();
    virtual int __stdcall GetTransform();
    virtual int __stdcall MultiplyTransform();
    virtual int __stdcall SetViewport();
    virtual int __stdcall GetViewport();
    virtual int __stdcall SetMaterial();
    virtual int __stdcall GetMaterial();
    virtual int __stdcall SetLight();
    virtual int __stdcall GetLight();
    virtual int __stdcall LightEnable();
    virtual int __stdcall GetLightEnable();
    virtual int __stdcall SetClipPlane();
    virtual int __stdcall GetClipPlane();
    virtual int __stdcall SetRenderState(unsigned int nState, unsigned int nValue);
};

class CDx9RenderContext {
public:
    unsigned char m_pad[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9RenderContext* g_pDx9Context;
extern int g_bEnableTransparentPass;
extern int g_nCachedZWriteEnable;

extern "C" {
    void SetShaderPassActive(int bActive);
    void CheckDx9Result(int hr, const char* sFile, int nLine);
    void ApplyExposureScale(void* pExposureState, const float* pfScale);
}

class CSceneAreaRenderer {
public:
    virtual ~CSceneAreaRenderer();
    virtual void OnInit(); virtual void OnShutdown(); virtual void OnReset();
    virtual void OnUpdate(); virtual void OnPreFrame(); virtual void OnPostFrame();
    virtual void OnAttach(); virtual void OnDetach(); virtual void OnShow();
    virtual void OnHide(); virtual void OnEnable(); virtual void OnDisable();
    virtual void OnResize(); virtual void OnDeviceLost(); virtual void OnDeviceReset();
    virtual void SetCamera(); virtual void GetCamera(); virtual void SetViewport();
    virtual void GetViewport(); virtual void SetClearColor(); virtual void GetClearColor();
    virtual void SetFogParams(); virtual void GetFogParams(); virtual void SetAmbientLight();
    virtual void GetAmbientLight(); virtual void AddLight(); virtual void RemoveLight();
    virtual void ClearLights(); virtual void SortLights(); virtual void BindLights();
    virtual void UnbindLights(); virtual void AddNode(); virtual void RemoveNode();
    virtual void ClearNodes(); virtual void UpdateVisibility(); virtual void CullFrustum();
    virtual void CullPortals(); virtual void CullOccluders(); virtual void SortOpaque();
    virtual void SortTransparent(); virtual void BuildShadowMaps(); virtual void BindShadowMaps();
    virtual void RenderSkyBox(); virtual void RenderTerrain(); virtual void RenderStaticMeshes();
    virtual void RenderSkinnedMeshes(); virtual void RenderDecals(); virtual void RenderWater();
    virtual void RenderParticles(); virtual void RenderFoliage(); virtual void RenderReflections();
    virtual void RenderRefractions(); virtual void RenderBloom(); virtual void RenderGlow();
    virtual void RenderPostProcess(); virtual void RenderDebugBounds(); virtual void RenderDebugNormals();
    virtual void RenderDebugLights(); virtual void RenderDebugPortals(); virtual void RenderDebugGrid();
    virtual void BeginRenderPass(); virtual void EndRenderPass(); virtual void PrepareShaders();
    virtual void FlushBatches(); virtual void SyncBuffers(); virtual void CommitConstants();
    virtual void BindRenderTargets(); virtual void UnbindRenderTargets(); virtual void ResolveTargets();
    virtual void UpdateExposure();
    virtual void RenderOpaqueGeometry();
    virtual void RenderAlphaTestGeometry();
    virtual void RenderTransparentGeometry();

    void RenderScenePasses();

    unsigned char m_pad[0x448];
    int m_nExposureState;
};

void CSceneAreaRenderer::RenderScenePasses() {
    SetShaderPassActive(1);
    RenderOpaqueGeometry();
    if (g_bEnableTransparentPass != 0) {
        int hr = g_pDx9Context->m_pD3DDevice->SetRenderState(0xe, 0);
        CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_nCachedZWriteEnable = 0;

        RenderTransparentGeometry();

        int hr2 = g_pDx9Context->m_pD3DDevice->SetRenderState(0xe, 1);
        CheckDx9Result(hr2, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_nCachedZWriteEnable = 1;
    }
    SetShaderPassActive(0);
    float fScale = 1.0f;
    ApplyExposureScale(&m_nExposureState, &fScale);
}
