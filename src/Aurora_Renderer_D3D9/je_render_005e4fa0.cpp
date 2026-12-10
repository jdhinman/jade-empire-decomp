// Function: je_render_005e4fa0
// Address:  0x005e4fa0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:37:39.500Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4fa0
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Direct3D9 Texture Stage State Management (Aurora_Renderer_D3D9.cpp).
 * Role: ClearAllTextureStages() unbinds all four hardware texture stages (0 through 3) on the active Direct3D9 device and synchronizes the renderer's internal texture stage state cache to NULL.
 * 
 * Parameters & Key Struct Offsets:
 * - No parameters (__cdecl void).
 * - g_pD3DDevice (0x76f4f8): global IDirect3DDevice9* COM interface pointer; vtable offset +0x104 (index 65) is IDirect3DDevice9::SetTexture(DWORD Stage, IDirect3DBaseTexture9* pTexture).
 * - SetCachedTextureStage(int nStage, void* pTexture) (0x5c8f80): __cdecl helper updating the engine's software-tracked texture stage cache.
 * 
 * Algorithm & Side Effects:
 * 1. Calls g_pD3DDevice->SetTexture(stage, NULL) sequentially for stages 0, 1, 2, and 3 to release D3D9 texture bindings on the GPU pipeline.
 * 2. Calls SetCachedTextureStage(stage, NULL) sequentially for stages 0, 1, 2, and 3 so subsequent draw calls do not hit stale cache entries.
 * 
 * Edge Cases & Modding Notes:
 * - Assumes g_pD3DDevice is initialized and non-NULL (no null guard).
 * - Critical before device reset, render-target teardown, or custom D3D9 shader/post-processing hooks (e.g., ENB/ReShade-style wrappers) to avoid holding dangling texture references or desynchronizing Aurora's state cache.
 * - Compiler codegen: unrolled calls emit alternating ECX/EDX vtable pointer loads for the four COM __stdcall invocations and fold the four __cdecl cache-clear stack cleanups into a single add esp, 0x20.
 */

class IDirect3DDevice9Stub {
public:
    virtual int __stdcall Pad00() = 0; virtual int __stdcall Pad01() = 0; virtual int __stdcall Pad02() = 0; virtual int __stdcall Pad03() = 0;
    virtual int __stdcall Pad04() = 0; virtual int __stdcall Pad05() = 0; virtual int __stdcall Pad06() = 0; virtual int __stdcall Pad07() = 0;
    virtual int __stdcall Pad08() = 0; virtual int __stdcall Pad09() = 0; virtual int __stdcall Pad10() = 0; virtual int __stdcall Pad11() = 0;
    virtual int __stdcall Pad12() = 0; virtual int __stdcall Pad13() = 0; virtual int __stdcall Pad14() = 0; virtual int __stdcall Pad15() = 0;
    virtual int __stdcall Pad16() = 0; virtual int __stdcall Pad17() = 0; virtual int __stdcall Pad18() = 0; virtual int __stdcall Pad19() = 0;
    virtual int __stdcall Pad20() = 0; virtual int __stdcall Pad21() = 0; virtual int __stdcall Pad22() = 0; virtual int __stdcall Pad23() = 0;
    virtual int __stdcall Pad24() = 0; virtual int __stdcall Pad25() = 0; virtual int __stdcall Pad26() = 0; virtual int __stdcall Pad27() = 0;
    virtual int __stdcall Pad28() = 0; virtual int __stdcall Pad29() = 0; virtual int __stdcall Pad30() = 0; virtual int __stdcall Pad31() = 0;
    virtual int __stdcall Pad32() = 0; virtual int __stdcall Pad33() = 0; virtual int __stdcall Pad34() = 0; virtual int __stdcall Pad35() = 0;
    virtual int __stdcall Pad36() = 0; virtual int __stdcall Pad37() = 0; virtual int __stdcall Pad38() = 0; virtual int __stdcall Pad39() = 0;
    virtual int __stdcall Pad40() = 0; virtual int __stdcall Pad41() = 0; virtual int __stdcall Pad42() = 0; virtual int __stdcall Pad43() = 0;
    virtual int __stdcall Pad44() = 0; virtual int __stdcall Pad45() = 0; virtual int __stdcall Pad46() = 0; virtual int __stdcall Pad47() = 0;
    virtual int __stdcall Pad48() = 0; virtual int __stdcall Pad49() = 0; virtual int __stdcall Pad50() = 0; virtual int __stdcall Pad51() = 0;
    virtual int __stdcall Pad52() = 0; virtual int __stdcall Pad53() = 0; virtual int __stdcall Pad54() = 0; virtual int __stdcall Pad55() = 0;
    virtual int __stdcall Pad56() = 0; virtual int __stdcall Pad57() = 0; virtual int __stdcall Pad58() = 0; virtual int __stdcall Pad59() = 0;
    virtual int __stdcall Pad60() = 0; virtual int __stdcall Pad61() = 0; virtual int __stdcall Pad62() = 0; virtual int __stdcall Pad63() = 0;
    virtual int __stdcall Pad64() = 0;
    virtual int __stdcall SetTexture(unsigned long nStage, void* pTexture) = 0;
};

extern IDirect3DDevice9Stub* g_pD3DDevice;
extern "C" void __cdecl SetCachedTextureStage(int nStage, void* pTexture);

void __cdecl ClearAllTextureStages() {
    g_pD3DDevice->SetTexture(0, 0);
    g_pD3DDevice->SetTexture(1, 0);
    g_pD3DDevice->SetTexture(2, 0);
    g_pD3DDevice->SetTexture(3, 0);
    SetCachedTextureStage(0, 0);
    SetCachedTextureStage(1, 0);
    SetCachedTextureStage(2, 0);
    SetCachedTextureStage(3, 0);
}
