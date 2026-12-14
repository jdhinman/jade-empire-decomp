// Function: je_render_005e5270
// Address:  0x005e5270 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:14:36.963Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5270
/*
 * Notes:
 * Subsystem & Role:
 * Thin Direct3D 9 renderer wrapper (`SetDx9PixelShaderConstantF`) in `Aurora_Renderer_D3D9.cpp` (associated with `..\commoninclude\Lti\Dx9_State.h`) that forwards pixel shader float-constant uploads directly to the global `IDirect3DDevice9` interface (`g_pD3DDevice` at `0x0076f4f8`).
 * 
 * Parameters & ABI:
 * Uses `__cdecl` calling convention (caller cleans 3 stack parameters, plain `ret`):
 * - `nStartRegister` (`[esp+0x4]`): first pixel shader constant register index (`cN`).
 * - `pConstantData` (`[esp+0x8]`): pointer to packed 4-float constant register data.
 * - `nVector4fCount` (`[esp+0xc]`): number of four-float vectors to upload.
 * Returns the `HRESULT` (`long`) returned by Direct3D 9 in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nVector4fCount` into `EDX` and loads the global `IDirect3DDevice9*` pointer (`0x0076f4f8`) into `EAX`, then reads its COM vtable pointer into `ECX`.
 * 2. Pushes `nVector4fCount`, `pConstantData`, `nStartRegister`, and the COM `this` pointer (`EAX`) right-to-left for `__stdcall`.
 * 3. Dispatches through COM vtable slot 109 (`[ecx+0x1b4]`, `IDirect3DDevice9::SetPixelShaderConstantF`) and returns its `HRESULT` directly.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, calling a COM `__stdcall` vtable slot via `g_pD3DDevice->lpVtbl->SetPixelShaderConstantF(...)` emits the exact 11-instruction, 30-byte frameless wrapper with zero stack delta.
 */

struct IDirect3DDevice9;

struct IDirect3DDevice9Vtbl {
    void* m_pReservedSlots[109];
    long (__stdcall *SetPixelShaderConstantF)(
        IDirect3DDevice9* pDevice,
        unsigned int nStartRegister,
        const float* pConstantData,
        unsigned int nVector4fCount
    );
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

extern IDirect3DDevice9* g_pD3DDevice;

long __cdecl SetDx9PixelShaderConstantF(
    unsigned int nStartRegister,
    const float* pConstantData,
    unsigned int nVector4fCount
) {
    return g_pD3DDevice->lpVtbl->SetPixelShaderConstantF(
        g_pD3DDevice,
        nStartRegister,
        pConstantData,
        nVector4fCount
    );
}
