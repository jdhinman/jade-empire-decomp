// Function: je_render_005e6d30
// Address:  0x005e6d30 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:07.907Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6d30
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall render-pass wrapper method (VA 0x005E6D30, 141 bytes, 0 stack args, ECX=this) that executes a depth-write-disabled sub-pass (typically translucent/alpha or sky/effect geometry) bracketed by stage/profiler hooks. It first calls __cdecl je_render_005c8840(2) to open pass stage 2, then invokes an inline Z-write helper that dereferences the global D3D render context pointer g_pRenderContext at offset +0x5E8 to obtain the IDirect3DDevice9 interface and calls COM __stdcall SetRenderState (vtable offset +0xE4, slot 57) with state 0x0E (D3DRS_ZWRITEENABLE) and value 0. The returned HRESULT is verified via __cdecl je_render_00596e00(hr, g_szD3DCheckFile, 0x6F) (source line 111) and the cached global state g_nZWriteEnable is set to 0. Next it calls __cdecl je_render_005c7a80(0, 1) and dispatches the virtual render callback this->RenderPass() through this->vtable at offset +0x134 (slot 77). Afterwards it restores D3DRS_ZWRITEENABLE to 1 through the same device pointer and line-0x6F HRESULT check, updates g_nZWriteEnable = 1, and closes stage 2 with __cdecl je_render_005c88f0(2). Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy), ESI preserves this across calls, __cdecl stack cleanups are deferred and merged across adjacent calls (add esp, 0x14 for 12+8 bytes; add esp, 0x10 for 12+4 bytes) while flushing add esp, 0x4 ahead of the COM __stdcall call, and global stores are scheduled between constant argument pushes and the following call. Edge cases: assumes g_pRenderContext and its +0x5E8 device pointer are non-null, does not early-return on failed SetRenderState HRESULTs, and unconditionally restores D3DRS_ZWRITEENABLE to 1 rather than preserving prior state.
 */

#include "je_common.h"

struct IDirect3DDevice9Vtbl {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value);
};

struct D3DRenderContext {
    uint8_t pad[0x5e8];
    IDirect3DDevice9Vtbl *m_pDevice;
};

extern D3DRenderContext *g_pRenderContext;
extern int32_t g_nZWriteEnable;
extern const char g_szD3DCheckFile[];

extern void __cdecl je_render_005c8840(int32_t passId);
extern void __cdecl je_render_00596e00(int32_t hr, const char *file, int32_t line);
extern void __cdecl je_render_005c7a80(int32_t arg0, int32_t arg1);
extern void __cdecl je_render_005c88f0(int32_t passId);

static inline void SetZWriteEnable(uint32_t enable) {
    int32_t hr = g_pRenderContext->m_pDevice->SetRenderState(0xe, enable);
    je_render_00596e00(hr, g_szD3DCheckFile, 0x6f);
    g_nZWriteEnable = enable;
}

struct AuroraRendererD3D9 {
    virtual void vfn_000();
    virtual void vfn_004();
    virtual void vfn_008();
    virtual void vfn_00c();
    virtual void vfn_010();
    virtual void vfn_014();
    virtual void vfn_018();
    virtual void vfn_01c();
    virtual void vfn_020();
    virtual void vfn_024();
    virtual void vfn_028();
    virtual void vfn_02c();
    virtual void vfn_030();
    virtual void vfn_034();
    virtual void vfn_038();
    virtual void vfn_03c();
    virtual void vfn_040();
    virtual void vfn_044();
    virtual void vfn_048();
    virtual void vfn_04c();
    virtual void vfn_050();
    virtual void vfn_054();
    virtual void vfn_058();
    virtual void vfn_05c();
    virtual void vfn_060();
    virtual void vfn_064();
    virtual void vfn_068();
    virtual void vfn_06c();
    virtual void vfn_070();
    virtual void vfn_074();
    virtual void vfn_078();
    virtual void vfn_07c();
    virtual void vfn_080();
    virtual void vfn_084();
    virtual void vfn_088();
    virtual void vfn_08c();
    virtual void vfn_090();
    virtual void vfn_094();
    virtual void vfn_098();
    virtual void vfn_09c();
    virtual void vfn_0a0();
    virtual void vfn_0a4();
    virtual void vfn_0a8();
    virtual void vfn_0ac();
    virtual void vfn_0b0();
    virtual void vfn_0b4();
    virtual void vfn_0b8();
    virtual void vfn_0bc();
    virtual void vfn_0c0();
    virtual void vfn_0c4();
    virtual void vfn_0c8();
    virtual void vfn_0cc();
    virtual void vfn_0d0();
    virtual void vfn_0d4();
    virtual void vfn_0d8();
    virtual void vfn_0dc();
    virtual void vfn_0e0();
    virtual void vfn_0e4();
    virtual void vfn_0e8();
    virtual void vfn_0ec();
    virtual void vfn_0f0();
    virtual void vfn_0f4();
    virtual void vfn_0f8();
    virtual void vfn_0fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void RenderPass();

    void sub_005e6d30();
};

void AuroraRendererD3D9::sub_005e6d30() {
    je_render_005c8840(2);
    SetZWriteEnable(0);
    je_render_005c7a80(0, 1);
    this->RenderPass();
    SetZWriteEnable(1);
    je_render_005c88f0(2);
}
