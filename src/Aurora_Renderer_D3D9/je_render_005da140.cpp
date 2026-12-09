// Function: je_render_005da140
// Address:  0x005da140 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:24:23.364Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da140
/*
 * Notes:
 * Clamps a requested 2D viewport rectangle against the current backbuffer dimensions and applies it to the active Direct3D 9 device, then notifies dependent renderer state. Called from viewport setup wrappers (0x005da940 and 0x005da9c0) in the Aurora D3D9 renderer.
 * 
 * Parameters and globals:
 * - `nX`, `nY`, `nWidth`, `nHeight` (`__cdecl` integer stack arguments): desired viewport origin and dimensions in pixels.
 * - `g_nScreenWidth`, `g_nScreenHeight`: global backbuffer dimensions used for right/bottom clamping.
 * - `g_pD3DDevice`: global `IDirect3DDevice9*`; calls `SetViewport` at vtable offset `+0xbc` (slot 47).
 * - `g_bViewportDirty`: global integer flag set to `1` after applying the viewport.
 * 
 * Algorithm and side effects:
 * - Horizontally, if `nX < 0`, shrinks `nWidth += nX` and clamps `nX = 0`; otherwise if `nX + nWidth >= g_nScreenWidth`, clamps `nWidth = g_nScreenWidth - nX`.
 * - Vertically, applies the identical clipping rule for `nY` and `nHeight` against `g_nScreenHeight`.
 * - Populates a 24-byte stack `D3DVIEWPORT9` struct (`X`, `Y`, `Width`, `Height`, `MinZ = 0.0f`, `MaxZ = 1.0f`) and invokes `g_pD3DDevice->SetViewport(&vp)`.
 * - Calls `NotifyViewportChanged()` (0x00598cd0), sets `g_bViewportDirty = 1`, and calls `RebuildProjectionMatrix()`.
 * 
 * Compiler codegen notes:
 * - Allocates `0x18` bytes on the stack for `D3DVIEWPORT9` and shrink-wraps `push ebx; push esi` / `pop esi; pop ebx` exclusively around the `nY >= 0` clipping branch.
 * - Constant `MinZ = 0.0f` and `MaxZ = 1.0f` are stored directly as immediate 32-bit IEEE-754 bit patterns (`0x0` and `0x3f800000`) without touching the x87 FPU stack.
 */

struct D3DVIEWPORT9 {
    unsigned int X;
    unsigned int Y;
    unsigned int Width;
    unsigned int Height;
    float MinZ;
    float MaxZ;
};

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
    virtual long __stdcall SetViewport(const D3DVIEWPORT9* pViewport);
};

extern int g_nScreenWidth;
extern int g_nScreenHeight;
extern IDirect3DDevice9* g_pD3DDevice;
extern int g_bViewportDirty;

extern void NotifyViewportChanged();
extern void RebuildProjectionMatrix();

void SetRenderViewport(int nX, int nY, int nWidth, int nHeight) {
    if (nX < 0) {
        nWidth += nX;
        nX = 0;
    } else if (nX + nWidth >= g_nScreenWidth) {
        nWidth = g_nScreenWidth - nX;
    }

    if (nY < 0) {
        nHeight += nY;
        nY = 0;
    } else if (nY + nHeight >= g_nScreenHeight) {
        nHeight = g_nScreenHeight - nY;
    }

    D3DVIEWPORT9 vp;
    vp.X = nX;
    vp.Y = nY;
    vp.Width = nWidth;
    vp.Height = nHeight;
    vp.MinZ = 0.0f;
    vp.MaxZ = 1.0f;

    g_pD3DDevice->SetViewport(&vp);
    NotifyViewportChanged();
    g_bViewportDirty = 1;
    RebuildProjectionMatrix();
}
