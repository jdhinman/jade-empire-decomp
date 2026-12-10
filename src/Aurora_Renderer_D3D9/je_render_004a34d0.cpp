// Function: je_render_004a34d0
// Address:  0x004a34d0 (394 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:28:49.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a34d0
/*
 * Notes:
 * RenderOverlayAndLoadingFrame (VA 0x004a34d0, 394 bytes, Aurora_Renderer_D3D9.cpp) orchestrates a complete Aurora Direct3D 9 render frame used for loading screens and overlay passes, optionally clearing the backbuffer and rendering the 3D world before drawing GUI overlay screens 0x41 and 0x55.
 * 
 * Parameters & Layout:
 * - `bOverlayOnly` (stack +0x04, ESI): If non-zero, skips window-inactive early-out, viewport preparation, D3D9 Clear, and 3D world rendering.
 * - `bRenderWorld` (stack +0x08): When `!bOverlayOnly` and non-zero, invokes `g_pAppManager->m_pClientExoApp->m_pWorldRenderer->RenderScene()` (vtable +0x08).
 * - `g_pAppManager` (0x76c924): `m_pClientExoApp` (+0xA0 -> `m_pWorldRenderer` at +0x124), `m_pGuiManager` (+0xB4), `m_bWindowInactive` (+0xEBAC).
 * - D3D9 globals: `g_pD3DDevice` (0x76f4f8, `Clear` at vtable +0xAC), `g_bDeviceActive` (0x76f90c), `g_nClearColor` (0x76f880), `g_nClearStencil` (0x76f884), `g_bForcePresent` (0x8885ac), `g_fOverlayDeltaTime` (0x75ecd0).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if `!bOverlayOnly && g_pAppManager->m_bWindowInactive != 0`.
 * 2. Calls `AurBeginFrameTimer` (0x5d5250), clears `g_bForcePresent`, and calls `AurBeginScene` (0x5ca1f0). Returns if `!g_bDeviceActive`.
 * 3. If `!bOverlayOnly`, prepares the viewport, resets render states, calls `g_pD3DDevice->Clear(0, 0, 7, g_nClearColor, 1.0f, g_nClearStencil)` checked via `AurCheckD3DError(..., "aurrenderdx.cpp", 0x59)` (0x596e00), and renders the 3D world when `bRenderWorld` is set.
 * 4. Runs the GUI pass (`AurBeginGuiPass` / `AurSetupGuiStates`), rendering screen `0x41` background (+0x30) and foreground (+0x2C) and screen `0x55` foreground (+0x2C) if present, then calls `AurEndGuiPass`, `AurFlushPostEffects`, `AurResetRenderStates`, `AurEndScene(1)`, and conditionally `AurPresentFrame(0)`.
 * 
 * Modding & Codegen Notes:
 * Key injection point for ReShade/overlay hooks, custom loading screens (screen 0x41), or background rendering patches when alt-tabbed (`m_bWindowInactive`).
 */

#include "je_common.h"

class IDirect3DDevice9 {
public:
    virtual long __stdcall V00(); virtual long __stdcall V04(); virtual long __stdcall V08(); virtual long __stdcall V0C();
    virtual long __stdcall V10(); virtual long __stdcall V14(); virtual long __stdcall V18(); virtual long __stdcall V1C();
    virtual long __stdcall V20(); virtual long __stdcall V24(); virtual long __stdcall V28(); virtual long __stdcall V2C();
    virtual long __stdcall V30(); virtual long __stdcall V34(); virtual long __stdcall V38(); virtual long __stdcall V3C();
    virtual long __stdcall V40(); virtual long __stdcall V44(); virtual long __stdcall V48(); virtual long __stdcall V4C();
    virtual long __stdcall V50(); virtual long __stdcall V54(); virtual long __stdcall V58(); virtual long __stdcall V5C();
    virtual long __stdcall V60(); virtual long __stdcall V64(); virtual long __stdcall V68(); virtual long __stdcall V6C();
    virtual long __stdcall V70(); virtual long __stdcall V74(); virtual long __stdcall V78(); virtual long __stdcall V7C();
    virtual long __stdcall V80(); virtual long __stdcall V84(); virtual long __stdcall V88(); virtual long __stdcall V8C();
    virtual long __stdcall V90(); virtual long __stdcall V94(); virtual long __stdcall V98(); virtual long __stdcall V9C();
    virtual long __stdcall VA0(); virtual long __stdcall VA4(); virtual long __stdcall VA8();
    virtual long __stdcall Clear(uint32_t Count, const void* pRects, uint32_t Flags, uint32_t Color, float Z, uint32_t Stencil);
};

