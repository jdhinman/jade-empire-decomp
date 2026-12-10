// Function: je_ui_0051f420
// Address:  0x0051f420 (326 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:58:05.699Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f420
/*
 * Notes:
 * CGuiScrollBar::SetExtent (0x0051f420, 326 bytes) updates a scrollbar control's bounding rectangle, propagates the extent to its arrow/track subwidgets, and recalculates the scrollbar thumb size and position along whichever axis (vertical or horizontal) is longer.
 * 
 * Parameters:
 * - this (ecx): CGuiScrollBar* containing SGuiExtent m_rcExtent (+0x04..+0x13: left, top, width, height), int32_t m_nMaxValue (+0xA8), int32_t m_nCurrentValue (+0xAC), and embedded CGuiWidget children m_btnUp (+0xBC), m_btnDown (+0x180), and m_thumb (+0x244).
 * - rcExtent (const SGuiExtent&): new outer bounding rectangle.
 * 
 * Algorithm and side effects:
 * 1. Copies rcExtent into m_rcExtent and calls virtual SetExtent (vtable +0x04) on m_btnUp and m_btnDown.
 * 2. Fetches m_thumb's current extent via CGuiWidget::GetExtent (0x005273c0).
 * 3. When m_nMaxValue > 0:
 *    - Vertical (height > width): aligns thumb width and left to m_rcExtent; if track height > thumb height, positions thumb top proportionally at ((height - thumbHeight) * m_nCurrentValue) / m_nMaxValue + m_rcExtent.m_nTop, else sets top = 0 and thumbHeight = height.
 *    - Horizontal (height <= width): aligns thumb height and top to m_rcExtent; if track width > thumb width, positions thumb left at ((width - thumbWidth) * m_nCurrentValue) / m_nMaxValue + m_rcExtent.m_nLeft, else sets left = 0 and thumbWidth = width.
 * 4. When m_nMaxValue <= 0: clamps the thumb's major dimension to the track dimension, matches the minor dimension, and pins thumb (left, top) to m_rcExtent (left, top).
 * 5. Applies the updated extent via m_thumb.SetExtent(rcThumb).
 * 
 * Codegen notes: Initializing SGuiExtent fields in reverse order (height..left) matches the exact zeroing sequence, and assigning m_nLeft before m_nTop lets MSVC 7.1 tail-merge the horizontal thumb-left store into the shared epilogue.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;

    SGuiExtent() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

class CGuiWidget {
public:
    uint8_t m_pad04[0xC0];

    virtual void VFunc00();
    virtual void SetExtent(const SGuiExtent& rcExtent);

    SGuiExtent GetExtent();
};

class CGuiScrollBar {
public:
    uint8_t m_pad00[0x04];
    SGuiExtent m_rcExtent;
    uint8_t m_pad14[0x94];
    int32_t m_nMaxValue;
    int32_t m_nCurrentValue;
    uint8_t m_padB0[0x0C];
    CGuiWidget m_btnUp;
    CGuiWidget m_btnDown;
    CGuiWidget m_thumb;

    void SetExtent(const SGuiExtent& rcExtent);
};

void CGuiScrollBar::SetExtent(const SGuiExtent& rcExtent) {
    SGuiExtent rcThumb;

    m_rcExtent = rcExtent;
    m_btnUp.SetExtent(m_rcExtent);
    m_btnDown.SetExtent(m_rcExtent);

    rcThumb = m_thumb.GetExtent();

    if (m_nMaxValue > 0) {
        if (m_rcExtent.m_nHeight > m_rcExtent.m_nWidth) {
            rcThumb.m_nWidth = m_rcExtent.m_nWidth;
            rcThumb.m_nLeft = m_rcExtent.m_nLeft;
            if (m_rcExtent.m_nHeight > rcThumb.m_nHeight) {
                rcThumb.m_nTop = ((m_rcExtent.m_nHeight - rcThumb.m_nHeight) * m_nCurrentValue) / m_nMaxValue + m_rcExtent.m_nTop;
            } else {
                rcThumb.m_nTop = 0;
                rcThumb.m_nHeight = m_rcExtent.m_nHeight;
            }
        } else {
            rcThumb.m_nHeight = m_rcExtent.m_nHeight;
            rcThumb.m_nTop = m_rcExtent.m_nTop;
            if (m_rcExtent.m_nWidth > rcThumb.m_nWidth) {
                rcThumb.m_nLeft = ((m_rcExtent.m_nWidth - rcThumb.m_nWidth) * m_nCurrentValue) / m_nMaxValue + m_rcExtent.m_nLeft;
            } else {
                rcThumb.m_nLeft = 0;
                rcThumb.m_nWidth = m_rcExtent.m_nWidth;
            }
        }
    } else {
        if (m_rcExtent.m_nHeight > m_rcExtent.m_nWidth) {
            rcThumb.m_nWidth = m_rcExtent.m_nWidth;
            if (rcThumb.m_nHeight >= m_rcExtent.m_nHeight) {
                rcThumb.m_nHeight = m_rcExtent.m_nHeight;
            }
        } else {
            rcThumb.m_nHeight = m_rcExtent.m_nHeight;
            if (rcThumb.m_nWidth >= m_rcExtent.m_nWidth) {
                rcThumb.m_nWidth = m_rcExtent.m_nWidth;
            }
        }
        rcThumb.m_nLeft = m_rcExtent.m_nLeft;
        rcThumb.m_nTop = m_rcExtent.m_nTop;
    }

    m_thumb.SetExtent(rcThumb);
}
