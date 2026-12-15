// Function: je_render_00595ddc
// Address:  0x00595ddc (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:22:10.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595ddc
/*
 * Notes:
 * CRenderDevice::ResetDevice() is a Direct3D 9 device-management method in Aurora_Renderer_D3D9.cpp (originally .\Lti\RenderDevice.cpp) that resets the underlying IDirect3DDevice9 using the device's stored presentation parameters and logs the returned HRESULT.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CRenderDevice instance.
 *   - +0x5AC: D3DPRESENT_PARAMETERS m_PresentParams (0x3C-byte structure describing backbuffer dimensions, format, swap effect, and windowed/fullscreen mode).
 *   - +0x5E8: IDirect3DDevice9* m_pD3DDevice (COM pointer to the Direct3D 9 device interface).
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pD3DDevice and dispatches COM vtable slot 16 (offset +0x40), IDirect3DDevice9::Reset(m_pD3DDevice, &m_PresentParams), using __stdcall.
 * 2. Passes the returned HRESULT to LogD3DResult(hr, ".\Lti\RenderDevice.cpp", 282) (0x11A) for error diagnostics/logging.
 * 3. Returns the HRESULT from IDirect3DDevice9::Reset directly to the caller.
 * 
 * Edge Cases & Codegen:
 * Assumes m_pD3DDevice is non-null; callers must have released D3DPOOL_DEFAULT resources prior to calling ResetDevice(). Under MSVC 7.1 /O2 /Oy, this __thiscall method preserves esi to hold hr across the __cdecl LogD3DResult call (add esp, 0xC), advances ecx by 0x5AC in place for &m_PresentParams, and returns hr in eax with a plain ret.
 */

struct D3DPresentParameters {
    unsigned char m_data[0x3C];
};

struct IDirect3DDevice9Vtbl {
    void* m_pad[16];
    long (__stdcall* Reset)(struct IDirect3DDevice9* pThis, D3DPresentParameters* pPresentationParameters);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

extern void LogD3DResult(long hr, const char* pFileName, int nLineNumber);

class CRenderDevice {
public:
    unsigned char m_pad00[0x5AC];
    D3DPresentParameters m_PresentParams;
    IDirect3DDevice9* m_pD3DDevice;

    long ResetDevice();
};

long CRenderDevice::ResetDevice()
{
    long hr = m_pD3DDevice->lpVtbl->Reset(m_pD3DDevice, &m_PresentParams);
    LogD3DResult(hr, ".\\Lti\\RenderDevice.cpp", 0x11A);
    return hr;
}
