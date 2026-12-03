// Function: je_render_0052b5a0
// Address:  0x0052b5a0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:12.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0052b5a0
/*
 * Notes:
 * Purpose: CAuroraObject::sub_0052b5a0 (Aurora_Renderer_D3D9.cpp) wraps the __thiscall member function je_crt_0051c9c0(arg) by temporarily disabling Direct3D 9 multisample antialiasing (D3DRS_MULTISAMPLEANTIALIAS, render state 0xA1 / 161) before the draw/render call and restoring it afterward whenever MSAA is globally enabled. This pattern is typically used for 2D UI, text, or post-process passes that should not be antialiased on an MSAA backbuffer.
 * 
 * Struct Offsets & Vtable Layout: The global renderer pointer g_pRenderer holds an IDirect3DDevice9* pointer at byte offset +0x5E8. IDirect3DDevice9::SetRenderState is called through the COM __stdcall vtable slot at offset +0xE4 (vtable index 57), pushing (value, 0xA1, pDevice). The returned HRESULT is passed to the __cdecl error-checking helper je_render_00596e00(hr, file, 0x6F) (line 111 in the inlined helper), after which the cached MSAA state global g_bMultisampleActive is updated to 0 or 1.
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), defining sub_0052b5a0 as a non-static member function yields __thiscall (ecx = this, one 32-bit stack argument, callee cleanup ret 0x4) with no SEH frame because no local objects have destructors. Inlining SetMultisampleAntialias(uint32_t) produces the exact symmetric 0x6F line constants and lets MSVC schedule cmp [g_bMultisampleEnabled], 0 ahead of push esi / mov esi, ecx at entry and ahead of pop esi / je at exit, loading the stack argument [esp+0x8] into edx before calling je_crt_0051c9c0.
 * 
 * Edge Cases & Modding Notes: When g_bMultisampleEnabled is 0, both D3D9 SetRenderState calls and error checks are skipped completely. Because je_crt_0051c9c0 is an external call, g_bMultisampleEnabled is reloaded afterward, so any MSAA state toggle inside the inner routine is honored before re-enabling.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual void __stdcall V00() = 0; virtual void __stdcall V01() = 0; virtual void __stdcall V02() = 0; virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0; virtual void __stdcall V05() = 0; virtual void __stdcall V06() = 0; virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0; virtual void __stdcall V09() = 0; virtual void __stdcall V10() = 0; virtual void __stdcall V11() = 0;
    virtual void __stdcall V12() = 0; virtual void __stdcall V13() = 0; virtual void __stdcall V14() = 0; virtual void __stdcall V15() = 0;
    virtual void __stdcall V16() = 0; virtual void __stdcall V17() = 0; virtual void __stdcall V18() = 0; virtual void __stdcall V19() = 0;
    virtual void __stdcall V20() = 0; virtual void __stdcall V21() = 0; virtual void __stdcall V22() = 0; virtual void __stdcall V23() = 0;
    virtual void __stdcall V24() = 0; virtual void __stdcall V25() = 0; virtual void __stdcall V26() = 0; virtual void __stdcall V27() = 0;
    virtual void __stdcall V28() = 0; virtual void __stdcall V29() = 0; virtual void __stdcall V30() = 0; virtual void __stdcall V31() = 0;
    virtual void __stdcall V32() = 0; virtual void __stdcall V33() = 0; virtual void __stdcall V34() = 0; virtual void __stdcall V35() = 0;
    virtual void __stdcall V36() = 0; virtual void __stdcall V37() = 0; virtual void __stdcall V38() = 0; virtual void __stdcall V39() = 0;
    virtual void __stdcall V40() = 0; virtual void __stdcall V41() = 0; virtual void __stdcall V42() = 0; virtual void __stdcall V43() = 0;
    virtual void __stdcall V44() = 0; virtual void __stdcall V45() = 0; virtual void __stdcall V46() = 0; virtual void __stdcall V47() = 0;
    virtual void __stdcall V48() = 0; virtual void __stdcall V49() = 0; virtual void __stdcall V50() = 0; virtual void __stdcall V51() = 0;
    virtual void __stdcall V52() = 0; virtual void __stdcall V53() = 0; virtual void __stdcall V54() = 0; virtual void __stdcall V55() = 0;
    virtual void __stdcall V56() = 0;
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
};

struct AuroraRendererD3D9 {
    uint8_t pad_000[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern AuroraRendererD3D9* g_pRenderer;
extern int32_t g_bMultisampleEnabled;
extern int32_t g_bMultisampleActive;
extern "C" void __cdecl je_render_00596e00(int32_t hr, const char* expr, int32_t line);

static inline void SetMultisampleAntialias(uint32_t enable) {
    if (g_bMultisampleEnabled) {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(0xa1, enable);
        je_render_00596e00(hr, "Aurora_Renderer_D3D9.cpp", 0x6f);
        g_bMultisampleActive = enable;
    }
}

struct CAuroraObject {
    void je_crt_0051c9c0(uint32_t arg);
    void sub_0052b5a0(uint32_t arg);
};

void CAuroraObject::sub_0052b5a0(uint32_t arg) {
    SetMultisampleAntialias(0);
    je_crt_0051c9c0(arg);
    SetMultisampleAntialias(1);
}
