// Function: je_render_005e6ca0
// Address:  0x005e6ca0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:43.632Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6ca0
/*
 * Notes:
 * Purpose: Clears the Direct3D 9 stencil buffer in Aurora_Renderer_D3D9.cpp to the stencil midpoint (1 << (bits - 1)) - 1 (e.g., 127 / 0x7F for an 8-bit stencil buffer, preventing underflow in shadow-volume stencil passes) after resetting the stencil write mask to 0xFF.
 * 
 * Struct Offsets & Vtable Layout: AuroraRendererD3D9 holds IDirect3DDevice9* m_pDevice at offset +0x5E8. IDirect3DDevice9::SetRenderState is invoked at vtable offset +0xE4 (slot 57, __stdcall) with D3DRS_STENCILWRITEMASK (0x3B) and value 0xFF. IDirect3DDevice9::Clear is invoked at vtable offset +0xAC (slot 43, __stdcall) on global g_pD3DDevice with Count=0, pRects=NULL, Flags=D3DCLEAR_STENCIL (0x4), Color=g_clearColor, Z=1.0f (0x3F800000), and Stencil=g_stencilClearValue. Both HRESULTs are passed to the __cdecl error-reporting helper je_render_00596e00(hr, file, line) with line numbers 0x6F (111) and 0x59 (89), reflecting inlined SetRenderState and Clear wrappers.
 * 
 * ABI & Codegen Rationale: Zero stack arguments and plain ret with no frame pointer. Assigning g_stencilWriteMask = 0xFF between the first je_render_00596e00 call and Clear allows MSVC .NET 2003 /O2 to float the global store past the non-aliasing global loads down to right before the indirect vptr dereference (mov ecx, [eax]). Computing (1u << (bits - 1)) - 1 yields the exact lea/mov/shl/sub sequence.
 * 
 * Edge Cases: When je_render_0061d330() returns 0, g_stencilClearValue is left unmodified rather than shifting by -1, while the write mask reset to 0xFF and D3DCLEAR_STENCIL Clear call still execute unconditionally.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual int32_t __stdcall v00() = 0;
    virtual int32_t __stdcall v01() = 0;
    virtual int32_t __stdcall v02() = 0;
    virtual int32_t __stdcall v03() = 0;
    virtual int32_t __stdcall v04() = 0;
    virtual int32_t __stdcall v05() = 0;
    virtual int32_t __stdcall v06() = 0;
    virtual int32_t __stdcall v07() = 0;
    virtual int32_t __stdcall v08() = 0;
    virtual int32_t __stdcall v09() = 0;
    virtual int32_t __stdcall v10() = 0;
    virtual int32_t __stdcall v11() = 0;
    virtual int32_t __stdcall v12() = 0;
    virtual int32_t __stdcall v13() = 0;
    virtual int32_t __stdcall v14() = 0;
    virtual int32_t __stdcall v15() = 0;
    virtual int32_t __stdcall v16() = 0;
    virtual int32_t __stdcall v17() = 0;
    virtual int32_t __stdcall v18() = 0;
    virtual int32_t __stdcall v19() = 0;
    virtual int32_t __stdcall v20() = 0;
    virtual int32_t __stdcall v21() = 0;
    virtual int32_t __stdcall v22() = 0;
    virtual int32_t __stdcall v23() = 0;
    virtual int32_t __stdcall v24() = 0;
    virtual int32_t __stdcall v25() = 0;
    virtual int32_t __stdcall v26() = 0;
    virtual int32_t __stdcall v27() = 0;
    virtual int32_t __stdcall v28() = 0;
    virtual int32_t __stdcall v29() = 0;
    virtual int32_t __stdcall v30() = 0;
    virtual int32_t __stdcall v31() = 0;
    virtual int32_t __stdcall v32() = 0;
    virtual int32_t __stdcall v33() = 0;
    virtual int32_t __stdcall v34() = 0;
    virtual int32_t __stdcall v35() = 0;
    virtual int32_t __stdcall v36() = 0;
    virtual int32_t __stdcall v37() = 0;
    virtual int32_t __stdcall v38() = 0;
    virtual int32_t __stdcall v39() = 0;
    virtual int32_t __stdcall v40() = 0;
    virtual int32_t __stdcall v41() = 0;
    virtual int32_t __stdcall v42() = 0;
    virtual int32_t __stdcall Clear(uint32_t count, const void* rects, uint32_t flags, uint32_t color, float z, uint32_t stencil) = 0;
    virtual int32_t __stdcall v44() = 0;
    virtual int32_t __stdcall v45() = 0;
    virtual int32_t __stdcall v46() = 0;
    virtual int32_t __stdcall v47() = 0;
    virtual int32_t __stdcall v48() = 0;
    virtual int32_t __stdcall v49() = 0;
    virtual int32_t __stdcall v50() = 0;
    virtual int32_t __stdcall v51() = 0;
    virtual int32_t __stdcall v52() = 0;
    virtual int32_t __stdcall v53() = 0;
    virtual int32_t __stdcall v54() = 0;
    virtual int32_t __stdcall v55() = 0;
    virtual int32_t __stdcall v56() = 0;
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
};

struct AuroraRendererD3D9 {
    uint8_t m_pad[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern AuroraRendererD3D9* g_pRenderer;
extern IDirect3DDevice9* g_pD3DDevice;
extern uint32_t g_stencilClearValue;
extern uint32_t g_clearColor;
extern uint32_t g_stencilWriteMask;

extern uint32_t je_render_0061d330();
extern void je_render_00596e00(int32_t hr, const char* file, int32_t line);

void sub_005e6ca0() {
    uint32_t bits = je_render_0061d330();
    if (bits != 0) {
        g_stencilClearValue = (1u << (bits - 1)) - 1;
    }
    int32_t hr = g_pRenderer->m_pDevice->SetRenderState(0x3b, 0xff);
    je_render_00596e00(hr, "Aurora_Renderer_D3D9.cpp", 0x6f);
    g_stencilWriteMask = 0xff;
    hr = g_pD3DDevice->Clear(0, 0, 4, g_clearColor, 1.0f, g_stencilClearValue);
    je_render_00596e00(hr, "Aurora_Renderer_D3D9.cpp", 0x59);
}
