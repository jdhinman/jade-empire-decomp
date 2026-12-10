// Function: je_render_00597c60
// Address:  0x00597c60 (307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:10:36.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597c60
/*
 * Notes:
 * RecoverRenderDevice handles Direct3D 9 lost-device detection, cooperative-level polling, and full device reset or adapter recreation for the Aurora LTI rendering subsystem (`RenderSystem.cpp`).
 * 
 * Key globals and struct offsets:
 * - `g_pRenderDevice` (`0x76ea40`): `CRenderDevice*` holding `int32_t m_nAdapterIndex` at `+0x2c` and `IDirect3DDevice9* m_pD3DDevice` at `+0x5e8` (`TestCooperativeLevel` at COM `vtable+0x0c`), plus `thiscall` methods `ResetDevice()` and `ShutdownDevice(bool)`.
 * - `g_bDeviceResetPending` (`0x76ea44`) and `g_bDeviceLostFlag` (`0x76ea48`): reset-in-progress state flags.
 * - `g_nCurrentAdapterIndex` (`0x75d050`): active adapter index (`-1` when uninitialized).
 * - `g_nTargetWidth` / `g_nTargetHeight` (`0x76ea50` / `0x76ea54`), `g_nViewportWidth` / `g_nViewportHeight` (`0x75b3b0` / `0x75b3b4`), and normalized 640x480 UI scale factors `g_fWidthScale` / `g_fHeightScale` (`0x75b3b8` / `0x75b3bc`).
 * - `g_nMultisampleEnabled` (`0x76ea68`): passed as boolean to `SetEngineRenderFlag(0xa1, ...)`.
 * 
 * Algorithm and codegen notes:
 * - Returns `false` if `g_pRenderDevice` is null. When `!g_bDeviceResetPending`, polls `TestCooperativeLevel()`: returns `false` on `D3DERR_DEVICELOST` (`0x88760868`), `true` on `D3D_OK` (`0`), and otherwise marks reset pending.
 * - Calls `ReleaseManagedRenderResources()`, then either resets the existing device (`ResetDevice()`, checked at `RenderSystem.cpp:332`) if `m_nAdapterIndex == g_nCurrentAdapterIndex`, or shuts down and recreates the device (`CreateRenderDevice(-1)`, checked at `RenderSystem.cpp:341`).
 * - Capturing `int32_t hr` before calling `CheckRenderFailure` lets MSVC fold `CreateRenderDevice`'s 4-byte cleanup into `add esp, 0x10`, naturally preventing cross-jumping between the two `CheckRenderFailure` call sites. Finally recomputes viewport/scale globals, restores managed resources and default render states, updates flag `0xa1`, clears reset flags, and returns `true`.
 */

#include "je_common.h"

class IDirect3DDevice9 {
public:
    virtual void __stdcall V00() {}
    virtual void __stdcall V01() {}
    virtual void __stdcall V02() {}
    virtual int32_t __stdcall TestCooperativeLevel() { return 0; }
};

class CRenderDevice {
public:
    uint8_t m_pad00[0x2c];
    int32_t m_nAdapterIndex;
    uint8_t m_pad30[0x5b8];
    IDirect3DDevice9* m_pD3DDevice;

    int32_t ResetDevice();
    void ShutdownDevice(bool bReleaseD3D);
};

extern CRenderDevice* g_pRenderDevice;
extern int32_t g_bDeviceResetPending;
extern uint8_t g_bDeviceLostFlag;
extern int32_t g_nCurrentAdapterIndex;
extern int32_t g_nTargetWidth;
extern int32_t g_nTargetHeight;
extern int32_t g_nViewportWidth;
extern int32_t g_nViewportHeight;
extern float g_fWidthScale;
extern float g_fHeightScale;
extern int32_t g_nMultisampleEnabled;

extern "C" int32_t ReleaseManagedRenderResources();
extern "C" bool CheckRenderFailure(int32_t nResult, const char* szFile, int32_t nLine);
extern "C" int32_t CreateRenderDevice(int32_t nAdapter);
extern "C" void SetRenderViewport(int32_t nX, int32_t nY, int32_t nWidth, int32_t nHeight);
extern "C" void RestoreManagedRenderResources();
extern "C" void ResetDefaultRenderStates();
extern "C" void SetEngineRenderFlag(int32_t nFlag, int32_t nValue);

extern "C" bool RecoverRenderDevice() {
    if (!g_pRenderDevice) {
        return false;
    }

    if (!g_bDeviceResetPending) {
        int32_t hr = g_pRenderDevice->m_pD3DDevice->TestCooperativeLevel();
        if (hr == (int32_t)0x88760868) {
            return false;
        }
        if (hr == 0) {
            return true;
        }
        g_bDeviceResetPending = 1;
        g_bDeviceLostFlag = 1;
    }

    ReleaseManagedRenderResources();

    if (g_pRenderDevice->m_nAdapterIndex == g_nCurrentAdapterIndex) {
        int32_t hr = g_pRenderDevice->ResetDevice();
        if (CheckRenderFailure(hr, ".\\Lti\\RenderSystem.cpp", 0x14c)) {
            return false;
        }
    } else {
        g_pRenderDevice->ShutdownDevice(true);
        g_pRenderDevice = 0;
        g_nCurrentAdapterIndex = -1;
        int32_t hr = CreateRenderDevice(-1);
        if (CheckRenderFailure(hr, ".\\Lti\\RenderSystem.cpp", 0x155)) {
            return false;
        }
    }

    g_fWidthScale = (float)g_nTargetWidth * (1.0f / 640.0f);
    g_nViewportWidth = g_nTargetWidth;
    g_nViewportHeight = g_nTargetHeight;
    g_fHeightScale = (float)g_nTargetHeight * (1.0f / 480.0f);
    SetRenderViewport(0, 0, g_nTargetWidth, g_nTargetHeight);

    RestoreManagedRenderResources();
    ResetDefaultRenderStates();
    SetEngineRenderFlag(0xa1, g_nMultisampleEnabled != 0);

    g_bDeviceResetPending = 0;
    g_bDeviceLostFlag = 0;
    return true;
}
