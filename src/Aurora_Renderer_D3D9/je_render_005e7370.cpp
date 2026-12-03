// Function: je_render_005e7370
// Address:  0x005e7370 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:26:13.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7370
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005E7370, 133 bytes, 1 stack arg, ret 0x4) toggling or resetting D3D9 render pipeline/device state on AuroraRendererD3D9 based on a 32-bit integer mode flag.
 * 
 * Struct Offsets:
 * - AuroraRendererD3D9+0x440 (m_pShader): pointer to shader/effect interface with vtable slots +0x08 (1 arg: static tag/descriptor address) and +0x0C (3 args: &this->m_renderTargetInfo, g_pRendererState->m_nField2B0, g_nRenderParam).
 * - AuroraRendererD3D9+0x448 (m_pDevice): pointer to D3D9 device/state manager interface with vtable slots +0x1C (1 arg: m_nDeviceParam), +0x24 (1 arg: &g_pRendererState->m_field2C8), and +0x28 (1 arg: &g_pRendererState->m_field2C8).
 * - AuroraRendererD3D9+0x478 (m_renderTargetInfo): embedded data/descriptor block passed by address to m_pShader->vfn_0c.
 * - AuroraRendererD3D9+0x498 (m_nDeviceParam): 32-bit parameter passed to m_pDevice->vfn_1c.
 * - RendererStateBlock (dereferenced from global pointer g_pRendererState): 32-bit value at +0x2B0 and embedded sub-object/block at +0x2C8.
 * 
 * ABI & Codegen Rationale:
 * - Writing `if (flag == 0) { ... } else { m_pDevice->vfn_28(...); }` causes MSVC 7.1 `/O2` to hoist the common `mov ecx, [esi+0x448]` load above `jne`, keep the full setup path (`flag == 0`) as the straight-line fallthrough (calling helper `je_render_0059be10` between vfn_1c and vfn_24), modify `esi` in-place via `add esi, 0x478` once `this` is dead, and tail-call optimize the `else` branch into `pop esi; mov [esp+0x4], eax; jmp [edx+0x28]`.
 * 
 * Edge Cases:
 * - Any non-zero value of `flag` takes the single tail-call path (`vfn_28`) and bypasses `je_render_0059be10` and both `m_pShader` virtual calls. None of `m_pDevice`, `m_pShader`, or `g_pRendererState` are null-checked, so callers must ensure the renderer and global state block are initialized prior to invocation.
 */

#include "je_common.h"

extern "C" void je_render_0059be10();

struct RendererStateBlock {
    uint8_t m_pad000[0x2b0];
    uint32_t m_nField2B0;
    uint8_t m_pad2b4[0x14];
    uint32_t m_field2C8;
};

struct RenderDeviceInterface {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c(uint32_t param);
    virtual void vfn_20();
    virtual void vfn_24(void *statePtr);
    virtual void vfn_28(void *statePtr);
};

struct RenderShaderInterface {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(const void *param);
    virtual void vfn_0c(void *targetData, uint32_t field2B0, uint32_t globalVal);
};

extern RendererStateBlock *g_pRendererState;
extern uint32_t g_nRenderParam;
extern const char g_szRenderTag[];

struct AuroraRendererD3D9 {
    uint8_t m_pad000[0x440];
    RenderShaderInterface *m_pShader;
    uint32_t m_pad444;
    RenderDeviceInterface *m_pDevice;
    uint8_t m_pad44c[0x2c];
    uint8_t m_renderTargetInfo[0x20];
    uint32_t m_nDeviceParam;

    void sub_005e7370(int32_t flag);
};

void AuroraRendererD3D9::sub_005e7370(int32_t flag) {
    if (flag == 0) {
        m_pDevice->vfn_1c(m_nDeviceParam);
        je_render_0059be10();
        m_pDevice->vfn_24(&g_pRendererState->m_field2C8);
        m_pShader->vfn_08(g_szRenderTag);
        m_pShader->vfn_0c(m_renderTargetInfo, g_pRendererState->m_nField2B0, g_nRenderParam);
    } else {
        m_pDevice->vfn_28(&g_pRendererState->m_field2C8);
    }
}
