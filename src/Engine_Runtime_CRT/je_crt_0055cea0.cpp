// Function: je_crt_0055cea0
// Address:  0x0055cea0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:14:35.797Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cea0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiDialogLayout::AlignChildToRightEdge positions an embedded child GUI widget flush against the right edge (with a 5-pixel inner margin) and top edge of a sibling/parent GUI extent inside the Aurora Engine UI subsystem (Engine_Runtime_CRT / GUI panels).
 * 
 * Parameters & Key Struct Layout:
 * - this (CGuiDialogLayout*, ecx): Panel object containing SGuiExtent m_ParentExtent at +0x21c8 (16 bytes: m_nLeft, m_nTop, m_nWidth, m_nHeight) and embedded CGuiWidget m_ChildWidget at +0x25e0 (vtable +0x04 SetExtent(const SGuiExtent&), +0x04 SGuiExtent m_Extent at panel offset +0x25e4).
 * 
 * Algorithm & Side Effects:
 * 1. Copies m_ChildWidget.m_Extent into local childExt and m_ParentExtent into local parentExt.
 * 2. Computes childExt.m_nLeft = parentExt.m_nLeft + (parentExt.m_nWidth - childExt.m_nWidth) - 5 and sets childExt.m_nTop = parentExt.m_nTop while preserving childExt.m_nWidth and childExt.m_nHeight.
 * 3. Invokes virtual m_ChildWidget.SetExtent(childExt) by const reference.
 * 
 * Compiler Codegen Details:
 * Declaring SetExtent(const SGuiExtent&) by const reference and keeping both 16-byte struct copies childExt and parentExt on the stack reproduces the exact 32-byte stack frame (sub esp, 0x20), lea edx, [eax+esi*1-0x5] arithmetic, and all 34 instructions under MSVC 7.1 (/O2) with stack_delta == 0.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiWidget {
public:
    virtual void V00();
    virtual void SetExtent(const SGuiExtent& ext);
    SGuiExtent m_Extent;
};

class CGuiDialogLayout {
public:
    int m_nPad0[2162];
    SGuiExtent m_ParentExtent;
    int m_nPad21D8[258];
    CGuiWidget m_ChildWidget;

    void AlignChildToRightEdge();
};

void CGuiDialogLayout::AlignChildToRightEdge() {
    SGuiExtent childExt = m_ChildWidget.m_Extent;
    SGuiExtent parentExt = m_ParentExtent;
    childExt.m_nLeft = parentExt.m_nLeft + (parentExt.m_nWidth - childExt.m_nWidth) - 5;
    childExt.m_nTop = parentExt.m_nTop;
    m_ChildWidget.SetExtent(childExt);
}
