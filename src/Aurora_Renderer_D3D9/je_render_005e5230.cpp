// Function: je_render_005e5230
// Address:  0x005e5230 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:24:46.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5230
/*
 * Notes:
 * Subsystem & Role: Aurora Direct3D 9 renderer state wrapper (`Dx9SetStencilWriteMask`, declared in `..\commoninclude\Lti\Dx9_State.h`). Updates the D3D9 `D3DRS_STENCILWRITEMASK` render state on the active device, checks the returned `HRESULT`, and records the applied value in the renderer's shadow state cache.
 * 
 * Parameters & Globals:
 * - `dwMask` (`[esp+0x08]` after `push esi`, `__cdecl` caller-cleaned): 32-bit stencil buffer write mask passed to `IDirect3DDevice9::SetRenderState`.
 * - `g_pDx9Renderer` (`0x0076ea40`): Global D3D9 renderer context pointer; holds `IDirect3DDevice9* m_pD3DDevice` at offset `+0x5e8`.
 * - `g_dwStencilWriteMask` (`0x0076cda4`): Cached 32-bit shadow copy of the last applied `D3DRS_STENCILWRITEMASK` value.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_pDx9Renderer->m_pD3DDevice` and dispatches `IDirect3DDevice9::SetRenderState` (COM vtable slot 57, offset `+0xe4`, `__stdcall`) with `State = 59` (`0x3b`, `D3DRS_STENCILWRITEMASK`) and `Value = dwMask`.
 * 2. Passes the returned `HRESULT` to `Dx9CheckHResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111)` (`0x00596e00`, `__cdecl`, line `0x6f`).
 * 3. Stores `dwMask` into `g_dwStencilWriteMask`.
 * 
 * Edge Cases & Codegen:
 * Assumes `g_pDx9Renderer` and `m_pD3DDevice` are non-null (no null guard). MSVC 7.1 (`/O2`) hoists the device pointer and vtable loads before `push esi`, preserves `dwMask` in `esi` across both calls, and cleans the 12-byte `__cdecl` argument frame for `Dx9CheckHResult` with `add esp, 0xc`.
 */

#include "je_common.h"

struct IDirect3DDevice9Vtbl {
    void* m_pad[57];
    int (__stdcall* SetRenderState)(struct IDirect3DDevice9* pThis, uint32_t State, uint32_t Value);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

struct CDx9Renderer {
    uint8_t m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9Renderer* g_pDx9Renderer;
extern uint32_t g_dwStencilWriteMask;

extern "C" void Dx9CheckHResult(int hr, const char* szFile, int nLine);

static const uint32_t D3DRS_STENCILWRITEMASK_STATE = 59;

void Dx9SetStencilWriteMask(uint32_t dwMask) {
    int hr = g_pDx9Renderer->m_pD3DDevice->lpVtbl->SetRenderState(
        g_pDx9Renderer->m_pD3DDevice,
        D3DRS_STENCILWRITEMASK_STATE,
        dwMask
    );
    Dx9CheckHResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    g_dwStencilWriteMask = dwMask;
}
