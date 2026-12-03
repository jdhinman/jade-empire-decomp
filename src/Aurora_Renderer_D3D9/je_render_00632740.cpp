// Function: je_render_00632740
// Address:  0x00632740 (539 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:15:33.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632740
/*
 * Notes:
 * Purpose: Post-pass render-state restoration method in Aurora_Renderer_D3D9.cpp (VA 0x00632740, 539 bytes, 151 instructions). Called at the end of geometry/effect render passes to pop the renderer transform stack (je_render_005cbb20 / PopRenderTransform), finalize the embedded sub-state at +0x1cc (je_render_005f4760), and restore Direct3D9 render states through g_pDeviceHost->m_pDevice (+0x5e8, IDirect3DDevice9 COM vtable slot 57 / +0xe4 SetRenderState), checking every HRESULT via je_render_00596e00(hr, file, 0x6f) and mirroring each value into the global render-state cache array g_anRenderStateCache[state].
 * 
 * Struct & Global Offsets:
 * - AuroraRendererD3D9 (this in ecx, preserved in edi): +0x004 RenderContext* m_pContext (cached into ebp before the sub-state call), +0x138 uint32_t m_nRenderMode (when equal to 1, restores two additional mapped render states to 1 and 0), +0x1cc RenderSubState m_subState (embedded object whose __thiscall method je_render_005f4760 is invoked).
 * - RenderContext (ebp): +0x1e4 32-bit packed flags word with bit 13 (mask 0x2000) indicating whether color-write/stencil-write masks (D3DRS_COLORWRITEENABLE=0xa8 -> 0xf, D3DRS_STENCILWRITEMASK=0x3b -> 0) and a final mapped render state (value 0) must be restored.
 * - D3D9DeviceHost (global pointer g_pDeviceHost): +0x5e8 IDirect3DDevice9* m_pDevice.
 * - Global state table/cache: g_nFillMode (restored to D3DRS_FILLMODE = 0x8), five mapped D3DRENDERSTATETYPE globals checked against sentinel 0x7fffffff (D3DRS_FORCE_DWORD; the first falls back to __cdecl je_render_004a33d0(0x16, 2) when unmapped), and g_anRenderStateCache[] updated by constant address for literal states (0x8, 0xa8, 0x3b) and [esi*4+<addr>] for dynamic states.
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale:
 * - Non-static __thiscall member function taking one 1-byte boolean parameter (bEnableExtra at [esp+0x14], cleaned with ret 0x4) with no local stack frame.
 * - Declaring je_render_005cbb20 as a free 0-arg __cdecl function rather than a member on this keeps this at 3 member uses (+0x4, +0x1cc, +0x138), so MSVC 13.10.3077 (/O2 /Ob2 /Oy) assigns edi to this and esi to fillMode and all five mapped state IDs; after the final use of this at [edi+0x138], MSVC reuses edi to hold constant 0 (xor edi, edi on both entry edges around the state3 check).
 * - Expressing the bit-13 check via an inline const bool getter on RenderContext prevents MSVC from narrowing the read into test byte ptr [ebp+0x1e5], 0x20, emitting mov edx, [ebp+0x1e4]; shr edx, 0xd; test bl, dl, which keeps constant 1 in ebx (for bl) and pContext in ebp without spilling.
 * 
 * Edge Cases:
 * - Any mapped render state equal to 0x7fffffff (unsupported on PC D3D9) is skipped cleanly without calling SetRenderState or writing g_anRenderStateCache, except state1 which invokes je_render_004a33d0(0x16, 2).
 * - Passing bEnableExtra == false skips state4; clearing bit 13 of m_pContext+0x1e4 skips the color-write, stencil-write, and state5 resets. Both m_pContext and g_pDeviceHost->m_pDevice are assumed non-null.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual void __stdcall vfn_00(); virtual void __stdcall vfn_01(); virtual void __stdcall vfn_02(); virtual void __stdcall vfn_03();
    virtual void __stdcall vfn_04(); virtual void __stdcall vfn_05(); virtual void __stdcall vfn_06(); virtual void __stdcall vfn_07();
    virtual void __stdcall vfn_08(); virtual void __stdcall vfn_09(); virtual void __stdcall vfn_10(); virtual void __stdcall vfn_11();
    virtual void __stdcall vfn_12(); virtual void __stdcall vfn_13(); virtual void __stdcall vfn_14(); virtual void __stdcall vfn_15();
    virtual void __stdcall vfn_16(); virtual void __stdcall vfn_17(); virtual void __stdcall vfn_18(); virtual void __stdcall vfn_19();
    virtual void __stdcall vfn_20(); virtual void __stdcall vfn_21(); virtual void __stdcall vfn_22(); virtual void __stdcall vfn_23();
    virtual void __stdcall vfn_24(); virtual void __stdcall vfn_25(); virtual void __stdcall vfn_26(); virtual void __stdcall vfn_27();
    virtual void __stdcall vfn_28(); virtual void __stdcall vfn_29(); virtual void __stdcall vfn_30(); virtual void __stdcall vfn_31();
    virtual void __stdcall vfn_32(); virtual void __stdcall vfn_33(); virtual void __stdcall vfn_34(); virtual void __stdcall vfn_35();
    virtual void __stdcall vfn_36(); virtual void __stdcall vfn_37(); virtual void __stdcall vfn_38(); virtual void __stdcall vfn_39();
    virtual void __stdcall vfn_40(); virtual void __stdcall vfn_41(); virtual void __stdcall vfn_42(); virtual void __stdcall vfn_43();
    virtual void __stdcall vfn_44(); virtual void __stdcall vfn_45(); virtual void __stdcall vfn_46(); virtual void __stdcall vfn_47();
    virtual void __stdcall vfn_48(); virtual void __stdcall vfn_49(); virtual void __stdcall vfn_50(); virtual void __stdcall vfn_51();
    virtual void __stdcall vfn_52(); virtual void __stdcall vfn_53(); virtual void __stdcall vfn_54(); virtual void __stdcall vfn_55();
    virtual void __stdcall vfn_56();
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value);
};

extern uint32_t g_anRenderStateCache[256];
extern const char g_szD3DSourceFile[];
extern "C" void __cdecl PopRenderTransform();
extern "C" void __cdecl CheckD3DResult(int32_t hr, const char *file, int32_t line);
extern "C" void __cdecl HandleFallbackState(uint32_t state, uint32_t value);

struct D3D9DeviceHost {
    uint8_t m_pad000[0x5e8];
    IDirect3DDevice9 *m_pDevice;

    void SetRenderState(uint32_t state, uint32_t value) {
        int32_t hr = m_pDevice->SetRenderState(state, value);
        CheckD3DResult(hr, g_szD3DSourceFile, 0x6f);
        g_anRenderStateCache[state] = value;
    }
};

extern D3D9DeviceHost *g_pDeviceHost;
extern uint32_t g_nFillMode;
extern uint32_t g_nMappedState1;
extern uint32_t g_nMappedState2;
extern uint32_t g_nMappedState3;
extern uint32_t g_nMappedState4;
extern uint32_t g_nMappedState5;

struct RenderContext {
    uint8_t m_pad000[0x1e4];
    uint32_t m_flagsLow : 13;
    uint32_t m_bResetColorStencil : 1;
    uint32_t m_flagsHigh : 18;
    bool IsColorStencilReset() const {
        return m_bResetColorStencil != 0;
    }
};

struct RenderSubState {
    void ApplySubState();
};

struct AuroraRendererD3D9 {
    uint32_t m_pad000;
    RenderContext *m_pContext;
    uint8_t m_pad008[0x130];
    uint32_t m_nRenderMode;
    uint8_t m_pad13c[0x90];
    RenderSubState m_subState;

    void sub_00632740(bool bEnableExtra);
};

void AuroraRendererD3D9::sub_00632740(bool bEnableExtra) {
    PopRenderTransform();
    RenderContext *pContext = m_pContext;
    m_subState.ApplySubState();

    uint32_t fillMode = g_nFillMode;
    g_pDeviceHost->SetRenderState(0x8, fillMode);

    uint32_t state1 = g_nMappedState1;
    if (state1 == 0x7fffffff) {
        HandleFallbackState(0x16, 2);
    } else {
        g_pDeviceHost->SetRenderState(state1, 1);
    }

    if (m_nRenderMode == 1) {
        uint32_t state2 = g_nMappedState2;
        if (state2 != 0x7fffffff) {
            g_pDeviceHost->SetRenderState(state2, 1);
        }
        uint32_t state3 = g_nMappedState3;
        if (state3 != 0x7fffffff) {
            g_pDeviceHost->SetRenderState(state3, 0);
        }
    }

    if (bEnableExtra) {
        uint32_t state4 = g_nMappedState4;
        if (state4 != 0x7fffffff) {
            g_pDeviceHost->SetRenderState(state4, 1);
        }
    }

    if (pContext->IsColorStencilReset()) {
        g_pDeviceHost->SetRenderState(0xa8, 0xf);
        g_pDeviceHost->SetRenderState(0x3b, 0);
        uint32_t state5 = g_nMappedState5;
        if (state5 != 0x7fffffff) {
            g_pDeviceHost->SetRenderState(state5, 0);
        }
    }
}
