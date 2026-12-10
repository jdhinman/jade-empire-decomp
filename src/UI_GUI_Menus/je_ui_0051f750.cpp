// Function: je_ui_0051f750
// Address:  0x0051f750 (350 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:52:58.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f750
/*
 * Notes:
 * CGuiProgressBar::SetExtent (UI_GUI_Menus.cpp, 0x0051f750, 350 bytes) updates a GUI progress bar's bounding rectangle, recomputes the scaled inner fill extent from the current-to-maximum value ratio, and either applies it immediately or starts a smooth extent tween.
 * 
 * Parameters (thiscall, ret 0x8):
 * - pExtent (const SGuiExtent*): New 16-byte outer bounding rectangle (left, top, width, height) copied into m_rcExtent (+0x04).
 * - fDuration (float): Animation duration in seconds; 0.0f applies immediately, non-zero tweens m_cFill.m_rcExtent toward the computed fill rect.
 * 
 * Key struct fields (CGuiProgressBar):
 * - m_rcExtent (+0x04): Outer SGuiExtent (left +0x04, top +0x08, width +0x0C, height +0x10).
 * - m_nMaxValue (+0x98), m_nCurrentValue (+0x9C): Progress bar range and current value.
 * - m_nFlags (+0xA0): Bit 0 selects fill anchor direction (when clear, vertical bars anchor to bottom and horizontal bars anchor to right by shifting top/left by full - scaled).
 * - m_cFrame (+0xA4): CGuiBorderElement whose virtual SetExtent (+0x04) and GetInnerExtent() compute the interior fill area.
 * - m_cFill (+0x168): CGuiFillElement holding the fill rectangle at +0x16C and virtual SetExtent (+0x04).
 * - m_cTween (+0x17C): CGuiExtentTween animator started with StartTween(&m_cFill.m_rcExtent, &rcInner, fDuration, 0, 1).
 * 
 * Algorithm and side effects:
 * 1. Copies *pExtent into m_rcExtent, zero-initializes local rcInner, updates m_cFrame via virtual SetExtent, and retrieves rcInner from m_cFrame.GetInnerExtent().
 * 2. If m_nMaxValue > 0, computes fRatio = (float)m_nCurrentValue / (float)m_nMaxValue. For vertical bars (height > width), truncates fRatio * rcInner.m_nHeight to int, optionally shifts m_nTop by the remainder when (m_nFlags & 1) == 0, and updates m_nHeight. For horizontal bars, performs the analogous scaling on m_nWidth and m_nLeft.
 * 3. If fDuration == 0.0f, invokes m_cFill.SetExtent(&rcInner); otherwise calls m_cTween.StartTween(&m_cFill.m_rcExtent, &rcInner, fDuration, 0, 1).
 * 
 * Compiler codegen notes:
 * Plain (int) truncation of the scaled float product compiles under MSVC 7.1 /G7 to the inline fnstcw / or ah, 0xc / fldcw / fistp / fldcw sequence in both vertical and horizontal branches, matching the 0x24-byte stack frame.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    SGuiExtent() { m_nLeft = m_nTop = m_nWidth = m_nHeight = 0; }
};

class CGuiBorderElement {
public:
    virtual void Unused00();
    virtual void SetExtent(const SGuiExtent* pExtent); // +0x04

    SGuiExtent m_rcExtent; // +0x04
    uint32_t m_pad14[(0xC4 - 0x14) / 4];

    SGuiExtent GetInnerExtent();
};

class CGuiFillElement {
public:
    virtual void Unused00();
    virtual void SetExtent(const SGuiExtent* pExtent); // +0x04

    SGuiExtent m_rcExtent; // +0x04 (at +0x16C in CGuiProgressBar)
};

class CGuiExtentTween {
public:
    void StartTween(SGuiExtent* pTarget, const SGuiExtent* pDest, float fDuration, int nDelay, int nMode);
};

class CGuiProgressBar {
public:
    uint32_t m_pad00;
    SGuiExtent m_rcExtent;          // +0x04 .. +0x14
    uint32_t m_pad14[(0x98 - 0x14) / 4];
    int m_nMaxValue;                // +0x98
    int m_nCurrentValue;            // +0x9C
    uint8_t m_nFlags;               // +0xA0
    uint8_t m_padA1[3];
    CGuiBorderElement m_cFrame;     // +0xA4 .. +0x168
    CGuiFillElement m_cFill;        // +0x168 .. +0x17C
    CGuiExtentTween m_cTween;       // +0x17C

    void SetExtent(const SGuiExtent* pExtent, float fDuration);
};

void CGuiProgressBar::SetExtent(const SGuiExtent* pExtent, float fDuration)
{
    m_rcExtent = *pExtent;
    SGuiExtent rcInner;
    m_cFrame.SetExtent(&m_rcExtent);
    rcInner = m_cFrame.GetInnerExtent();

    if (m_nMaxValue > 0) {
        if (m_rcExtent.m_nHeight > m_rcExtent.m_nWidth) {
            int nScaled = (int)(((float)m_nCurrentValue / (float)m_nMaxValue) * rcInner.m_nHeight);
            if ((m_nFlags & 1) == 0) {
                rcInner.m_nTop += rcInner.m_nHeight - nScaled;
            }
            rcInner.m_nHeight = nScaled;
        } else {
            int nScaled = (int)(((float)m_nCurrentValue / (float)m_nMaxValue) * rcInner.m_nWidth);
            if ((m_nFlags & 1) == 0) {
                rcInner.m_nLeft += rcInner.m_nWidth - nScaled;
            }
            rcInner.m_nWidth = nScaled;
        }
    }

    if (fDuration == 0.0f) {
        m_cFill.SetExtent(&rcInner);
    } else {
        m_cTween.StartTween(&m_cFill.m_rcExtent, &rcInner, fDuration, 0, 1);
    }
}
