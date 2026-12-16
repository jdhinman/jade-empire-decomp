// Function: je_ui_0051fc80
// Address:  0x0051fc80 (342 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:17:08.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051fc80
/*
 * Notes:
 * Subsystem & Purpose: CGuiScrollBar::Draw(float fAlpha) (je_ui_0051fc80, VA 0x0051fc80, 342 bytes, UI_GUI_Menus subsystem) renders a scrollbar control's base element, optional track and thumb graphics, and its top/left and bottom/right directional arrow graphics by reusing a single embedded CGuiImage with dynamically updated extent and flip-style flags.
 * 
 * Calling Convention & Stack Frame: __thiscall member function with `this` in ECX (saved in ESI) and one float stack argument fAlpha at [esp+0x1c] (loaded into EBP, cleaned via ret 0x4). Allocates a 0x10-byte local frame for the 16-byte CGuiExtent arrowExtent copy ([esp+0xc..0x18] after pushes). bDrawTopArrow is kept in ECX and bDrawBottomArrow in EBX.
 * 
 * Struct Layout & Virtual Calls: On CGuiScrollBar: vtable +0x30 is DrawBase(float); +0x04 CGuiExtent m_extent (m_nLeft, m_nTop, m_nWidth, m_nHeight); +0x98 int m_nMaxValue; +0xa4 int m_nCurValue; +0xb0 bit 0 m_nScrollStyle (0 = standard scrollbar drawing track/thumb + both arrows; 1 = arrows-only pager drawing top arrow when m_nMaxValue > 0 && m_nCurValue >= 1 and bottom arrow when m_nMaxValue > 0 && m_nCurValue < m_nMaxValue); +0xb4 CGuiBorder m_trackBorder (0xc4 bytes, derived from CGuiDrawable); +0x178 CGuiImage m_thumbImage (0x98 bytes); +0x210 CGuiImage m_arrowImage (0x98 bytes, with embedded CGuiImageParams m_params at +0x6c, whose bitfield word at +0x24 = scrollbar +0x2a0 stores 4-bit m_nFlipStyle in bits 2..5). CGuiDrawable virtual slots: +0x04 SetExtent(const CGuiExtent&), +0x0c Draw(float). Related siblings: GetTopArrowOn (0x0051fc40), GetBottomArrowOn (0x0051fc60), SetExtent (0x0051f960), SetMaxValue (0x0051fde0).
 * 
 * Edge Cases & Orientation: Vertical orientation (m_extent.m_nHeight > m_extent.m_nWidth) positions the start arrow at m_nTop (flip 0) and end arrow at GetBottom() - arrowExtent.m_nHeight (flip 4, vertical flip); horizontal orientation positions them at m_nLeft (flip 0) and GetRight() - arrowExtent.m_nWidth (flip 8, horizontal flip).
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR-, modeling m_arrowImage as CGuiImage containing embedded CGuiImageParams m_params at +0x6c and invoking inline `m_arrowImage.m_params.SetFlipStyle(0/4/8)` keeps the bitfield clear `and DWORD PTR [esi+0x2a0], 0xffffffc3` ahead of the vptr load `mov eax, [esi+0x210]` (L60) without prematurely hoisting `lea edi, [esi+0x210]` above `lea ecx, [esp+0x10]` (L63), matching all 110/110 instructions 100%.
 */

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    int GetRight() const { return m_nLeft + m_nWidth; }
    int GetBottom() const { return m_nTop + m_nHeight; }
};

class CGuiImageParams {
public:
    unsigned char m_pad00[0x24];
    unsigned int m_bUnused0 : 1;
    unsigned int m_nDrawStyle : 1;
    unsigned int m_nFlipStyle : 4;
    unsigned int m_nAlignment : 6;
    void* m_pImageObject;

    void SetFlipStyle(int nFlipStyle) {
        m_nFlipStyle = nFlipStyle;
    }
};

class CGuiDrawable {
public:
    virtual void VFunc00();
    virtual void SetExtent(const CGuiExtent& extent);
    virtual void VFunc08();
    virtual void Draw(float fAlpha);

    CGuiExtent m_extent;
};

class CGuiBorder : public CGuiDrawable {
public:
    unsigned char m_pad14[0xb0];
};

class CGuiImage : public CGuiDrawable {
public:
    unsigned char m_pad14[0x58];
    CGuiImageParams m_params;
};

class CGuiScrollBar {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void DrawBase(float fAlpha);

    CGuiExtent m_extent;
    unsigned char m_pad14[0x84];
    int m_nMaxValue;
    unsigned char m_pad9c[0x08];
    int m_nCurValue;
    unsigned char m_pada8[0x08];
    unsigned int m_nScrollStyle : 1;
    CGuiBorder m_trackBorder;
    CGuiImage m_thumbImage;
    CGuiImage m_arrowImage;

    void Draw(float fAlpha);
};

void CGuiScrollBar::Draw(float fAlpha) {
    DrawBase(fAlpha);

    int bDrawTopArrow = 0;
    int bDrawBottomArrow = 0;

    switch (m_nScrollStyle) {
    case 0:
        m_trackBorder.Draw(fAlpha);
        m_thumbImage.Draw(fAlpha);
        bDrawTopArrow = 1;
        bDrawBottomArrow = 1;
        break;
    case 1:
        bDrawTopArrow = (m_nMaxValue > 0 && m_nCurValue >= 1);
        bDrawBottomArrow = (m_nMaxValue > 0 && m_nCurValue < m_nMaxValue);
        break;
    }

    CGuiExtent arrowExtent = m_arrowImage.m_extent;

    if (bDrawTopArrow) {
        if (m_extent.m_nHeight > m_extent.m_nWidth) {
            arrowExtent.m_nTop = m_extent.m_nTop;
        } else {
            arrowExtent.m_nLeft = m_extent.m_nLeft;
        }
        m_arrowImage.m_params.SetFlipStyle(0);
        m_arrowImage.SetExtent(arrowExtent);
        m_arrowImage.Draw(fAlpha);
    }

    if (bDrawBottomArrow) {
        if (m_extent.m_nHeight > m_extent.m_nWidth) {
            arrowExtent.m_nTop = m_extent.GetBottom() - arrowExtent.m_nHeight;
            m_arrowImage.m_params.SetFlipStyle(4);
        } else {
            arrowExtent.m_nLeft = m_extent.GetRight() - arrowExtent.m_nWidth;
            m_arrowImage.m_params.SetFlipStyle(8);
        }
        m_arrowImage.SetExtent(arrowExtent);
        m_arrowImage.Draw(fAlpha);
    }
}
