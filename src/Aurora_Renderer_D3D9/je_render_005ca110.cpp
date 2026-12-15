// Function: je_render_005ca110
// Address:  0x005ca110 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:59:36.731Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca110
/*
 * Notes:
 * Subsystem: Direct3D 9 Renderer / Sampler State Cache (Aurora_Renderer_D3D9.cpp / Dx9_State.h).
 * Role: Dx9_SetSamplerMipMapLodBias sets D3DSAMP_MIPMAPLODBIAS (sampler state 8) on the active IDirect3DDevice9 for the specified texture sampler stage, validates the returned HRESULT, and mirrors the new value into the renderer's global sampler state cache.
 * 
 * Parameters & Globals (__cdecl, 2 stack args):
 * - nSampler (uint32_t): D3D9 texture sampler stage index (0..15).
 * - nValue (uint32_t): raw 32-bit DWORD value (IEEE-754 float bit pattern for LOD bias) passed to SetSamplerState.
 * - g_pD3D9Renderer (CD3D9Renderer* at 0x0076EA40): global renderer singleton; +0x5E8 holds IDirect3DDevice9* m_pDevice.
 * - g_aSamplerStateCache (64-byte stride array; slot 8 base at 0x0076D0D8): per-sampler cached DWORD state table (16 DWORDs = 64 bytes per stage).
 * 
 * Algorithm & Codegen:
 * Fetches m_pDevice from g_pD3D9Renderer->m_pDevice (+0x5E8) and dispatches COM __stdcall IDirect3DDevice9::SetSamplerState (vtable +0x114, slot 69) with (m_pDevice, nSampler, 8, nValue). Passes the returned HRESULT to CheckD3D9Result (0x00596E00) with source file "..\\commoninclude\\Lti\\Dx9_State.h" and line 139 (0x8B). Finally computes nSampler << 6 (64-byte stride) and stores nValue into the sampler state cache. Under MSVC 7.1 (/O2), ESI/EDI preserve nSampler/nValue across both calls.
 */

#include "je_common.h"

struct ID3D9DeviceVtbl {
    void* m_aSlots[69];
    int (__stdcall *SetSamplerState)(void* pDevice, uint32_t nSampler, uint32_t nType, uint32_t nValue);
};

struct ID3D9Device {
    ID3D9DeviceVtbl* lpVtbl;
};

struct CD3D9Renderer {
    uint8_t m_aPad[0x5E8];
    ID3D9Device* m_pDevice;
};

struct SD3D9SamplerStateCache {
    uint32_t m_aStates[16];
};

extern CD3D9Renderer* g_pD3D9Renderer;
extern SD3D9SamplerStateCache g_aSamplerStateCache[16];
extern "C" void CheckD3D9Result(int hr, const char* pszFile, int nLine);

void Dx9_SetSamplerMipMapLodBias(uint32_t nSampler, uint32_t nValue) {
    int hr = g_pD3D9Renderer->m_pDevice->lpVtbl->SetSamplerState(
        g_pD3D9Renderer->m_pDevice, nSampler, 8, nValue);
    CheckD3D9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 139);
    g_aSamplerStateCache[nSampler].m_aStates[8] = nValue;
}
