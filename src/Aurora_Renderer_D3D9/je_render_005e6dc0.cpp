// Function: je_render_005e6dc0
// Address:  0x005e6dc0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:36:14.758Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6dc0
/*
 * Notes:
 * Purpose: Member routine of AuroraRendererD3D9 (Aurora_Renderer_D3D9.cpp) that initializes and binds the renderer's target descriptor via its sub-renderer interface, configures two 0x1c-byte stage/state blocks (mode 3, indices 1 and 0), applies the primary state block, runs post-setup, and tail-calls finalization.
 * 
 * Struct offsets & vtable slots:
 * - g_pRenderContext (+0x2b0): device/context pointer passed as argument 2 to InitializeTarget.
 * - AuroraRendererD3D9 (+0x000 vptr): calls vtable +0x130 (slot 76, PostSetup) and tail-calls vtable +0x148 (slot 82, FinalizeSetup).
 * - AuroraRendererD3D9 (+0x440): D3D9SubRenderer* m_pSubRenderer.
 * - AuroraRendererD3D9 (+0x478): m_renderTargetDesc; its address is passed to InitializeTarget and BindTarget.
 * - D3D9SubRenderer (+0x000 vptr): calls +0x20 (slot 8, InitializeTarget), +0x24 (slot 9, BindTarget), +0x28 (slot 10, ConfigureStage) twice, and +0x14 (slot 5, ApplyState).
 * - D3D9SubRenderer (+0x088): m_primaryState (0x1c bytes, configured with index 1 and applied via slot 5).
 * - D3D9SubRenderer (+0x0a4): m_secondaryState (0x1c bytes, configured with index 0).
 * 
 * ABI & codegen rationale: Compiled as a void __thiscall member function (this in ECX, 0 stack args). Under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy, the compiler hoists the global load g_pRenderContext->m_pDeviceContext into EDX before pushing ESI/EDI, caches &this->m_renderTargetDesc in EDI across the first two calls, reloads [ESI+0x440] before every virtual call due to potential aliasing while CSEing m_pSubRenderer within each statement for LEA +0x88/+0xa4, schedules global handle loads into EAX before immediate pushes, and turns the final void virtual call into a tail jump (jmp [eax+0x148]) after popping EDI/ESI.
 * 
 * Edge cases: Neither g_pRenderContext nor m_pSubRenderer is null-checked; callers (such as device creation or reset paths) must guarantee both are valid. Because m_pSubRenderer is reloaded from [this+0x440] before each virtual call, hooking an earlier vtable method to replace m_pSubRenderer immediately redirects subsequent calls in the sequence.
 */

#include "je_common.h"

struct RenderContext {
    uint8_t pad_000[0x2b0];
    void* m_pDeviceContext;
};

struct D3D9StateBlock {
    uint8_t m_data[0x1c];
};

class D3D9SubRenderer {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void ApplyState(D3D9StateBlock* pState);
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void InitializeTarget(void* pTarget, void* pDeviceContext);
    virtual void BindTarget(void* pTarget);
    virtual void ConfigureStage(uint32_t handle, int mode, int index, D3D9StateBlock* pState);

    uint8_t pad_004[0x84];
    D3D9StateBlock m_primaryState;
    D3D9StateBlock m_secondaryState;
};

class AuroraRendererD3D9 {
public:
    virtual void R000(); virtual void R004(); virtual void R008(); virtual void R00C();
    virtual void R010(); virtual void R014(); virtual void R018(); virtual void R01C();
    virtual void R020(); virtual void R024(); virtual void R028(); virtual void R02C();
    virtual void R030(); virtual void R034(); virtual void R038(); virtual void R03C();
    virtual void R040(); virtual void R044(); virtual void R048(); virtual void R04C();
    virtual void R050(); virtual void R054(); virtual void R058(); virtual void R05C();
    virtual void R060(); virtual void R064(); virtual void R068(); virtual void R06C();
    virtual void R070(); virtual void R074(); virtual void R078(); virtual void R07C();
    virtual void R080(); virtual void R084(); virtual void R088(); virtual void R08C();
    virtual void R090(); virtual void R094(); virtual void R098(); virtual void R09C();
    virtual void R0A0(); virtual void R0A4(); virtual void R0A8(); virtual void R0AC();
    virtual void R0B0(); virtual void R0B4(); virtual void R0B8(); virtual void R0BC();
    virtual void R0C0(); virtual void R0C4(); virtual void R0C8(); virtual void R0CC();
    virtual void R0D0(); virtual void R0D4(); virtual void R0D8(); virtual void R0DC();
    virtual void R0E0(); virtual void R0E4(); virtual void R0E8(); virtual void R0EC();
    virtual void R0F0(); virtual void R0F4(); virtual void R0F8(); virtual void R0FC();
    virtual void R100(); virtual void R104(); virtual void R108(); virtual void R10C();
    virtual void R110(); virtual void R114(); virtual void R118(); virtual void R11C();
    virtual void R120(); virtual void R124(); virtual void R128(); virtual void R12C();
    virtual void PostSetup();
    virtual void R134(); virtual void R138(); virtual void R13C(); virtual void R140();
    virtual void R144();
    virtual void FinalizeSetup();

    uint8_t pad_004[0x43c];
    D3D9SubRenderer* m_pSubRenderer;
    uint8_t pad_444[0x34];
    uint32_t m_renderTargetDesc;

    void sub_005e6dc0();
};

extern RenderContext* g_pRenderContext;
extern uint32_t g_primaryStageHandle;
extern uint32_t g_secondaryStageHandle;

void AuroraRendererD3D9::sub_005e6dc0() {
    m_pSubRenderer->InitializeTarget(&m_renderTargetDesc, g_pRenderContext->m_pDeviceContext);
    m_pSubRenderer->BindTarget(&m_renderTargetDesc);
    m_pSubRenderer->ConfigureStage(g_primaryStageHandle, 3, 1, &m_pSubRenderer->m_primaryState);
    m_pSubRenderer->ConfigureStage(g_secondaryStageHandle, 3, 0, &m_pSubRenderer->m_secondaryState);
    m_pSubRenderer->ApplyState(&m_pSubRenderer->m_primaryState);
    PostSetup();
    FinalizeSetup();
}
