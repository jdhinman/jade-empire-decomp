// Function: je_crt_00523940
// Address:  0x00523940 (245 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:51:35.921Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00523940
/*
 * Notes:
 * CGuiListBox::SetExtent (VA 0x00523940, Engine_Runtime_CRT.cpp) updates the bounding rectangle of a scrollable GUI list box, resizing its client frame around the scrollbar, recalculating the inner item area, refreshing item layout, and centering a 32x32 scroll indicator control.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiListBox instance; +0x004 CGuiRect m_rcExtent, +0x0B0 CGuiFrame m_frameControl (size 0xC4), +0x174 CGuiControl m_indicatorControl (size 0xC4), +0x238 CGuiScrollBar m_scrollBar (+0x23C x, +0x244 w), +0x4E0 CGuiRect m_rcInnerArea, +0x514 uint32_t m_nListFlags (bit 0x08 = left-aligned scrollbar, bit 0x04 = dirty/needs update).
 * - pRect ([esp+4]): const CGuiRect* new outer bounding rectangle (x, y, w, h; ret 0x4).
 * 
 * Algorithm & Side Effects:
 * 1. Copies *pRect into m_rcExtent and creates a local rcClient copy; if m_nListFlags & 0x08, shifts rcClient.x right by nScrollWidth = m_scrollBar.m_rcExtent.w, then subtracts nScrollWidth from rcClient.w.
 * 2. Applies rcClient to m_frameControl via virtual SetExtent (vtable +0x04) and copies m_frameControl.GetClientRect() (0x00526d20, 16-byte hidden sret) into m_rcInnerArea.
 * 3. Calls UpdateScrollBarWidth(nScrollWidth, 0) (0x005202d0), sets bit 0x04 on m_nListFlags, and invokes RefreshItemLayout (0x00522610).
 * 4. Computes a 32x32 indicator rectangle centered horizontally on the scrollbar (m_scrollBar.m_rcExtent.x + (nScrollWidth >> 1) - 16) and vertically on rcClient (rcClient.y + (rcClient.h >> 1) - 16), applying it to m_indicatorControl via virtual SetExtent.
 * 
 * Compiler Codegen Notes:
 * Accessing m_frameControl and m_indicatorControl via base pointers prevents devirtualization and yields a 77/77 exact first-try match with sub esp, 0x30 (three 16-byte CGuiRect slots).
 */

#include "je_common.h"

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

class CGuiControl {
public:
    virtual void V00();
    virtual void SetExtent(const CGuiRect* pRect);

    CGuiRect m_rcExtent;
    uint8_t m_pad14[0xB0];
};

class CGuiFrame : public CGuiControl {
public:
    CGuiRect GetClientRect();
};

class CGuiScrollBar {
public:
    uint32_t m_nVtbl;
    CGuiRect m_rcExtent;
};

class CGuiListBox {
public:
    uint32_t m_nVtbl;
    CGuiRect m_rcExtent;
    uint8_t m_pad14[0x9C];
    CGuiFrame m_frameControl;
    CGuiControl m_indicatorControl;
    CGuiScrollBar m_scrollBar;
    uint8_t m_pad24C[0x294];
    CGuiRect m_rcInnerArea;
    uint8_t m_pad4F0[0x24];
    uint32_t m_nListFlags;

    void UpdateScrollBarWidth(int32_t nWidth, int32_t bFlag);
    void RefreshItemLayout();
    void SetExtent(const CGuiRect* pRect);
};

void CGuiListBox::SetExtent(const CGuiRect* pRect) {
    m_rcExtent = *pRect;
    int32_t nScrollWidth = m_scrollBar.m_rcExtent.w;

    CGuiRect rcClient = *pRect;
    if (m_nListFlags & 8) {
        rcClient.x += nScrollWidth;
    }
    rcClient.w -= nScrollWidth;

    CGuiFrame* pFrame = &m_frameControl;
    pFrame->SetExtent(&rcClient);
    m_rcInnerArea = pFrame->GetClientRect();

    UpdateScrollBarWidth(nScrollWidth, 0);
    m_nListFlags |= 4;
    RefreshItemLayout();

    CGuiRect rcIndicator;
    rcIndicator.x = m_scrollBar.m_rcExtent.x + (nScrollWidth >> 1) - 16;
    rcIndicator.y = rcClient.y + (rcClient.h >> 1) - 16;
    rcIndicator.w = 32;
    rcIndicator.h = 32;

    CGuiControl* pIndicator = &m_indicatorControl;
    pIndicator->SetExtent(&rcIndicator);
}