class CWorldRenderer {
public:
    virtual void V00();
    virtual void V04();
    virtual void RenderScene();
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x124];
    CWorldRenderer* m_pWorldRenderer;
};

class CGuiOverlayScreen {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28();
    virtual void RenderForeground(float fDeltaTime);
    virtual void RenderBackground(float fDeltaTime);
};

class CGuiManager {
public:
    CGuiOverlayScreen* GetScreen(int nScreenId);
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
    unsigned char m_padB8[0xEAF4];
    int m_bWindowInactive;
};

extern CAppManager* g_pAppManager;
extern int g_bForcePresent;
extern unsigned char g_bDeviceActive;
extern IDirect3DDevice9* g_pD3DDevice;
extern uint32_t g_nClearColor;
extern uint32_t g_nClearStencil;
extern float g_fOverlayDeltaTime;

extern void AurBeginFrameTimer();
extern void AurBeginScene();
extern void AurPrepareViewport();
extern void AurResetRenderStates();
extern void AurCheckD3DError(long hr, const char* szFile, int nLine);
extern void AurBeginGuiPass();
extern void AurSetupGuiStates();
extern void AurEndGuiPass();
extern void AurFlushPostEffects();
extern void AurEndScene(int bFlush);
extern void AurPresentFrame(int nFlags);

void RenderOverlayAndLoadingFrame(int bOverlayOnly, int bRenderWorld) {
    if (!bOverlayOnly && g_pAppManager->m_bWindowInactive != 0) {
        return;
    }
    AurBeginFrameTimer();
    g_bForcePresent = 0;
    AurBeginScene();
    if (!g_bDeviceActive) {
        return;
    }
    if (!bOverlayOnly) {
        AurPrepareViewport();
    }
    AurResetRenderStates();
    if (!bOverlayOnly) {
        long hr = g_pD3DDevice->Clear(0, 0, 7, g_nClearColor, 1.0f, g_nClearStencil);
        AurCheckD3DError(hr, "c:\\backup\\bioware\\jadepc\\aurora\\aurrenderdx.cpp", 0x59);
        if (bRenderWorld) {
            g_pAppManager->m_pClientExoApp->m_pWorldRenderer->RenderScene();
        }
    }
    AurBeginGuiPass();
    AurSetupGuiStates();
    if (g_pAppManager->m_pGuiManager->GetScreen(0x41)) {
        g_pAppManager->m_pGuiManager->GetScreen(0x41)->RenderBackground(g_fOverlayDeltaTime);
    }
    if (g_pAppManager->m_pGuiManager->GetScreen(0x41)) {
        g_pAppManager->m_pGuiManager->GetScreen(0x41)->RenderForeground(g_fOverlayDeltaTime);
    }
    if (g_pAppManager->m_pGuiManager->GetScreen(0x55)) {
        g_pAppManager->m_pGuiManager->GetScreen(0x55)->RenderForeground(g_fOverlayDeltaTime);
    }
    AurEndGuiPass();
    AurFlushPostEffects();
    AurResetRenderStates();
    AurEndScene(1);
    if (!g_pAppManager->m_bWindowInactive || g_bForcePresent) {
        AurPresentFrame(0);
    }
}
