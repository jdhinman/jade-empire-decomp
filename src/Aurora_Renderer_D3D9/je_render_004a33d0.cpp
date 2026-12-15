// Function: je_render_004a33d0
// Address:  0x004a33d0 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:09:22.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a33d0
/*
 * Notes:
 * Subsystem: Direct3D 9 renderer state management (Aurora_Renderer_D3D9.cpp, inline/header helper originating from ../commoninclude\Lti\Dx9_State.h line 111).
 * 
 * Role: Dx9_SetRenderState is a low-level __cdecl wrapper around IDirect3DDevice9::SetRenderState that applies a D3D9 render state directly to the active Direct3D device, validates the returned HRESULT through the engine's DX9 error logger, and records the applied value into the renderer's shadow render-state cache.
 * 
 * Parameters & Key Offsets:
 * - nState (uint32_t, [esp+4]): D3DRENDERSTATETYPE enum value indexing both the D3D9 device state and the global state cache array.
 * - nValue (uint32_t, [esp+8]): New 32-bit render state value (integer, boolean, bitmask, or IEEE-754 float bit-pattern).
 * - g_pAuroraRenderer (global pointer): Renderer singleton whose IDirect3DDevice9* pointer resides at offset +0x5e8.
 * - IDirect3DDevice9 vtable slot 57 (+0xe4): __stdcall SetRenderState(IDirect3DDevice9*, D3DRENDERSTATETYPE, DWORD).
 * - g_aDx9RenderStateCache: Global uint32_t array storing the most recently applied value for each D3DRENDERSTATETYPE index.
 * 
 * Algorithm & Side Effects:
 * 1. Loads the active IDirect3DDevice9* from g_pAuroraRenderer->m_pD3DDevice (+0x5e8) and invokes SetRenderState(nState, nValue) through vtable offset 0xe4.
 * 2. Passes the returned HRESULT along with the source path "../commoninclude\Lti\Dx9_State.h" and line number 111 (0x6f) to Dx9_CheckHResult, which logs non-S_OK codes via DXGetErrorString9/DXGetErrorDescription9.
 * 3. Unconditionally updates g_aDx9RenderStateCache[nState] = nValue even if SetRenderState returned an error, so callers relying on the cache assume the state matches the last requested value.
 * 
 * Edge Cases & Codegen:
 * Assumes g_pAuroraRenderer and m_pD3DDevice are non-null and that nState is within bounds of g_aDx9RenderStateCache. MSVC 7.1 (/O2 /Oy) preserves nState in edi and nValue in esi across both the __stdcall COM call and the __cdecl error-check call, scheduling the renderer/device/vtable loads before the callee-saved register pushes.
 */

#include "je_common.h"

struct IDirect3DDevice9Vtbl {
    void* m_pReserved[57];
    long (__stdcall* SetRenderState)(struct IDirect3DDevice9* pThis, uint32_t nState, uint32_t nValue);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

struct CAuroraRendererD3D9 {
    unsigned char m_pad0[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CAuroraRendererD3D9* g_pAuroraRenderer;
extern uint32_t g_aDx9RenderStateCache[256];

extern "C" bool __cdecl Dx9_CheckHResult(long hr, const char* pszFile, int nLine);

void __cdecl Dx9_SetRenderState(uint32_t nState, uint32_t nValue) {
    IDirect3DDevice9* pDevice = g_pAuroraRenderer->m_pD3DDevice;
    long hr = pDevice->lpVtbl->SetRenderState(pDevice, nState, nValue);
    Dx9_CheckHResult(hr, "../commoninclude\\Lti\\Dx9_State.h", 111);
    g_aDx9RenderStateCache[nState] = nValue;
}
