// Function: je_render_005d2690
// Address:  0x005d2690 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:10:01.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d2690
/*
 * Notes:
 * Role & Subsystem:
 * InitPostProcessTextures (VA 0x005d2690, 260 bytes, Aurora_Renderer_D3D9.cpp) initializes the Direct3D 9 post-processing / bloom subsystem by configuring the global enabled flag and clear color and allocating seven `D3DFMT_A8R8G8B8` (`0x15`) textures (three 1D lookup/gradient textures in `D3DPOOL_MANAGED` and four downsampled render-target textures in `D3DPOOL_DEFAULT`).
 * 
 * Parameters & Key Globals:
 * - Takes no arguments (`__cdecl`, `ret`).
 * - `g_bPostProcessDisabled` (`bool`, `0x0076ea48`): inverted and passed to `SetPostProcessEnabled` (`0x005cb8b0`).
 * - `g_nClearColor` (`uint32_t`, `0x0076f8f8`): passed to `SetPostProcessClearColor` (`0x005c9990`).
 * - `g_pD3DDevice` (`IDirect3DDevice9*`, `0x0076f4f8`): COM interface whose `CreateTexture` method sits at vtable offset `+0x5c` (`__stdcall`, 8 parameters + `this`).
 * - Texture output globals (`IDirect3DTexture9*`): `0x0076f8c0` (`1x256`), `0x0076f8c4` (`256x1`), `0x0076f8c8` (`1x256`), `0x0076f8d8` (`80x60` RT), `0x0076f8d4` (`80x60` RT), `0x0076f8d0` (`160x120` RT), and `0x0076f8cc` (`320x240` RT).
 * 
 * Algorithm & Side Effects:
 * Calls `SetPostProcessEnabled(!g_bPostProcessDisabled)` and `SetPostProcessClearColor(g_nClearColor)`. Then creates three single-mip `D3DFMT_A8R8G8B8` managed textures (`Usage = 0`, `Pool = D3DPOOL_MANAGED = 1`) of sizes `1x256`, `256x1`, and `1x256`, followed by four single-mip `D3DFMT_A8R8G8B8` render-target textures (`Usage = D3DUSAGE_RENDERTARGET = 1`, `Pool = D3DPOOL_DEFAULT = 0`) at `80x60`, `80x60`, `160x120`, and `320x240` (all with `pSharedHandle = NULL`). Return `HRESULT` values are unchecked.
 * 
 * Edge Cases & Codegen Details:
 * MSVC 7.1 coalesces the `__cdecl` stack cleanups of the two initial helper calls into a single `add esp, 0x8` interleaved with loading `g_pD3DDevice` for the first COM call, and alternates `edx`/`ecx` across the seven `IDirect3DDevice9::CreateTexture` vtable dispatches with zero local frame allocation.
 */

#include "je_common.h"

struct IDirect3DTexture9;

struct IDirect3DDevice9 {
    virtual int32_t __stdcall Vfn00();
    virtual int32_t __stdcall Vfn04();
    virtual int32_t __stdcall Vfn08();
    virtual int32_t __stdcall Vfn0C();
    virtual int32_t __stdcall Vfn10();
    virtual int32_t __stdcall Vfn14();
    virtual int32_t __stdcall Vfn18();
    virtual int32_t __stdcall Vfn1C();
    virtual int32_t __stdcall Vfn20();
    virtual int32_t __stdcall Vfn24();
    virtual int32_t __stdcall Vfn28();
    virtual int32_t __stdcall Vfn2C();
    virtual int32_t __stdcall Vfn30();
    virtual int32_t __stdcall Vfn34();
    virtual int32_t __stdcall Vfn38();
    virtual int32_t __stdcall Vfn3C();
    virtual int32_t __stdcall Vfn40();
    virtual int32_t __stdcall Vfn44();
    virtual int32_t __stdcall Vfn48();
    virtual int32_t __stdcall Vfn4C();
    virtual int32_t __stdcall Vfn50();
    virtual int32_t __stdcall Vfn54();
    virtual int32_t __stdcall Vfn58();
    virtual int32_t __stdcall CreateTexture(uint32_t Width, uint32_t Height, uint32_t Levels, uint32_t Usage, uint32_t Format, uint32_t Pool, IDirect3DTexture9** ppTexture, void* pSharedHandle);
};

extern bool g_bPostProcessDisabled;
extern uint32_t g_nClearColor;
extern IDirect3DDevice9* g_pD3DDevice;
extern IDirect3DTexture9* g_pLutTexA;
extern IDirect3DTexture9* g_pLutTexB;
extern IDirect3DTexture9* g_pLutTexC;
extern IDirect3DTexture9* g_pBloomTexQuarterA;
extern IDirect3DTexture9* g_pBloomTexQuarterB;
extern IDirect3DTexture9* g_pBloomTexHalf;
extern IDirect3DTexture9* g_pBloomTexFull;

extern void SetPostProcessEnabled(bool bEnabled);
extern void SetPostProcessClearColor(uint32_t nColor);

void InitPostProcessTextures() {
    SetPostProcessEnabled(!g_bPostProcessDisabled);
    SetPostProcessClearColor(g_nClearColor);
    g_pD3DDevice->CreateTexture(1, 0x100, 1, 0, 0x15, 1, &g_pLutTexA, 0);
    g_pD3DDevice->CreateTexture(0x100, 1, 1, 0, 0x15, 1, &g_pLutTexB, 0);
    g_pD3DDevice->CreateTexture(1, 0x100, 1, 0, 0x15, 1, &g_pLutTexC, 0);
    g_pD3DDevice->CreateTexture(0x50, 0x3c, 1, 1, 0x15, 0, &g_pBloomTexQuarterA, 0);
    g_pD3DDevice->CreateTexture(0x50, 0x3c, 1, 1, 0x15, 0, &g_pBloomTexQuarterB, 0);
    g_pD3DDevice->CreateTexture(0xa0, 0x78, 1, 1, 0x15, 0, &g_pBloomTexHalf, 0);
    g_pD3DDevice->CreateTexture(0x140, 0xf0, 1, 1, 0x15, 0, &g_pBloomTexFull, 0);
}
