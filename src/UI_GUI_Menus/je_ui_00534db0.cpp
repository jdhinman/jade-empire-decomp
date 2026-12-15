// Function: je_ui_00534db0
// Address:  0x00534db0 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:18:37.637Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534db0
/*
 * Notes:
 * CPanelAmulet2::UpdateDescription(int32_t nStrRef) (VA 0x00534db0, 324 bytes) updates the scrollable description pane on the Jade Empire Amulet/Techniques UI panel (cpanelamulet2.cpp, called from 0x00535550 when the selected gem or slot changes).
 * 
 * It caches pointers to two embedded controls on the panel: the description label at offset 0x0810 (CGuiLabel, size 0x1f0) and its enclosing scroll list at offset 0x0a00 (CGuiScrollList). If nStrRef is non-zero, it calls CGuiTextContent::SetStrRef (0x005292f0) on the label's text subobject at label+0x1b8; otherwise it constructs a named 12-byte local string sEmpty("") via 0x006534b0, passes it to SetString (0x00529280), and destroys it via 0x005a1a50 under an SEH frame.
 * 
 * Next, it clears the scroll list (0x00522230), copies the label's 16-byte CGuiRect (label+0x004), recomputes rect.m_nHeight via MeasureHeight(-1) (0x005277c0) on label+0x15c with fallback to GetDefaultLineHeight() (0x00527800) when height < 1, and applies the new extent through virtual slot 1 (SetExtent). It re-adds the label to the scroll list via AddControl(&pLabel, 1, 0, 0, 0, 1) (0x00523dd0, reusing the dead nStrRef stack slot for the const-reference temporary), scrolls to it (0x00523b90), and updates the scrollbar-visible bitfield (bit 15 / 0x8000 at list+0x514) to true iff contentHeight (list+0x50c) + paddingHeight (uint8_t at list+0x518) > visibleHeight (list+0x4ec), itemCount (list+0x4f0) > 0, and hideScrollBar (bit 7 / 0x80 at list+0x514) is clear.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CGuiExoString(const char* szText);
    ~CGuiExoString();
};

class CGuiTextFormatter {
public:
    int32_t MeasureHeight(int32_t nMaxWidth);
    int32_t GetDefaultLineHeight();
};

class CGuiTextContent {
public:
    void SetStrRef(int32_t nStrRef);
    void SetString(const CGuiExoString& sText);
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    virtual void SetExtent(CGuiRect* pRect);

    CGuiRect m_rect; // 0x004
};

class CGuiLabel : public CGuiControl {
public:
    uint8_t m_pad014[0x148];       // 0x014 .. 0x15c
    CGuiTextFormatter m_formatter; // 0x15c
    uint8_t m_pad15d[0x5b];        // 0x15d .. 0x1b8
    CGuiTextContent m_content;     // 0x1b8
    uint8_t m_pad1b9[0x37];        // 0x1b9 .. 0x1f0
};

class CGuiScrollList {
public:
    uint8_t m_pad000[0x4ec];       // 0x000 .. 0x4ec
    int32_t m_nVisibleHeight;      // 0x4ec
    int32_t m_nItemCount;          // 0x4f0
    uint8_t m_pad4f4[0x18];        // 0x4f4 .. 0x50c
    int32_t m_nContentHeight;      // 0x50c
    uint32_t m_nField510;          // 0x510
    uint32_t m_nFlagsLow : 7;      // 0x514 bits 0..6
    uint32_t m_bHideScrollBar : 1; // 0x514 bit 7 (0x80)
    uint32_t m_nFlagsMid : 7;      // 0x514 bits 8..14
    uint32_t m_bShowScrollBar : 1; // 0x514 bit 15 (0x8000)
    uint32_t m_nFlagsHigh : 16;    // 0x514 bits 16..31
    uint8_t m_nPaddingHeight;      // 0x518

    void ClearItems();
    void AddControl(CGuiControl* const& pControl, int32_t nArg1, int32_t nArg2, int32_t nArg3, int32_t nArg4, int32_t nArg5);
    void ScrollToControl(CGuiControl* pControl, int32_t nOffset);
};

class CPanelAmulet2 {
public:
    uint8_t m_pad000[0x810];          // 0x000 .. 0x810
    CGuiLabel m_lblDescription;       // 0x810 .. 0xa00
    CGuiScrollList m_listDescription; // 0xa00

    void UpdateDescription(int32_t nStrRef);
};

void CPanelAmulet2::UpdateDescription(int32_t nStrRef) {
    CGuiScrollList* pList = &m_listDescription;
    CGuiLabel* pLabel = &m_lblDescription;

    if (nStrRef) {
        pLabel->m_content.SetStrRef(nStrRef);
    } else {
        CGuiExoString sEmpty("");
        pLabel->m_content.SetString(sEmpty);
    }

    pList->ClearItems();

    CGuiRect rect = pLabel->m_rect;
    rect.m_nHeight = pLabel->m_formatter.MeasureHeight(-1);
    if (rect.m_nHeight < 1) {
        rect.m_nHeight = pLabel->m_formatter.GetDefaultLineHeight();
    }

    pLabel->SetExtent(&rect);
    pList->AddControl(pLabel, 1, 0, 0, 0, 1);
    pList->ScrollToControl(pLabel, 0);

    pList->m_bShowScrollBar =
        (pList->m_nContentHeight + pList->m_nPaddingHeight > pList->m_nVisibleHeight) &&
        (pList->m_nItemCount > 0) &&
        !pList->m_bHideScrollBar;
}
