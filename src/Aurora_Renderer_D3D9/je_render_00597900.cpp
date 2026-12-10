// Function: je_render_00597900
// Address:  0x00597900 (305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:15:24.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597900
/*
 * Notes:
 * ReleaseManagedRenderResources tears down bound D3D9 texture stages, vertex stream sources, index buffers, dynamic render buffers, and any active video playback surface prior to a Direct3D 9 device reset.
 * 
 * Key globals and struct offsets:
 * - `g_pRenderDevice` (`0x76ea40`): `CRenderDevice*` holding `uint32_t m_nMaxTextureStages` at `+0x510`, `uint32_t m_nMaxStreams` at `+0x538`, and `IDirect3DDevice9* m_pD3DDevice` at `+0x5e8` (COM methods `SetTexture` at `vtable+0x104`, `SetStreamSource` at `vtable+0x190`, `SetIndices` at `vtable+0x1a0`).
 * - `g_pAppManager` (`0x76c924`): `CGuiManager* m_pGuiManager` at `+0xb4` (`FindPanelById(0x41)` locates the movie panel, whose `CMoviePlayer* m_pMoviePlayer` is at `+0x10dc`).
 * 
 * Algorithm and codegen notes:
 * - Returns `0` immediately when `g_pRenderDevice == NULL`.
 * - Loops `i` from `0` to `m_nMaxTextureStages - 1`, calling `SetTexture(i, NULL)` and reloading `g_pRenderDevice` after each COM call.
 * - Loops `i` from `0` to `m_nMaxStreams - 1`, calling `SetStreamSource(i, NULL, 0, 0)`. Any nonzero `HRESULT` logs `"%s(%i): %s - %s\n"` with `"../commoninclude\\Lti\\Dx9_State.h"`, line `0x99`, and the strings returned by `GetD3DErrorName(hr)` and `GetD3DErrorDescription(hr)` (both `__stdcall`).
 * - Calls `SetIndices(NULL)` and `ReleaseDynamicRenderBuffers()`, then checks `FindPanelById(0x41)`, `m_pMoviePlayer`, and `m_pMoviePlayer->IsActive()` via repeated `FindPanelById(0x41)` lookups before calling `m_pMoviePlayer->ReleaseSurface()`. Returns `0`.
 */

#include "je_common.h"

class IDirect3DDevice9 {
public:
    virtual void __stdcall V00() {} virtual void __stdcall V01() {} virtual void __stdcall V02() {} virtual void __stdcall V03() {}
    virtual void __stdcall V04() {} virtual void __stdcall V05() {} virtual void __stdcall V06() {} virtual void __stdcall V07() {}
    virtual void __stdcall V08() {} virtual void __stdcall V09() {} virtual void __stdcall V0A() {} virtual void __stdcall V0B() {}
    virtual void __stdcall V0C() {} virtual void __stdcall V0D() {} virtual void __stdcall V0E() {} virtual void __stdcall V0F() {}
    virtual void __stdcall V10() {} virtual void __stdcall V11() {} virtual void __stdcall V12() {} virtual void __stdcall V13() {}
    virtual void __stdcall V14() {} virtual void __stdcall V15() {} virtual void __stdcall V16() {} virtual void __stdcall V17() {}
    virtual void __stdcall V18() {} virtual void __stdcall V19() {} virtual void __stdcall V1A() {} virtual void __stdcall V1B() {}
    virtual void __stdcall V1C() {} virtual void __stdcall V1D() {} virtual void __stdcall V1E() {} virtual void __stdcall V1F() {}
    virtual void __stdcall V20() {} virtual void __stdcall V21() {} virtual void __stdcall V22() {} virtual void __stdcall V23() {}
    virtual void __stdcall V24() {} virtual void __stdcall V25() {} virtual void __stdcall V26() {} virtual void __stdcall V27() {}
    virtual void __stdcall V28() {} virtual void __stdcall V29() {} virtual void __stdcall V2A() {} virtual void __stdcall V2B() {}
    virtual void __stdcall V2C() {} virtual void __stdcall V2D() {} virtual void __stdcall V2E() {} virtual void __stdcall V2F() {}
    virtual void __stdcall V30() {} virtual void __stdcall V31() {} virtual void __stdcall V32() {} virtual void __stdcall V33() {}
    virtual void __stdcall V34() {} virtual void __stdcall V35() {} virtual void __stdcall V36() {} virtual void __stdcall V37() {}
    virtual void __stdcall V38() {} virtual void __stdcall V39() {} virtual void __stdcall V3A() {} virtual void __stdcall V3B() {}
    virtual void __stdcall V3C() {} virtual void __stdcall V3D() {} virtual void __stdcall V3E() {} virtual void __stdcall V3F() {}
    virtual void __stdcall V40() {}
    virtual int32_t __stdcall SetTexture(uint32_t nStage, void* pTexture) { return 0; }
    virtual void __stdcall V42() {} virtual void __stdcall V43() {} virtual void __stdcall V44() {} virtual void __stdcall V45() {}
    virtual void __stdcall V46() {} virtual void __stdcall V47() {} virtual void __stdcall V48() {} virtual void __stdcall V49() {}
    virtual void __stdcall V4A() {} virtual void __stdcall V4B() {} virtual void __stdcall V4C() {} virtual void __stdcall V4D() {}
    virtual void __stdcall V4E() {} virtual void __stdcall V4F() {} virtual void __stdcall V50() {} virtual void __stdcall V51() {}
    virtual void __stdcall V52() {} virtual void __stdcall V53() {} virtual void __stdcall V54() {} virtual void __stdcall V55() {}
    virtual void __stdcall V56() {} virtual void __stdcall V57() {} virtual void __stdcall V58() {} virtual void __stdcall V59() {}
    virtual void __stdcall V5A() {} virtual void __stdcall V5B() {} virtual void __stdcall V5C() {} virtual void __stdcall V5D() {}
    virtual void __stdcall V5E() {} virtual void __stdcall V5F() {} virtual void __stdcall V60() {} virtual void __stdcall V61() {}
    virtual void __stdcall V62() {} virtual void __stdcall V63() {}
    virtual int32_t __stdcall SetStreamSource(uint32_t nStream, void* pStreamData, uint32_t nOffset, uint32_t nStride) { return 0; }
    virtual void __stdcall V65() {} virtual void __stdcall V66() {} virtual void __stdcall V67() {}
    virtual int32_t __stdcall SetIndices(void* pIndexData) { return 0; }
};

