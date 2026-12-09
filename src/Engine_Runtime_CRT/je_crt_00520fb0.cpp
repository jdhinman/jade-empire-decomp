// Function: je_crt_00520fb0
// Address:  0x00520fb0 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:08:09.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520fb0
/*
 * Notes:
 * CGuiListBox::InitializeScrollbar positions and initializes the embedded vertical scrollbar (m_ScrollBar at +0x238) along either the left or right edge of the list box, synchronizes its item range, and recalculates the list box extent. Key offsets on CGuiListBox are m_Extent (+0x04, 16-byte SGuiRect), m_ScrollBar (+0x238), m_nItemCount (+0x4f0), and the 1-bit bitfield m_bLeftScrollbar at bit 3 of +0x514.
 * 
 * It stores bLeftSide into m_bLeftScrollbar. If pBarRect->m_nWidth exceeds m_Extent.m_nWidth, it logs a warning via g_pExoBase->m_pDebug->LogError(0xb21, ".\\cguicontrol.cpp", "CGuiListBox::InitializeScrollbar - the scroll bar really can't be wider than the list box") and clamps pBarRect->m_nWidth to m_Extent.m_nWidth. It aligns pBarRect's top and height with m_Extent and sets pBarRect->m_nLeft to m_Extent.m_nLeft (left side) or m_Extent.m_nLeft - pBarRect->m_nWidth + m_Extent.m_nWidth (right side). It then invokes m_ScrollBar.Initialize(pBarRect, nArg2, nArg3, nArg4) (virtual slot 28 at +0x70), calls inline m_ScrollBar.SetMaxRange(m_nItemCount) (clearing bit 1 of +0xb0 and refreshing scrollbar extent if range changed and non-negative), and finishes by calling virtual SetExtent(&m_Extent).
 */

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CExoDebug {
public:
    void LogError(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGuiScrollBar {
public:
    virtual void V0();
    virtual void SetExtent(const SGuiRect* pRect);
    virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27();
    virtual void Initialize(SGuiRect* pRect, int nArg2, int nArg3, int nArg4);

    SGuiRect m_Extent;
    unsigned char m_pad14[0x84];
    int m_nMaxRange;
    unsigned char m_pad9c[0x14];
    unsigned int m_nFlags;

    void SetMaxRange(int nCount) {
        if (m_nMaxRange != nCount && nCount >= 0) {
            m_nFlags &= ~2u;
            m_nMaxRange = nCount;
            SetExtent(&m_Extent);
        }
    }
};

class CGuiListBox {
public:
    virtual void V0();
    virtual void SetExtent(const SGuiRect* pRect);

    SGuiRect m_Extent;
    unsigned char m_pad14[0x224];
    CGuiScrollBar m_ScrollBar;
    unsigned char m_pad2ec[0x204];
    int m_nItemCount;
    unsigned char m_pad4f4[0x20];
    unsigned int m_nPadBits : 3;
    unsigned int m_bLeftScrollbar : 1;

    void InitializeScrollbar(SGuiRect* pBarRect, int nArg2, int nArg3, int nArg4, int bLeftSide);
};

void CGuiListBox::InitializeScrollbar(SGuiRect* pBarRect, int nArg2, int nArg3, int nArg4, int bLeftSide) {
    m_bLeftScrollbar = bLeftSide;

    if (pBarRect->m_nWidth > m_Extent.m_nWidth) {
        g_pExoBase->m_pDebug->LogError(0xb21, ".\\cguicontrol.cpp", "CGuiListBox::InitializeScrollbar - the scroll bar really can't be wider than the list box");
        pBarRect->m_nWidth = m_Extent.m_nWidth;
    }

    pBarRect->m_nTop = m_Extent.m_nTop;
    pBarRect->m_nHeight = m_Extent.m_nHeight;

    if (m_bLeftScrollbar) {
        pBarRect->m_nLeft = m_Extent.m_nLeft;
    } else {
        pBarRect->m_nLeft = m_Extent.m_nLeft - pBarRect->m_nWidth + m_Extent.m_nWidth;
    }

    m_ScrollBar.Initialize(pBarRect, nArg2, nArg3, nArg4);

    m_ScrollBar.SetMaxRange(m_nItemCount);

    SetExtent(&m_Extent);
}
