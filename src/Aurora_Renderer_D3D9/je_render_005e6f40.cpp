// Function: je_render_005e6f40
// Address:  0x005e6f40 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:18:17.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6f40
/*
 * Notes:
 * CAuroraAreaRenderer::RenderArea (0x005e6f40, 147 bytes) orchestrates a full frame render of an Aurora area, binding the global active renderer pointer, configuring D3D9 render state 0xc3, lazily initializing the scene graph, executing the ordered virtual render passes, and clearing the active renderer pointer on exit.
 * 
 * Parameters & Key Fields:
 * - this (CAuroraAreaRenderer*): Area renderer instance with:
 *   - m_bHasRendered (+0x3ad, byte): Set to 1 once the area render pass completes.
 *   - m_pSceneGraph (+0x404, void*): Lazily constructed scene graph pointer; if NULL, InitSceneGraph() (vtable +0x180) is invoked.
 * - g_pD3DDevice (0x0076f4f8): Global IDirect3DDevice9* used to call SetRenderState(0xc3, 0) (vtable +0xe4, __stdcall).
 * - g_pCurrentAreaRenderer (0x0079e124): Global pointer tracking the currently rendering area instance.
 * 
 * Algorithm & Side Effects:
 * 1. Sets g_pCurrentAreaRenderer = this and calls g_pD3DDevice->SetRenderState(0xc3, 0).
 * 2. If m_pSceneGraph is NULL, calls InitSceneGraph() (vtable +0x180).
 * 3. Calls UpdateRenderTiming() (0x0059be10) followed by the ordered virtual pass sequence: PrepareFrame (+0x184), BeginAreaRender (+0x178), RenderPass(0) (+0x188), RenderPass(1) (+0x188), RenderTransparents (+0x18c), RenderPostEffects (+0x190), and EndAreaRender (+0x17c).
 * 4. Marks m_bHasRendered = 1 and clears g_pCurrentAreaRenderer = NULL.
 * 
 * Compiler & Codegen Notes:
 * - Saves only esi (this) with zero local stack frame; MSVC interleaves the global store g_pCurrentAreaRenderer = this with the SetRenderState argument pushes.
 */

#include "je_common.h"

class ID3DDevice9 {
public:
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08(); virtual void __stdcall V0C();
    virtual void __stdcall V10(); virtual void __stdcall V14(); virtual void __stdcall V18(); virtual void __stdcall V1C();
    virtual void __stdcall V20(); virtual void __stdcall V24(); virtual void __stdcall V28(); virtual void __stdcall V2C();
    virtual void __stdcall V30(); virtual void __stdcall V34(); virtual void __stdcall V38(); virtual void __stdcall V3C();
    virtual void __stdcall V40(); virtual void __stdcall V44(); virtual void __stdcall V48(); virtual void __stdcall V4C();
    virtual void __stdcall V50(); virtual void __stdcall V54(); virtual void __stdcall V58(); virtual void __stdcall V5C();
    virtual void __stdcall V60(); virtual void __stdcall V64(); virtual void __stdcall V68(); virtual void __stdcall V6C();
    virtual void __stdcall V70(); virtual void __stdcall V74(); virtual void __stdcall V78(); virtual void __stdcall V7C();
    virtual void __stdcall V80(); virtual void __stdcall V84(); virtual void __stdcall V88(); virtual void __stdcall V8C();
    virtual void __stdcall V90(); virtual void __stdcall V94(); virtual void __stdcall V98(); virtual void __stdcall V9C();
    virtual void __stdcall VA0(); virtual void __stdcall VA4(); virtual void __stdcall VA8(); virtual void __stdcall VAC();
    virtual void __stdcall VB0(); virtual void __stdcall VB4(); virtual void __stdcall VB8(); virtual void __stdcall VBC();
    virtual void __stdcall VC0(); virtual void __stdcall VC4(); virtual void __stdcall VC8(); virtual void __stdcall VCC();
    virtual void __stdcall VD0(); virtual void __stdcall VD4(); virtual void __stdcall VD8(); virtual void __stdcall VDC();
    virtual void __stdcall VE0();
    virtual long __stdcall SetRenderState(int nState, int nValue);
};

class CAuroraAreaRenderer {
public:
    virtual void V000(); virtual void V004(); virtual void V008(); virtual void V00C();
    virtual void V010(); virtual void V014(); virtual void V018(); virtual void V01C();
    virtual void V020(); virtual void V024(); virtual void V028(); virtual void V02C();
    virtual void V030(); virtual void V034(); virtual void V038(); virtual void V03C();
    virtual void V040(); virtual void V044(); virtual void V048(); virtual void V04C();
    virtual void V050(); virtual void V054(); virtual void V058(); virtual void V05C();
    virtual void V060(); virtual void V064(); virtual void V068(); virtual void V06C();
    virtual void V070(); virtual void V074(); virtual void V078(); virtual void V07C();
    virtual void V080(); virtual void V084(); virtual void V088(); virtual void V08C();
    virtual void V090(); virtual void V094(); virtual void V098(); virtual void V09C();
    virtual void V0A0(); virtual void V0A4(); virtual void V0A8(); virtual void V0AC();
    virtual void V0B0(); virtual void V0B4(); virtual void V0B8(); virtual void V0BC();
    virtual void V0C0(); virtual void V0C4(); virtual void V0C8(); virtual void V0CC();
    virtual void V0D0(); virtual void V0D4(); virtual void V0D8(); virtual void V0DC();
    virtual void V0E0(); virtual void V0E4(); virtual void V0E8(); virtual void V0EC();
    virtual void V0F0(); virtual void V0F4(); virtual void V0F8(); virtual void V0FC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C();
    virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13C();
    virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C();
    virtual void V160(); virtual void V164(); virtual void V168(); virtual void V16C();
    virtual void V170(); virtual void V174();
    virtual void BeginAreaRender();
    virtual void EndAreaRender();
    virtual void InitSceneGraph();
    virtual void PrepareFrame();
    virtual void RenderPass(int nPass);
    virtual void RenderTransparents();
    virtual void RenderPostEffects();

    unsigned char m_pad004[0x3A9];
    unsigned char m_bHasRendered;
    unsigned char m_pad3AE[0x56];
    void* m_pSceneGraph;

    void RenderArea();
};

extern ID3DDevice9* g_pD3DDevice;
extern CAuroraAreaRenderer* g_pCurrentAreaRenderer;
extern void __cdecl UpdateRenderTiming();

void CAuroraAreaRenderer::RenderArea() {
    g_pCurrentAreaRenderer = this;
    g_pD3DDevice->SetRenderState(0xc3, 0);
    if (m_pSceneGraph == 0) {
        InitSceneGraph();
    }
    UpdateRenderTiming();
    PrepareFrame();
    BeginAreaRender();
    RenderPass(0);
    RenderPass(1);
    RenderTransparents();
    RenderPostEffects();
    EndAreaRender();
    m_bHasRendered = 1;
    g_pCurrentAreaRenderer = 0;
}
