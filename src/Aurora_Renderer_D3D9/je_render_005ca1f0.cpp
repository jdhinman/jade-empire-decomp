// Function: je_render_005ca1f0
// Address:  0x005ca1f0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:25:47.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca1f0
/*
 * Notes:
 * AurDXBeginScene (Aurora_Renderer_D3D9.cpp / aurdxcore.cpp) lazily begins a Direct3D 9 rendering scene on the active renderer device when not already inside a scene block.
 * 
 * Parameters & State:
 * - Takes no parameters and returns void.
 * - Reads and updates global boolean g_bInD3DScene (0x0076f90c), which tracks whether IDirect3DDevice9::BeginScene has been called without a matching EndScene.
 * - Reads global pointer g_pD3DDevice (0x0076f4f8), the active IDirect3DDevice9 interface pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Short-circuit guards verify that g_bInD3DScene is false, g_pD3DDevice is non-null, and CheckD3DDeviceReady() (0x00597c60, which queries IDirect3DDevice9::TestCooperativeLevel for D3DERR_DEVICELOST) returns true.
 * 2. If all checks pass, it invokes IDirect3DDevice9::BeginScene (vtable slot 41, offset 0xa4) via COM __stdcall dispatch.
 * 3. The returned HRESULT is passed to CheckD3DResult (0x00596e00) along with source file string ".\\aurdxcore.cpp" and line number 14805 (0x39d5) for error reporting.
 * 4. Sets g_bInD3DScene to true unconditionally after the call (even if BeginScene reported an error, preserving paired BeginScene/EndScene state tracking).
 * 
 * Edge Cases & Codegen:
 * - Safe to call repeatedly before draw calls across multiple renderer entry points; subsequent calls short-circuit on the first byte test against g_bInD3DScene.
 * - Compiled with MSVC 7.1 (/O2 /Oy) as a frameless 18-instruction function with direct memory compares for the global guards and a single 12-byte stack cleanup after the cdecl CheckD3DResult call.
 */

#include "je_common.h"

typedef long HRESULT;

struct IDirect3DDevice9Vtbl {
    void* m_pMethods[41];
    HRESULT (__stdcall *BeginScene)(struct IDirect3DDevice9* pThis);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

extern bool g_bInD3DScene;
extern IDirect3DDevice9* g_pD3DDevice;

extern bool CheckD3DDeviceReady();
extern bool CheckD3DResult(HRESULT hr, const char* pszFile, int nLine);

void AurDXBeginScene() {
    if (!g_bInD3DScene && g_pD3DDevice != 0 && CheckD3DDeviceReady()) {
        HRESULT hr = g_pD3DDevice->lpVtbl->BeginScene(g_pD3DDevice);
        CheckD3DResult(hr, ".\\aurdxcore.cpp", 14805);
        g_bInD3DScene = true;
    }
}
