// Function: je_ui_0051f960
// Address:  0x0051f960 (731 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:52:36.883Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f960
/*
 * Notes:
 * CGuiScrollBar::SetExtent(const CGuiExtent& extent) updates the bounding rectangle and recomputes child widget geometry for a scrollbar UI control in the Aurora GUI subsystem.
 * 
 * Key class layout (CGuiScrollBar):
 * - +0x04: CGuiExtent m_extent (m_nLeft, m_nTop, m_nWidth, m_nHeight)
 * - +0x98: int m_nMaxValue (maximum scroll range)
 * - +0x9c: int m_nCurValue (current scroll position)
 * - +0xa0: int m_nPageSize (visible page size for proportional thumb sizing)
 * - +0xb4: CGuiWidget m_trackWidget (scrollbar track)
 * - +0x178: CGuiWidget m_thumbWidget (draggable thumb)
 * - +0x210: CGuiWidget m_arrowWidget (directional end arrow button)
 * 
 * Algorithm & side effects:
 * Copies the incoming extent into m_extent, updates the GUI frame timer, and queries m_arrowWidget.GetPreferredExtent(). Clamps arrowExtent.m_nHeight against extent.m_nWidth. Orientation is determined by m_extent.m_nHeight > m_extent.m_nWidth (vertical vs horizontal):
 * - Vertical: caps arrow height to half the scrollbar height, horizontally centers or clamps arrow width, applies arrowExtent, and centers a track whose width is m_nWidth/5 + m_nWidth/3 (8/15ths) spanning between top and bottom arrows.
 * - Horizontal: caps arrow width to half the scrollbar width, vertically centers or clamps arrow height, applies arrowExtent, and spans the track horizontally between left and right arrows.
 * 
 * After applying trackExtent and querying m_trackWidget.GetInnerExtent(), computes proportional thumb length as (int)(((float)m_nPageSize / (m_nPageSize + m_nMaxValue)) * innerLength) and positions the thumb along the travel range using m_nCurValue / m_nMaxValue (falling back to full inner track dimensions when m_nMaxValue <= 0 vertically or == 0 horizontally). Finally applies thumbExtent via m_thumbWidget.SetExtent().
 * 
 * Compiler notes:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy /G7). The CGuiExtent default constructor zeroes fields right-to-left via chained assignment, integer divisions by 5 and 3 lower to 0x66666667 / 0x55555556 magic multiplies, and float-to-int truncation emits inline fnstcw/fldcw/fistp/fldcw sequences.
 */

#include "je_common.h"

extern "C" void __cdecl UpdateGuiFrameTimer();

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiExtent() {
        m_nLeft = m_nTop = m_nWidth = m_nHeight = 0;
    }
};

struct CGuiWidget {
    virtual void VFunc000();
    virtual void SetExtent(const CGuiExtent& extent);

    CGuiExtent GetPreferredExtent();
    CGuiExtent GetInnerExtent();
};

struct CGuiScrollBar {
    virtual void VFunc000();
    virtual void SetExtent(const CGuiExtent& extent);

    CGuiExtent m_extent;          // +0x04
    unsigned char m_pad14[0x84];
    int m_nMaxValue;              // +0x98
    int m_nCurValue;              // +0x9c
    int m_nPageSize;              // +0xa0
    unsigned char m_padA4[0x10];
    CGuiWidget m_trackWidget;     // +0xb4
    unsigned char m_padB8[0xc0];
    CGuiWidget m_thumbWidget;     // +0x178
    unsigned char m_pad17C[0x94];
    CGuiWidget m_arrowWidget;     // +0x210
};

