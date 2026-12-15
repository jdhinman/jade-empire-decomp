// Function: je_render_005e4f00
// Address:  0x005e4f00 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:54:39.733Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4f00
/*
 * Notes:
 * Configures Direct3D 9 alpha-test comparison function and reference threshold render states in the Aurora D3D9 renderer (SetAlphaTestState, __cdecl, 2 stack arguments, ret).
 * 
 * Parameters & Global State:
 * - nAlphaFunc ([esp+0x4] on entry): Engine alpha comparison enum index used to index g_aAlphaFuncMap[] (at 0x708d68) to translate into a D3DCMPFUNC value.
 * - fAlphaRef ([esp+0x8] on entry): Normalized floating-point alpha test threshold in [0.0f, 1.0f], scaled by 255.0f and truncated to an 8-bit integer reference value.
 * - g_pRenderer (0x76ea40): Global CD3DRenderer* pointer; offset 0x5e8 holds the active IDirect3DDevice9* COM interface pointer (SetRenderState is vtable slot 57, offset 0xe4).
 * - g_dwCachedAlphaFunc (0x76cd1c) and g_dwCachedAlphaRef (0x76cd18): Renderer shadow cache globals updated after each D3D9 state change.
 * 
 * Algorithm & Side Effects:
 * 1. Computes dwRef = (int)(fAlphaRef * 255.0f) and looks up dwFunc = g_aAlphaFuncMap[nAlphaFunc].
 * 2. Calls IDirect3DDevice9::SetRenderState(D3DRS_ALPHAFUNC [25], dwFunc), passes the returned HRESULT to CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111), and records dwFunc in g_dwCachedAlphaFunc.
 * 3. Reloads g_pRenderer->m_pDevice, calls IDirect3DDevice9::SetRenderState(D3DRS_ALPHAREF [24], dwRef), validates the HRESULT via CheckDx9Result at the same header/line, and records dwRef in g_dwCachedAlphaRef.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC 7.1 /G7 (Pentium 4 tuning), which lowers the (int)(fAlphaRef * 255.0f) conversion to an inline x87 control-word chop sequence (fnstcw / or ah, 0xc / fldcw / fistp / fldcw) rather than calling __ftol2, reusing the fAlphaRef stack parameter slot for the saved FPU control word and a 4-byte local (push ecx) for the truncated integer. Storing each SetRenderState HRESULT into a local before calling CheckDx9Result prevents the compiler from hoisting the file/line arguments above the COM call.
 */

#include "je_common.h"

struct IDirect3DDevice9Vtbl {
    void* m_pad[57];
    long (__stdcall *SetRenderState)(IDirect3DDevice9Vtbl** pThis, unsigned long State, unsigned long Value);
};

struct CD3DRenderer {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9Vtbl** m_pDevice;
};

extern CD3DRenderer* g_pRenderer;
extern unsigned long g_aAlphaFuncMap[];
extern unsigned long g_dwCachedAlphaFunc;
extern unsigned long g_dwCachedAlphaRef;

extern "C" void CheckDx9Result(long hr, const char* pszFile, int nLine);

void SetAlphaTestState(int nAlphaFunc, float fAlphaRef) {
    unsigned long dwRef = (int)(fAlphaRef * 255.0f);
    unsigned long dwFunc = g_aAlphaFuncMap[nAlphaFunc];

    IDirect3DDevice9Vtbl** pDev = g_pRenderer->m_pDevice;
    long hr = (*pDev)->SetRenderState(pDev, 25, dwFunc);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    g_dwCachedAlphaFunc = dwFunc;

    pDev = g_pRenderer->m_pDevice;
    hr = (*pDev)->SetRenderState(pDev, 24, dwRef);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    g_dwCachedAlphaRef = dwRef;
}
