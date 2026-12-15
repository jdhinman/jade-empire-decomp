// Function: je_render_005df060
// Address:  0x005df060 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:25:45.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df060
/*
 * Notes:
 * Function Role & Subsystem:
 * Direct3D 9 render-state callback in Aurora_Renderer_D3D9.cpp (via ..\commoninclude\Lti\Dx9_State.h line 111) that translates an engine fill-mode enum into a D3DFILLMODE constant, applies D3DRS_FILLMODE to the active device, validates the HRESULT, and updates the cached fill-mode state.
 * 
 * Parameters & Data Structures:
 * - nUnused (unsigned int, [esp+0x04]): Unused first callback parameter (e.g., render-state index or stage slot).
 * - nFillMode (unsigned int, [esp+0x08]): Engine fill-mode enum index into g_anFillModeTable (DWORD array at 0x708DB4).
 * - Global g_pRenderer (CAuroraRendererD3D9* at 0x76EA40) holds IDirect3DDevice9* m_pD3DDevice at offset 0x5E8.
 * - Global g_nCachedFillMode (DWORD at 0x76CCD8) caches the most recently applied D3DFILLMODE value.
 * 
 * Algorithm & Side Effects:
 * Looks up nD3DFillMode = g_anFillModeTable[nFillMode], retrieves g_pRenderer->m_pD3DDevice, invokes IDirect3DDevice9::SetRenderState (vtable index 57, offset 0xE4, __stdcall) with D3DRS_FILLMODE (8) and nD3DFillMode, passes the returned HRESULT to CheckD3D9Error with "..\\commoninclude\\Lti\\Dx9_State.h" and line 111 (0x6F), and stores nD3DFillMode into g_nCachedFillMode.
 * 
 * Edge Cases & Codegen Notes:
 * Assumes nFillMode is in bounds for g_anFillModeTable and that g_pRenderer and m_pD3DDevice are non-null. Compiled as __cdecl with /Oy; MSVC 7.1 preserves the translated D3DFILLMODE in callee-saved esi across both SetRenderState and CheckD3D9Error so it can be written directly to g_nCachedFillMode before popping esi and returning.
 */

#include <windows.h>

struct IDirect3DDevice9Vtbl {
    void* m_pReserved[57];
    HRESULT (__stdcall *SetRenderState)(
        struct IDirect3DDevice9* pThis,
        unsigned int nState,
        unsigned int nValue
    );
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

struct CAuroraRendererD3D9 {
    unsigned char m_pad000[0x5E8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CAuroraRendererD3D9* g_pRenderer;
extern unsigned int g_anFillModeTable[];
extern unsigned int g_nCachedFillMode;
extern "C" bool CheckD3D9Error(HRESULT hr, const char* szFile, int nLine);

void SetFillModeState(unsigned int nUnused, unsigned int nFillMode) {
    unsigned int nD3DFillMode = g_anFillModeTable[nFillMode];
    IDirect3DDevice9* pDevice = g_pRenderer->m_pD3DDevice;
    HRESULT hr = pDevice->lpVtbl->SetRenderState(pDevice, 8, nD3DFillMode);
    CheckD3D9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    g_nCachedFillMode = nD3DFillMode;
}