void CGuiScrollBar::SetExtent(const CGuiExtent& extent) {
    m_extent = extent;
    UpdateGuiFrameTimer();

    CGuiExtent arrowExtent = m_arrowWidget.GetPreferredExtent();
    CGuiExtent trackExtent;
    CGuiExtent thumbExtent;

    int nArrowHeight = (arrowExtent.m_nHeight < extent.m_nWidth) ? arrowExtent.m_nHeight : extent.m_nWidth;
    arrowExtent.m_nHeight = nArrowHeight;

    if (m_extent.m_nHeight > m_extent.m_nWidth) {
        if (arrowExtent.m_nHeight * 2 > m_extent.m_nHeight) {
            arrowExtent.m_nHeight = m_extent.m_nHeight / 2;
        }
        if (arrowExtent.m_nWidth < m_extent.m_nWidth) {
            arrowExtent.m_nLeft = m_extent.m_nLeft + (m_extent.m_nWidth - arrowExtent.m_nWidth) / 2;
        } else {
            arrowExtent.m_nLeft = m_extent.m_nLeft;
            arrowExtent.m_nWidth = m_extent.m_nWidth;
        }
        m_arrowWidget.SetExtent(arrowExtent);

        trackExtent.m_nTop = m_extent.m_nTop + arrowExtent.m_nHeight;
        trackExtent.m_nHeight = m_extent.m_nHeight - arrowExtent.m_nHeight * 2;
        trackExtent.m_nWidth = m_extent.m_nWidth / 5 + m_extent.m_nWidth / 3;
        trackExtent.m_nLeft = m_extent.m_nLeft + m_extent.m_nWidth / 2 - trackExtent.m_nWidth / 2;
    } else {
        if (arrowExtent.m_nWidth * 2 > m_extent.m_nWidth) {
            arrowExtent.m_nWidth = m_extent.m_nWidth / 2;
        }
        if (arrowExtent.m_nHeight < m_extent.m_nHeight) {
            arrowExtent.m_nTop = m_extent.m_nTop + (m_extent.m_nHeight - arrowExtent.m_nHeight) / 2;
        } else {
            arrowExtent.m_nTop = m_extent.m_nTop;
            arrowExtent.m_nHeight = m_extent.m_nHeight;
        }
        m_arrowWidget.SetExtent(arrowExtent);

        trackExtent.m_nLeft = m_extent.m_nLeft + arrowExtent.m_nWidth;
        trackExtent.m_nTop = m_extent.m_nTop;
        trackExtent.m_nWidth = m_extent.m_nWidth - arrowExtent.m_nWidth * 2;
        trackExtent.m_nHeight = m_extent.m_nHeight;
    }

    m_trackWidget.SetExtent(trackExtent);
    CGuiExtent trackInner = m_trackWidget.GetInnerExtent();

    if (m_extent.m_nHeight > m_extent.m_nWidth) {
        thumbExtent.m_nWidth = trackInner.m_nWidth;
        thumbExtent.m_nLeft = trackInner.m_nLeft;
        if (m_nMaxValue > 0) {
            thumbExtent.m_nHeight = (int)(((float)m_nPageSize / (m_nPageSize + m_nMaxValue)) * trackInner.m_nHeight);
            thumbExtent.m_nTop = trackInner.m_nTop + ((trackInner.m_nHeight - thumbExtent.m_nHeight) * m_nCurValue) / m_nMaxValue;
        } else {
            thumbExtent.m_nHeight = trackInner.m_nHeight;
            thumbExtent.m_nTop = trackInner.m_nTop;
        }
    } else {
        thumbExtent.m_nHeight = trackInner.m_nHeight;
        thumbExtent.m_nTop = trackInner.m_nTop;
        if (m_nMaxValue != 0) {
            thumbExtent.m_nWidth = (int)(((float)m_nPageSize / (m_nPageSize + m_nMaxValue)) * trackInner.m_nWidth);
            thumbExtent.m_nLeft = trackInner.m_nLeft + ((trackInner.m_nWidth - thumbExtent.m_nWidth) * m_nCurValue) / m_nMaxValue;
        } else {
            thumbExtent.m_nWidth = trackInner.m_nWidth;
            thumbExtent.m_nLeft = trackInner.m_nLeft;
        }
    }

    m_thumbWidget.SetExtent(thumbExtent);
}
