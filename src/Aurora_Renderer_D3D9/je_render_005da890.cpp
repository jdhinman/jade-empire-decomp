// Function: je_render_005da890
// Address:  0x005da890 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:26:43.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da890
/*
 * Notes:
 * Pops the top entry from the Direct3D 9 depth-enable render-state stack and restores the corresponding `D3DRS_ZENABLE` render state on the active D3D9 device. Called by UI and scene rendering routines after temporarily overriding depth testing.
 * 
 * Globals and layout:
 * - `g_nRenderStateStackTop`: global 16-bit signed stack index (`short`) decremented on entry before indexing into the stack array.
 * - `g_aRenderStateStack`: array of 10-byte (`sizeof == 10`) state-stack entries; the leading 16-bit field (`m_nFlag`) holds the saved enable/disable state.
 * - `g_nZEnableStateId`: global mapped D3D9 render-state ID (initialized to `7`, i.e., `D3DRS_ZENABLE`; sentinel `0x7fffffff` / `D3DRS_FORCE_DWORD` disables the state call).
 * - `g_pDx9Context`: global pointer to `CDx9Context`, whose `IDirect3DDevice9*` lives at offset `+0x5e8` (`SetRenderState` at vtable offset `+0xe4`, slot 57).
 * - `g_aRenderStateCache`: global 256-entry `unsigned int` shadow cache updated with the new state value.
 * 
 * Algorithm and side effects:
 * - Decrements `g_nRenderStateStackTop` and tests `g_aRenderStateStack[g_nRenderStateStackTop].m_nFlag`.
 * - Invokes the inlined `SetDx9RenderState` helper (`..\\commoninclude\\Lti\\Dx9_State.h`, line 111) with value `1` if non-zero or `0` otherwise. Unless the mapped state ID equals `0x7fffffff`, it calls `IDirect3DDevice9::SetRenderState`, validates the returned `HRESULT` via `CheckDx9Result` (0x00596e00), and stores the value into `g_aRenderStateCache[eState]`.
 * 
 * Compiler codegen notes:
 * - Storing `g_nZEnableStateId` in a local variable (`eState`) keeps it directly in `esi` across both branches and avoids an extra `ecx -> esi` copy; separating `long hr = ...` before `CheckDx9Result` prevents MSVC 7.1 from hoisting the constant pushes (`0x6f`, filename) across `SetRenderState`. Zero local stack frame is allocated.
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

struct SRenderStateEntry {
    short m_nFlag;
    short m_nPad[4];
};

extern short g_nRenderStateStackTop;
extern SRenderStateEntry g_aRenderStateStack[64];
extern unsigned int g_nZEnableStateId;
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

void PopZEnableRenderState() {
    --g_nRenderStateStackTop;
    unsigned int eState = g_nZEnableStateId;
    if (g_aRenderStateStack[g_nRenderStateStackTop].m_nFlag) {
        SetDx9RenderState(eState, 1);
    } else {
        SetDx9RenderState(eState, 0);
    }
}