class CRenderDevice {
public:
    uint8_t m_pad00[0x510];
    uint32_t m_nMaxTextureStages;
    uint8_t m_pad514[0x24];
    uint32_t m_nMaxStreams;
    uint8_t m_pad53C[0xac];
    IDirect3DDevice9* m_pD3DDevice;
};

class CMoviePlayer {
public:
    int32_t IsActive();
    void ReleaseSurface();
};

class CMoviePanel {
public:
    uint8_t m_pad00[0x10dc];
    CMoviePlayer* m_pMoviePlayer;
};

class CGuiManager {
public:
    CMoviePanel* FindPanelById(int32_t nPanelId);
};

class CAppManager {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CRenderDevice* g_pRenderDevice;
extern CAppManager* g_pAppManager;

extern "C" const char* __stdcall GetD3DErrorName(int32_t nResult);
extern "C" const char* __stdcall GetD3DErrorDescription(int32_t nResult);
extern "C" void LogRenderDiagnostic(const char* szFormat, ...);
extern "C" void ReleaseDynamicRenderBuffers();

extern "C" int32_t ReleaseManagedRenderResources() {
    if (!g_pRenderDevice) {
        return 0;
    }

    for (uint32_t i = 0; i < g_pRenderDevice->m_nMaxTextureStages; i++) {
        g_pRenderDevice->m_pD3DDevice->SetTexture(i, 0);
    }

    for (uint32_t i = 0; i < g_pRenderDevice->m_nMaxStreams; i++) {
        int32_t hr = g_pRenderDevice->m_pD3DDevice->SetStreamSource(i, 0, 0, 0);
        if (hr != 0) {
            const char* szName = GetD3DErrorName(hr);
            const char* szDesc = GetD3DErrorDescription(hr);
            LogRenderDiagnostic("%s(%i): %s - %s\n", "../commoninclude\\Lti\\Dx9_State.h", 0x99, szName, szDesc);
        }
    }

    g_pRenderDevice->m_pD3DDevice->SetIndices(0);
    ReleaseDynamicRenderBuffers();

    if (g_pAppManager->m_pGuiManager->FindPanelById(0x41) &&
        g_pAppManager->m_pGuiManager->FindPanelById(0x41)->m_pMoviePlayer &&
        g_pAppManager->m_pGuiManager->FindPanelById(0x41)->m_pMoviePlayer->IsActive()) {
        g_pAppManager->m_pGuiManager->FindPanelById(0x41)->m_pMoviePlayer->ReleaseSurface();
    }

    return 0;
}
