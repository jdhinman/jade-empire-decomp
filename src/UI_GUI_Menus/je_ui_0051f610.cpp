// Function: je_ui_0051f610
// Address:  0x0051f610 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:55:44.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f610
/*
 * Notes:
 * GUI scroll bar hit test, thiscall with one stack argument, ret 4. It converts a screen coordinate into a scroll value. It copies the track rectangle (this+0x4: left, top, width, height) and the thumb rectangle (this+0x248). When the track is taller than it is wide it works on top and height, otherwise on left and width. The coordinate is made relative to the track start. Result: 0 when the relative coordinate is zero or negative, or when the thumb is at least as long as the track; the maximum value at this+0xa8 when the coordinate is at or beyond track length minus thumb length; otherwise max * offset / (track length - thumb length) with signed integer division. Names are descriptive guesses. Compiler quirk: modifying the parameter in place rather than introducing a local decides where the coordinate load and the orientation compare are scheduled.
 */

#include "je_common.h"

struct SGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiScrollBar {
public:
    virtual ~CGuiScrollBar();

    int32_t GetValueFromCoord(int32_t nCoord);

    SGuiRect m_rcExtent;
    uint8_t m_pad14[0x94];
    int32_t m_nMaxValue;
    uint8_t m_padAC[0x19C];
    SGuiRect m_rcThumb;
};

int32_t CGuiScrollBar::GetValueFromCoord(int32_t nCoord) {
    SGuiRect rcTrack = m_rcExtent;
    SGuiRect rcThumb = m_rcThumb;

    if (m_rcExtent.m_nHeight > m_rcExtent.m_nWidth) {
        nCoord -= rcTrack.m_nTop;
        if (nCoord > 0 && rcThumb.m_nHeight < rcTrack.m_nHeight) {
            if (nCoord < rcTrack.m_nHeight - rcThumb.m_nHeight) {
                return m_nMaxValue * nCoord / (rcTrack.m_nHeight - rcThumb.m_nHeight);
            }
            return m_nMaxValue;
        }
    } else {
        nCoord -= rcTrack.m_nLeft;
        if (nCoord > 0 && rcThumb.m_nWidth < rcTrack.m_nWidth) {
            if (nCoord < rcTrack.m_nWidth - rcThumb.m_nWidth) {
                return m_nMaxValue * nCoord / (rcTrack.m_nWidth - rcThumb.m_nWidth);
            }
            return m_nMaxValue;
        }
    }
    return 0;
}
