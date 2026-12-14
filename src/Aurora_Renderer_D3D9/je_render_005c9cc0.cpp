// Function: je_render_005c9cc0
// Address:  0x005c9cc0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:29:56.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9cc0
/*
 * Notes:
 * SetFogRenderStateFloat is a Direct3D 9 render-state wrapper in Aurora_Renderer_D3D9.cpp (called from 0x005e6e50) that translates an engine fog/render-state enum index to a D3DRENDERSTATETYPE value and forwards a float parameter bit-cast to DWORD into IDirect3DDevice9::SetRenderState.
 * 
 * Parameters and globals: uses cdecl with int32_t nFogParam at [esp+0x4] and float fValue at [esp+0x8]. It reads the global IDirect3DDevice9* pointer g_pD3DDevice (0x0076f4f8) and indexes into the static D3DRENDERSTATETYPE lookup table at 0x00708cd0 (whose first entry is 0x1B / D3DRS_FOGENABLE, adjacent to other fog render states). It dispatches through IDirect3DDevice9 vtable slot 57 (offset +0xE4, SetRenderState, __stdcall).
 * 
 * Algorithm and invariants: unconditionally indexes g_aFogRenderStateMap[nFogParam] (no bounds check) and bit-casts fValue to uint32_t via an inline FloatToDword helper before calling g_pD3DDevice->SetRenderState(state, dwValue). Assumes g_pD3DDevice is initialized and non-null.
 * 
 * Codegen: compiled as a 40-byte leaf cdecl wrapper with zero stack frame. Inlining FloatToDword(float fVal) { return *(uint32_t*)&fVal; } causes MSVC 7.1 to copy [esp+0x8] to itself through EAX and reload it into EDX before pushing the DWORD value, mapped D3DRENDERSTATETYPE, and device pointer for the stdcall vtable dispatch.
 */

#include "je_common.h"

struct IDirect3DDevice9Vtbl {
    void* m_slots[57];
    int32_t (__stdcall *SetRenderState)(void* pDevice, uint32_t nState, uint32_t nValue);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

extern IDirect3DDevice9* g_pD3DDevice;
extern uint32_t g_aFogRenderStateMap[];

static inline uint32_t FloatToDword(float fVal) {
    return *reinterpret_cast<uint32_t*>(&fVal);
}

void SetFogRenderStateFloat(int32_t nFogParam, float fValue) {
    g_pD3DDevice->lpVtbl->SetRenderState(g_pD3DDevice, g_aFogRenderStateMap[nFogParam], FloatToDword(fValue));
}
