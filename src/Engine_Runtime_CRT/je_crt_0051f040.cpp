// Function: je_crt_0051f040
// Address:  0x0051f040 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:51:44.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051f040
/*
 * Notes:
 * Subsystem: GUI Toggle / Checkbox Control Rendering (`CGuiToggleControl`, `CGuiElement`).
 * 
 * Role: `CGuiToggleControl::RenderControl(int nParam)` (`__thiscall`, 1 stack parameter) renders a two-state (checked/unchecked) and two-highlight (normal/hovered) GUI control by invoking base pre-render, dispatching the appropriate state sub-element's virtual `Render`, and drawing a shared overlay element.
 * 
 * Parameters & Key Struct Offsets (`CGuiToggleControl`):
 * - `this` (`ecx`, preserved in `esi`): Control instance.
 *   - vtable `+0x30` (slot 12): `OnPreRender(int nParam)`.
 *   - `+0x38`: `unsigned char m_nHoverFlags` (bit 0 = highlighted/hovered).
 *   - `+0xa8`: `CGuiElement m_UncheckedNormal` (virtual `Render` at vtable `+0xc`).
 *   - `+0x16c`: `CGuiElement m_UncheckedHighlight`.
 *   - `+0x230`: `CGuiElement m_Overlay` (always rendered last).
 *   - `+0x2c8`: `unsigned char m_nCheckedFlags` (bit 0 = checked/active).
 *   - `+0x2cc`: `CGuiElement m_CheckedNormal`.
 *   - `+0x390`: `CGuiElement m_CheckedHighlight`.
 * - `nParam` (`[esp+0xc]`, cached in `edi`): Render pass parameter forwarded to every virtual call.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `this->OnPreRender(nParam)` via vtable `+0x30`.
 * 2. Branches on `m_nCheckedFlags & 1` and `m_nHoverFlags & 1` to call `Render(nParam)` on one of the four embedded `CGuiElement` subobjects (`m_CheckedHighlight`, `m_CheckedNormal`, `m_UncheckedHighlight`, or `m_UncheckedNormal`).
 * 3. Calls `m_Overlay.Render(nParam)` regardless of state.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` hoists `mov al, 1` and `push edi` ahead of the outer branch, merges the two normal-state calls (`m_CheckedNormal` and `m_UncheckedNormal`) into a shared `mov eax, [ecx]; call [eax+0xc]`, and tail-duplicates `m_Overlay.Render(nParam)` with its epilogue into each of the three exit paths.
 */

struct CGuiElement {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void Render(int nParam);
};

class CGuiToggleControl {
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

    unsigned char m_pad04[0x34];
    unsigned char m_nHoverFlags;
    unsigned char m_pad39[0x6f];
    CGuiElement m_UncheckedNormal;
    unsigned char m_padAC[0xc0];
    CGuiElement m_UncheckedHighlight;
    unsigned char m_pad170[0xc0];
    CGuiElement m_Overlay;
    unsigned char m_pad234[0x94];
    unsigned char m_nCheckedFlags;
    unsigned char m_pad2C9[0x3];
    CGuiElement m_CheckedNormal;
    unsigned char m_pad2D0[0xc0];
    CGuiElement m_CheckedHighlight;

    void RenderControl(int nParam);
};

void CGuiToggleControl::RenderControl(int nParam) {
    OnPreRender(nParam);
    if (m_nCheckedFlags & 1) {
        if (m_nHoverFlags & 1) {
            m_CheckedHighlight.Render(nParam);
        } else {
            m_CheckedNormal.Render(nParam);
        }
    } else {
        if (m_nHoverFlags & 1) {
            m_UncheckedHighlight.Render(nParam);
        } else {
            m_UncheckedNormal.Render(nParam);
        }
    }
    m_Overlay.Render(nParam);
}
