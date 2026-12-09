// Function: je_ui_00534680
// Address:  0x00534680 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:59:14.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534680
/*
 * Notes:
 * Subsystem: UI GUI Layout / Icon-Prefixed Panel Extent (`CGuiIconPanel`, `CGuiBasePanel`, `CGuiExtent`).
 * 
 * Role: `CGuiIconPanel::SetPanelExtent(const CGuiExtent& ext)` (`__thiscall`, 1 stack parameter) partitions an incoming bounding rectangle between the embedded left-aligned icon sub-control (`m_Icon`) and the base panel body.
 * 
 * Parameters & Key Struct Offsets (`CGuiIconPanel`):
 * - `this` (`ecx`, preserved in `esi`): Icon panel control.
 *   - `+0x2c8`: `CGuiExtent m_InnerExtent` — base panel inner layout extent updated by `CGuiBasePanel::SetExtent` (`0x525790`).
 *   - `+0x514`: `CGuiSubControl m_Icon` — embedded icon control with virtual `SetExtent(const CGuiExtent&)` at vtable `+0x4` and `CGuiExtent m_Extent` at `+0x518` (`+0x4` inside `m_Icon`).
 * - `ext` (`[esp+0x24]`): Const reference to incoming 16-byte `CGuiExtent` (`m_nLeft`, `m_nTop`, `m_nWidth`, `m_nHeight`).
 * 
 * Algorithm & Side Effects:
 * 1. Copies `panelExt = ext` (`[esp+0x1c]`) and caches `int nLeft = ext.m_nLeft` in `edi`.
 * 2. Copies `iconExt = m_Icon.m_Extent` (`[esp+0xc]`), shifts `panelExt.m_nLeft += iconExt.m_nWidth`, shrinks `panelExt.m_nWidth -= iconExt.m_nWidth`, and applies `CGuiBasePanel::SetExtent(panelExt)` (`0x525790`).
 * 3. Copies the updated `iconExt = m_InnerExtent`, restores `iconExt.m_nLeft = nLeft`, and invokes `m_Icon.SetExtent(iconExt)` via vtable `+0x4`.
 * 
 * Compiler Codegen Notes:
 * Caching `int nLeft = ext.m_nLeft` before `CGuiBasePanel::SetExtent` allows `ext` to die immediately after copying `panelExt`, keeping `nLeft` in `edi` across the base call and matching all 52 instructions and the `0x20`-byte stack frame for both `CGuiExtent` locals.
 */

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiSubControl {
    virtual void vfn00();
    virtual void SetExtent(const CGuiExtent& ext);

    CGuiExtent m_Extent;
};

struct CGuiBasePanel {
    unsigned char m_pad00[0x2c8];
    CGuiExtent m_InnerExtent;
    unsigned char m_pad2D8[0x23c];
    CGuiSubControl m_Icon;

    void SetExtent(const CGuiExtent& ext);
};

class CGuiIconPanel : public CGuiBasePanel {
public:
    void SetPanelExtent(const CGuiExtent& ext);
};

void CGuiIconPanel::SetPanelExtent(const CGuiExtent& ext) {
    CGuiExtent panelExt = ext;
    int nLeft = ext.m_nLeft;
    CGuiExtent iconExt = m_Icon.m_Extent;
    panelExt.m_nLeft += iconExt.m_nWidth;
    panelExt.m_nWidth -= iconExt.m_nWidth;
    CGuiBasePanel::SetExtent(panelExt);

    iconExt = m_InnerExtent;
    iconExt.m_nLeft = nLeft;
    m_Icon.SetExtent(iconExt);
}
