// Function: je_render_006175d0
// Address:  0x006175d0 (612 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:16.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006175d0
/*
 * Notes:
 * Function sub_006175d0 (Aurora_Renderer_D3D9.cpp) is a __thiscall member method on a renderable node/overlay object (1 unused 4-byte stack argument, ret 0x4, 0x10-byte local stack frame). It copies the node's RGBA color channels from offsets +0x44 (m_r), +0x48 (m_g), +0x4c (m_b), and +0x50 (m_a) into a stack-allocated Color4 and immediately returns without touching D3D9 state if alpha == 0.0f (x87 fucompp/fnstsw/test ah,0x44/jnp). Otherwise it disables three mapped D3D9 render states via g_pRenderer->m_pDevice->SetRenderState (AuroraD3D9Renderer +0x5e8, IDirect3DDevice9 vtable +0xe4 / slot 57), checking each HRESULT with je_render_00596e00(hr, g_szD3D9File, 0x6f) and mirroring the value into g_renderStateCache[rs]. When the second state slot equals sentinel 0x7fffffff, it falls back to unbinding the active texture stage via IDirect3DDevice9::SetTexture (vtable +0x104 / slot 65) and je_render_005c8f80(g_activeTexStage, 0); MSVC hoists the shared push 0x0 before the branch. It then submits the local color to je_render_005c7d20(&color), draws primary geometry at +0x6c via je_render_005d1f10(9, m_geomA), re-enables two render states (value 1), selects render/blend parameters via je_render_005c7a80 based on boolean byte +0xc4 ((2, 2) if non-zero else (0, 1)), draws secondary geometry at +0xc8 via je_render_005d1f10(3, m_geomB), and restores two final render states (value 1). Codegen note: copying the four float fields individually rather than as a 16-byte Color4 aggregate is essential under MSVC .NET 2003 (/O2) to emit direct [ebp+offset] loads and preserve exact scratch-register allocation across all subsequent state-change blocks.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0;
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0; virtual void v61() = 0;
    virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0;
    virtual int32_t __stdcall SetTexture(uint32_t stage, void* texture) = 0;
};

struct AuroraD3D9Renderer {
    uint8_t pad_000[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern AuroraD3D9Renderer* g_pRenderer;
extern IDirect3DDevice9* g_pD3DDevice;
extern uint32_t g_activeTexStage;
extern uint32_t g_renderStateMap[32];
extern uint32_t g_renderStateCache[256];
extern const char g_szD3D9File[];

extern "C" {
    void __cdecl je_render_00596e00(int32_t hr, const char* file, int32_t line);
    void __cdecl je_render_005c8f80(uint32_t stage, void* tex);
    void __cdecl je_render_005c7d20(const void* color);
    void __cdecl je_render_005d1f10(int32_t mode, void* geom);
    void __cdecl je_render_005c7a80(int32_t a, int32_t b);
}

static inline void ApplyRenderStateIdx(int32_t idx, uint32_t val) {
    uint32_t rs = g_renderStateMap[idx];
    if (rs != 0x7fffffff) {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(rs, val);
        je_render_00596e00(hr, g_szD3D9File, 0x6f);
        g_renderStateCache[rs] = val;
    }
}

struct Color4 {
    float r, g, b, a;
};

struct RenderNode {
    uint8_t pad_00[0x44];
    float m_r;
    float m_g;
    float m_b;
    float m_a;
    uint8_t pad_54[0x18];
    uint8_t m_geomA[0x58];
    uint8_t m_flagC4;
    uint8_t pad_C5[0x3];
    uint8_t m_geomB[0x10];

    void sub_006175d0(int32_t unusedParam);
};

void RenderNode::sub_006175d0(int32_t unusedParam) {
    Color4 color;
    color.r = m_r;
    color.g = m_g;
    color.b = m_b;
    color.a = m_a;
    if (color.a == 0.0f) {
        return;
    }
    ApplyRenderStateIdx(0, 0);
    uint32_t rsTex = g_renderStateMap[1];
    if (rsTex == 0x7fffffff) {
        g_pD3DDevice->SetTexture(g_activeTexStage, 0);
        je_render_005c8f80(g_activeTexStage, 0);
    } else {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(rsTex, 0);
        je_render_00596e00(hr, g_szD3D9File, 0x6f);
        g_renderStateCache[rsTex] = 0;
    }
    ApplyRenderStateIdx(2, 0);
    je_render_005c7d20(&color);
    je_render_005d1f10(9, m_geomA);
    ApplyRenderStateIdx(3, 1);
    ApplyRenderStateIdx(4, 1);
    if (m_flagC4 != 0) {
        je_render_005c7a80(2, 2);
    } else {
        je_render_005c7a80(0, 1);
    }
    je_render_005d1f10(3, m_geomB);
    ApplyRenderStateIdx(5, 1);
    ApplyRenderStateIdx(6, 1);
}
