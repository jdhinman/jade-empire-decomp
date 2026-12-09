// Function: je_crt_005205a0
// Address:  0x005205a0 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:53:05.920Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005205a0
/*
 * Notes:
 * Subsystem: GUI Rendering / Clipping State Management (`CGuiClippedControl`, `CGuiPanel`, `CGuiDrawable`).
 * 
 * Role: `CGuiClippedControl::RenderWithClip(int nParam)` (`__thiscall`, 1 stack parameter) renders a GUI control's visual element inside a pushed render context, temporarily suppressing global GUI clipping (`g_bGuiClipEnabled`) whenever the control's ancestor hierarchy lacks a root or has its disable-clip flag set.
 * 
 * Parameters & Key Struct Offsets & Globals:
 * - `this` (`ecx`, preserved in `esi`): Control instance.
 *   - vtable `+0x30` (slot 12): `OnPreRender(int nParam)`.
 *   - `+0x28`: `CGuiParentNode* m_pParent` (virtual `GetPanel()` at vtable `+0xc`).
 *   - `+0x98`: `CGuiDrawable* m_pVisual` (virtual `Render(int)` at vtable `+0xc`).
 * - Ancestor chain: `CGuiPanel::GetContainer()` (`+0x28`) -> `CGuiContainer::GetRoot()` (vtable `+0x0`) -> `CGuiRoot::m_bDisableClip` (`+0x88`).
 * - Globals: `g_bGuiClipEnabled` (`0x75ec20`), `PushGuiRenderContext()` (`0x5da410`), `PopGuiRenderContext()` (`0x5da2b0`).
 * - `nParam` (`[esp+0x8]`, cached in `ebx`): Render pass argument.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes `OnPreRender(nParam)` and `PushGuiRenderContext()`.
 * 2. Saves `g_bGuiClipEnabled` in `ebp` and initializes `bAllowClip = 0` (`edi`).
 * 3. Traverses the parent -> panel -> container -> root chain (re-evaluating each virtual getter along the `&&` guard); if all pointers are non-null, sets `bAllowClip = (root->m_bDisableClip == 0)`.
 * 4. If `g_bGuiClipEnabled && !bAllowClip`, sets `g_bGuiClipEnabled = 0`.
 * 5. Calls `m_pVisual->Render(nParam)`, restores `g_bGuiClipEnabled = nSavedClip`, and calls `PopGuiRenderContext()`.
 * 
 * Compiler Codegen Notes:
 * Using the inline accessor `CGuiPanel::GetContainer()` causes MSVC 7.1 `/O2` to load `[eax+0x28]` directly into `ecx` before the virtual `GetRoot()` dispatch (`mov ecx, [eax+0x28]; mov eax, [ecx]; call [eax]`), eliminating the extra `mov ecx, eax` register shuffle.
 */

extern void PushGuiRenderContext();
extern void PopGuiRenderContext();
extern int g_bGuiClipEnabled;

struct CGuiRoot {
    unsigned char m_pad00[0x88];
    int m_bDisableClip;
};

struct CGuiContainer {
    virtual CGuiRoot* GetRoot();
};

struct CGuiPanel {
    unsigned char m_pad00[0x28];
    CGuiContainer* m_pContainer;

    CGuiContainer* GetContainer() { return m_pContainer; }
};

struct CGuiParentNode {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual CGuiPanel* GetPanel();
};

struct CGuiDrawable {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void Render(int nParam);
};

class CGuiClippedControl {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void OnPreRender(int nParam);

    unsigned char m_pad04[0x24];
    CGuiParentNode* m_pParent;
    unsigned char m_pad2C[0x6c];
    CGuiDrawable* m_pVisual;

    void RenderWithClip(int nParam);
};

void CGuiClippedControl::RenderWithClip(int nParam) {
    OnPreRender(nParam);
    PushGuiRenderContext();

    int nSavedClip = g_bGuiClipEnabled;
    int bAllowClip = 0;

    if (m_pParent &&
        m_pParent->GetPanel() &&
        m_pParent->GetPanel()->GetContainer() &&
        m_pParent->GetPanel()->GetContainer()->GetRoot()) {
        bAllowClip = (m_pParent->GetPanel()->GetContainer()->GetRoot()->m_bDisableClip == 0);
    }

    if (g_bGuiClipEnabled && !bAllowClip) {
        g_bGuiClipEnabled = 0;
    }

    m_pVisual->Render(nParam);
    g_bGuiClipEnabled = nSavedClip;
    PopGuiRenderContext();
}
