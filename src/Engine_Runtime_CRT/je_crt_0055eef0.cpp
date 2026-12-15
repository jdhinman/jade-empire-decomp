// Function: je_crt_0055eef0
// Address:  0x0055eef0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:26:26.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055eef0
/*
 * Notes:
 * Renders a BioWare Aurora GUI screen panel along with its currently active scene widget and embedded overlay element (CGuiScreenPanel::RenderScreenPanel, __thiscall, 1 stack argument, ret 0x4).
 * 
 * Parameters and key fields:
 * - pRenderContext (void*): active rendering context/pass argument forwarded to base and child virtual render calls.
 * - this+0x28 (CGuiAppProxy* m_pAppProxy): engine/application proxy whose vtable slot 0 (GetAppContext) returns the active CGuiAppContext.
 * - CGuiAppContext+0x8C (CGuiSceneState* m_pSceneState): scene/GUI state pointer containing m_pActiveWidget at +0x17C.
 * - this+0x3AA0 (CGuiOverlay m_Overlay): embedded polymorphic overlay element rendered after the active widget.
 * 
 * Algorithm and side effects:
 * 1. Calls the base class method RenderPanelBase(pRenderContext) to render the underlying panel contents.
 * 2. Queries m_pAppProxy->GetAppContext()->m_pSceneState->m_pActiveWidget; if non-null:
 *    a. Calls SetRenderEnabled(1) (vtable offset +0x3C) on the active widget.
 *    b. Calls Render(pRenderContext) (vtable offset +0x2C) on the active widget.
 *    c. Calls SetRenderEnabled(0) (vtable offset +0x3C) on the active widget to restore its visibility/enabled flag.
 *    d. Dispatches Render(pRenderContext) (vtable offset +0x2C) virtually on the embedded m_Overlay subobject at this+0x3AA0.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2):
 * Because m_pAppProxy->GetAppContext() is a virtual call, MSVC re-evaluates the full pointer chain on each statement rather than caching the result across calls. Calling Render on m_Overlay through an inline pointer accessor (&m_Overlay) preserves the virtual dispatch via [esi+0x3AA0] instead of devirtualizing the embedded member call.
 */

class CGuiElement {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void Render(void* pRenderContext) = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void SetRenderEnabled(int bEnabled) = 0;
};

class CGuiOverlay : public CGuiElement {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void Render(void* pRenderContext) {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void SetRenderEnabled(int bEnabled) {}
};

class CGuiSceneState {
public:
    unsigned char m_pad00[0x17C];
    CGuiElement* m_pActiveWidget;
};

class CGuiAppContext {
public:
    unsigned char m_pad00[0x8C];
    CGuiSceneState* m_pSceneState;
};

class CGuiAppProxy {
public:
    virtual CGuiAppContext* GetAppContext() = 0;
};

class CGuiPanelBase {
public:
    unsigned char m_pad00[0x28];
    CGuiAppProxy* m_pAppProxy;

    void RenderPanelBase(void* pRenderContext);
};

class CGuiScreenPanel : public CGuiPanelBase {
public:
    unsigned char m_pad2C[0x3AA0 - 0x2C];
    CGuiOverlay m_Overlay;

    CGuiElement* GetOverlayElement() { return &m_Overlay; }
    void RenderScreenPanel(void* pRenderContext);
};

void CGuiScreenPanel::RenderScreenPanel(void* pRenderContext) {
    RenderPanelBase(pRenderContext);
    if (m_pAppProxy->GetAppContext()->m_pSceneState->m_pActiveWidget != 0) {
        m_pAppProxy->GetAppContext()->m_pSceneState->m_pActiveWidget->SetRenderEnabled(1);
        m_pAppProxy->GetAppContext()->m_pSceneState->m_pActiveWidget->Render(pRenderContext);
        m_pAppProxy->GetAppContext()->m_pSceneState->m_pActiveWidget->SetRenderEnabled(0);
        GetOverlayElement()->Render(pRenderContext);
    }
}
