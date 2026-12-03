// Function: je_render_00598c70
// Address:  0x00598c70 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:00.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598c70
/*
 * Notes:
 * Purpose: Queries the active Direct3D 9 viewport from the global D3D9 device pointer via IDirect3DDevice9::GetViewport (vtable offset 0xc0, slot 48), passes the returned HRESULT to the renderer error-checking helper (sub_00596e00) along with source file and line 0x36 (54), and populates a 16-byte viewport rectangle (x, y, w, h) with the Y coordinate converted from D3D9 top-down space to bottom-up Aurora screen space (y = g_nScreenHeight - vp.Height - vp.Y). Struct Offsets & ABI: D3DVIEWPORT9 occupies 0x18 bytes on the stack (X at +0x00, Y at +0x04, Width at +0x08, Height at +0x0c, MinZ at +0x10, MaxZ at +0x14). ViewportRect has four 32-bit integer fields at +0x00 (x), +0x04 (y), +0x08 (w), and +0x0c (h). Despite the automated ABI hint, sub_00598c70 is a __cdecl function taking a single output pointer stack parameter ([esp+4] on entry) and returning void with a plain ret. Codegen Rationale: Capturing the GetViewport HRESULT in a local variable before invoking CheckD3DError ensures GetViewport(&vp) executes before pushing 0x36 and the filename pointer onto the stack. Assigning out->y = vp.Y before overwriting it with g_nScreenHeight - vp.Height - vp.Y reproduces the initial store to [eax+0x4] retained by MSVC 2003 across the global height load. Edge Cases: Assumes g_pD3DDevice is valid and non-null; if GetViewport fails, CheckD3DError handles reporting before vp is read, and if vp.Y + vp.Height exceeds g_nScreenHeight, out->y becomes negative.
 */

#include "je_common.h"

struct D3DVIEWPORT9_Min {
    uint32_t X;
    uint32_t Y;
    uint32_t Width;
    uint32_t Height;
    float MinZ;
    float MaxZ;
};

struct IDirect3DDevice9_Min {
    virtual void __stdcall pad0() = 0;
    virtual void __stdcall pad1() = 0;
    virtual void __stdcall pad2() = 0;
    virtual void __stdcall pad3() = 0;
    virtual void __stdcall pad4() = 0;
    virtual void __stdcall pad5() = 0;
    virtual void __stdcall pad6() = 0;
    virtual void __stdcall pad7() = 0;
    virtual void __stdcall pad8() = 0;
    virtual void __stdcall pad9() = 0;
    virtual void __stdcall pad10() = 0;
    virtual void __stdcall pad11() = 0;
    virtual void __stdcall pad12() = 0;
    virtual void __stdcall pad13() = 0;
    virtual void __stdcall pad14() = 0;
    virtual void __stdcall pad15() = 0;
    virtual void __stdcall pad16() = 0;
    virtual void __stdcall pad17() = 0;
    virtual void __stdcall pad18() = 0;
    virtual void __stdcall pad19() = 0;
    virtual void __stdcall pad20() = 0;
    virtual void __stdcall pad21() = 0;
    virtual void __stdcall pad22() = 0;
    virtual void __stdcall pad23() = 0;
    virtual void __stdcall pad24() = 0;
    virtual void __stdcall pad25() = 0;
    virtual void __stdcall pad26() = 0;
    virtual void __stdcall pad27() = 0;
    virtual void __stdcall pad28() = 0;
    virtual void __stdcall pad29() = 0;
    virtual void __stdcall pad30() = 0;
    virtual void __stdcall pad31() = 0;
    virtual void __stdcall pad32() = 0;
    virtual void __stdcall pad33() = 0;
    virtual void __stdcall pad34() = 0;
    virtual void __stdcall pad35() = 0;
    virtual void __stdcall pad36() = 0;
    virtual void __stdcall pad37() = 0;
    virtual void __stdcall pad38() = 0;
    virtual void __stdcall pad39() = 0;
    virtual void __stdcall pad40() = 0;
    virtual void __stdcall pad41() = 0;
    virtual void __stdcall pad42() = 0;
    virtual void __stdcall pad43() = 0;
    virtual void __stdcall pad44() = 0;
    virtual void __stdcall pad45() = 0;
    virtual void __stdcall pad46() = 0;
    virtual void __stdcall pad47() = 0;
    virtual int32_t __stdcall GetViewport(D3DVIEWPORT9_Min* pViewport) = 0;
};

struct ViewportRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

extern IDirect3DDevice9_Min* g_pD3DDevice;
extern int32_t g_nScreenHeight;
void __cdecl CheckD3DError(int32_t hr, const char* file, int32_t line);

void __cdecl sub_00598c70(ViewportRect* out) {
    D3DVIEWPORT9_Min vp;
    int32_t hr = g_pD3DDevice->GetViewport(&vp);
    CheckD3DError(hr, "Aurora_Renderer_D3D9.cpp", 0x36);
    out->x = vp.X;
    out->y = vp.Y;
    out->y = g_nScreenHeight - vp.Height - vp.Y;
    out->w = vp.Width;
    out->h = vp.Height;
}
