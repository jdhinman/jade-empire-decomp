// Function: je_render_00596190
// Address:  0x00596190 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:28:49.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596190
/*
 * Notes:
 * CRenderDevice::CreateOrResetDevice (0x00596190, 202 bytes, from .\Lti\RenderDevice.cpp) creates or resets the Direct3D 9 HAL rendering device using the cached presentation parameters and logs the outcome and available texture memory.
 * 
 * Parameters & Key Offsets:
 * - Void member function on CRenderDevice (this in ecx), returning HRESULT (long).
 * - CRenderDevice layout: uint32_t m_nAdapter (+0x2c), D3DPRESENT_PARAMETERS m_PresentParams (+0x5ac, 0x3c bytes), IDirect3DDevice9* m_pD3DDevice (+0x5e8), and uint8_t m_nDeviceFlags (+0x5ec, bit 4 = 0x10 selects software vertex processing).
 * - Globals: IDirect3D9* g_pDirect3D (0x0076ea3c) and HWND g_hFocusWindow (0x0076ea30).
 * - Logging helpers: LogD3DError (0x00596e00), LogRenderInfo (0x00596ce0), and FlushRenderDebugLog (0x00618c60).
 * 
 * Algorithm & Side Effects:
 * 1. If m_pD3DDevice is already non-null, calls `m_pD3DDevice->Reset(&m_PresentParams)` (vtable +0x40), passes the HRESULT to `LogD3DError(hr, ".\\Lti\\RenderDevice.cpp", 0x11A)`, and returns `hr`.
 * 2. Otherwise selects behavior flags `0x24` (`D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED`) if `m_nDeviceFlags & 0x10` is set, else `0x44` (`D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED`), and calls `g_pDirect3D->CreateDevice(m_nAdapter, D3DDEVTYPE_HAL, g_hFocusWindow, flags, &m_PresentParams, &m_pD3DDevice)`.
 * 3. On failure (`hr != 0`), logs error at line 0xDE, logs `"  Error creating D3D device for adapter %u!\r\n  "`, and clears `m_pD3DDevice = 0`.
 * 4. On success, logs `"  Created HAL Device.  Texture Mem = %uMB\r\n"` using `GetAvailableTextureMem() >> 20` (vtable +0x10).
 * 5. Calls `FlushRenderDebugLog()` and returns `hr`.
 * 
 * Codegen Notes:
 * Typing `m_nDeviceFlags` as `uint8_t` emits `mov al, [esi+0x5ec]; and al, 0x10; neg al; sbb eax, eax; and al, 0xe0; add eax, 0x44`, and placing a single `FlushRenderDebugLog(); return hr;` after `if/else` causes MSVC 7.1 to tail-duplicate it while coloring `&m_pD3DDevice` in `edi` and `hr` in `ebx`.
 */

#include "je_common.h"

struct D3DPRESENT_PARAMETERS_MIN {
    uint8_t m_data[0x3C];
};

struct IDirect3DDevice9Min {
    virtual long __stdcall V00(); virtual long __stdcall V01(); virtual long __stdcall V02(); virtual long __stdcall V03();
    virtual uint32_t __stdcall GetAvailableTextureMem(); // +0x10 (slot 4)
    virtual long __stdcall V05(); virtual long __stdcall V06(); virtual long __stdcall V07(); virtual long __stdcall V08();
    virtual long __stdcall V09(); virtual long __stdcall V10(); virtual long __stdcall V11(); virtual long __stdcall V12();
    virtual long __stdcall V13(); virtual long __stdcall V14(); virtual long __stdcall V15();
    virtual long __stdcall Reset(D3DPRESENT_PARAMETERS_MIN* pPresentationParameters); // +0x40 (slot 16)
};

struct IDirect3D9Min {
    virtual long __stdcall V00(); virtual long __stdcall V01(); virtual long __stdcall V02(); virtual long __stdcall V03();
    virtual long __stdcall V04(); virtual long __stdcall V05(); virtual long __stdcall V06(); virtual long __stdcall V07();
    virtual long __stdcall V08(); virtual long __stdcall V09(); virtual long __stdcall V10(); virtual long __stdcall V11();
    virtual long __stdcall V12(); virtual long __stdcall V13(); virtual long __stdcall V14(); virtual long __stdcall V15();
    virtual long __stdcall CreateDevice(
        uint32_t nAdapter,
        uint32_t nDeviceType,
        void* hFocusWindow,
        uint32_t nBehaviorFlags,
        D3DPRESENT_PARAMETERS_MIN* pPresentationParameters,
        IDirect3DDevice9Min** ppReturnedDeviceInterface); // +0x40 (slot 16)
};

extern IDirect3D9Min* g_pDirect3D;
extern void* g_hFocusWindow;

extern void __cdecl LogD3DError(long hr, const char* szFile, int nLine);
extern void __cdecl LogRenderInfo(const char* szFormat, ...);
extern void __cdecl FlushRenderDebugLog();

class CRenderDevice {
public:
    uint8_t m_pad00[0x2C];
    uint32_t m_nAdapter;                          // +0x2C
    uint8_t m_pad30[0x57C];
    D3DPRESENT_PARAMETERS_MIN m_PresentParams;    // +0x5AC
    IDirect3DDevice9Min* m_pD3DDevice;            // +0x5E8
    uint8_t m_nDeviceFlags;                       // +0x5EC

    long CreateOrResetDevice();
};

long CRenderDevice::CreateOrResetDevice() {
    if (m_pD3DDevice != 0) {
        long hr = m_pD3DDevice->Reset(&m_PresentParams);
        LogD3DError(hr, ".\\Lti\\RenderDevice.cpp", 0x11A);
        return hr;
    }

    uint32_t nBehaviorFlags = (m_nDeviceFlags & 0x10) ? 0x24 : 0x44;
    long hr = g_pDirect3D->CreateDevice(
        m_nAdapter,
        1,
        g_hFocusWindow,
        nBehaviorFlags,
        &m_PresentParams,
        &m_pD3DDevice);
    if (hr != 0) {
        LogD3DError(hr, ".\\Lti\\RenderDevice.cpp", 0xDE);
        LogRenderInfo("  Error creating D3D device for adapter %u!\r\n  ", m_nAdapter);
        m_pD3DDevice = 0;
    } else {
        LogRenderInfo("  Created HAL Device.  Texture Mem = %uMB\r\n", m_pD3DDevice->GetAvailableTextureMem() >> 20);
    }

    FlushRenderDebugLog();
    return hr;
}
