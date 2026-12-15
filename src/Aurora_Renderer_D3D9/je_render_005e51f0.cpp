// Function: je_render_005e51f0
// Address:  0x005e51f0 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:26:08.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e51f0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora Direct3D 9 renderer state-management wrapper in Aurora_Renderer_D3D9.cpp (Dx9SetCullMode, originating from ..\commoninclude\Lti\Dx9_State.h line 111). Updates the Direct3D 9 face-culling render state and records the active translated cull mode in a global state cache.
 * 
 * Parameters & Struct Layout:
 * __cdecl free function taking one stack argument: int nCullMode (at [esp+4]). Accesses the global render context pointer g_pDx9RenderContext, loading its IDirect3DDevice9* m_pD3DDevice member at offset +0x5e8, and indexes the 32-bit lookup table g_adwD3DCullModeMap[] to translate engine cull-mode enum values into D3DCULL constants.
 * 
 * Algorithm & Side Effects:
 * 1. Looks up dwCullValue = g_adwD3DCullModeMap[nCullMode].
 * 2. Invokes IDirect3DDevice9::SetRenderState(D3DRS_CULLMODE /* 22 / 0x16 * /, dwCullValue) via COM vtable slot 57 (byte offset +0xe4).
 * 3. Passes the returned HRESULT to CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111) for error reporting.
 * 4. Stores dwCullValue into the cached global state variable g_dwCurrentCullMode.
 * 
 * Edge Cases & Codegen Notes:
 * Performs no bounds check on nCullMode and no null check on g_pDx9RenderContext or m_pD3DDevice. MSVC 7.1 (/O2) preserves dwCullValue in ESI across the COM __stdcall and __cdecl error-check calls, matching all 18 instructions and 60 bytes cleanly.
 */

#include "je_common.h"

struct IDirect3DDevice9;

struct IDirect3DDevice9Vtbl {
    void* m_pReserved[57];
    long (__stdcall* SetRenderState)(IDirect3DDevice9* pThis, unsigned long dwState, unsigned long dwValue);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

struct CDx9RenderContext {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9RenderContext* g_pDx9RenderContext;
extern unsigned long g_adwD3DCullModeMap[];
extern unsigned long g_dwCurrentCullMode;

extern "C" void CheckDx9Result(long hr, const char* szFile, int nLine);

void Dx9SetCullMode(int nCullMode) {
    unsigned long dwCullValue = g_adwD3DCullModeMap[nCullMode];
    IDirect3DDevice9* pDevice = g_pDx9RenderContext->m_pD3DDevice;
    long hr = pDevice->lpVtbl->SetRenderState(pDevice, 0x16, dwCullValue);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_dwCurrentCullMode = dwCullValue;
}
