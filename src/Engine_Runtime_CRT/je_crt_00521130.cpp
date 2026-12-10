// Function: je_crt_00521130
// Address:  0x00521130 (1701 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:01:27.137Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521130
/*
 * Notes:
 * CGuiListBox::UpdateLayout (VA 0x00521130, 1,701 bytes, Engine_Runtime_CRT / Aurora GUI) recomputes item heights, scroll bounds, anchor row positions, and scrollbar visibility for a scrollable list box control.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CGuiListBox* derived from CGuiControl (m_Rect at +0x04..+0x13, m_nFlags at +0x38).
 * - `+0xac` (m_bFlagAC): suppresses automatic top-row advancement when non-zero.
 * - `+0x238` (m_ScrollBar): embedded CGuiScrollBar with m_nMaxValue (+0x98), m_nValue (+0x9c), m_nPageSize (+0xa0), m_nThumbSize (+0xa4, overall +0x2dc), and m_nScrollFlags (+0xb0).
 * - `+0x4e8` / `+0x4ec`: inner content width and height.
 * - `+0x4f0..+0x4fb` (m_lstItems): CExoVector<CGuiControl*> with inlined bounds-checked operator[] asserting against "../commoninclude\\exobase.h" line 0x72b.
 * - `+0x50c` (m_nMaxItemHeight), `+0x514` (bitfields: bit 2 m_bDirty, bit 4 m_bShowScrollBar, bit 6 m_bTopAnchor, bit 9 m_bLockScroll), `+0x518` (m_nPadding), `+0x51c..+0x522` (m_nVisibleCount, m_nSelectedRow, m_nTopRow, m_nBottomRow).
 * 
 * Algorithm & Side Effects:
 * 1. When m_bDirty is set, scans items via virtual GetItemHeight (+0x28) to compute m_nMaxItemHeight (returning early if 0), updates m_nVisibleCount = (m_Rect.height + 5) / m_nMaxItemHeight, configures m_ScrollBar page size and max value via ComputeTopForRow(nCount - 1) while temporarily setting m_bLockScroll, then clears m_bDirty.
 * 2. Adjusts m_nTopRow, m_nBottomRow, and m_bTopAnchor around m_nSelectedRow when valid (!= -1).
 * 3. Repositions the anchor item and sweeps upward and downward via virtual SetRect (+0x04) using SGuiRect(m_nPadding, 0, m_nInnerWidth - 2 * m_nPadding, 0) and SGuiRect::GetBottom().
 * 4. Recomputes visible bottom or top row bounds, validates item indices up to m_nTopRow and m_nSelectedRow, updates m_ScrollBar.m_nThumbSize and SetValue(m_nTopRow), and enables m_bShowScrollBar and CGuiScrollBar::Show() when CanScrollUp() or CanScrollDown() holds.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /EHsc) uses an SEH frame for the local CExoString, preserves the dead `add eax, 4` from inlining SGuiRect::GetBottom() via CGuiControl::GetRect(), and allocates -1 to EDI and 0 to EBP when SGuiRect is constructed via its 4-argument constructor with initialized anchor/position locals.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct SGuiRect {
    int left;
    int top;
    int width;
    int height;

    SGuiRect(int l, int t, int w, int h) : left(l), top(t), width(w), height(h) {}
    int GetBottom() const { return height + top; }
};

class CGuiControl {
public:
    virtual void Pad00();
    virtual void SetRect(const SGuiRect* pRect); // +0x04
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual int GetItemHeight(); // +0x28

    SGuiRect m_Rect; // +0x04..+0x13 (left=+4, top=+8, width=+c, height=+10)
    int m_nPad14[9];
    unsigned int m_nFlags; // +0x38

    const SGuiRect& GetRect() const { return m_Rect; }
};

class CGuiScrollBar : public CGuiControl {
public:
    int m_nPad3c[23];
    int m_nMaxValue;    // +0x98
    int m_nValue;       // +0x9c
    int m_nPageSize;    // +0xa0
    int m_nThumbSize;   // +0xa4
    int m_nPadA8[2];
    unsigned int m_nScrollFlags; // +0xb0

    void SetPageSize(int nPage) {
        if (m_nPageSize != nPage) {
            if (nPage >= 0 && (nPage != 0 || m_nMaxValue == 0)) {
                m_nPageSize = nPage;
            } else {
                m_nPageSize = 1;
            }
        }
        SetRect(&m_Rect);
    }

    void SetMaxValue(int nMax) {
        if (m_nMaxValue != nMax && nMax >= 0) {
            m_nScrollFlags &= ~2;
            m_nMaxValue = nMax;
            SetRect(&m_Rect);
        }
    }

    bool CanScrollUp() const { return (m_nMaxValue > 0 && m_nThumbSize >= 1); }
    void Show() { m_nFlags |= 2; }
    bool CanScrollDown() const { return (m_nMaxValue > 0 && m_nThumbSize < m_nMaxValue); }

    void SetValue(int nVal) {
        if (nVal < 0) {
            nVal = 0;
        } else if (nVal > m_nMaxValue) {
            nVal = m_nMaxValue;
        }
        m_nValue = nVal;
        SetRect(&m_Rect);
    }


};

template<typename T>
class CExoVector {
public:
    int m_nCount;     // +0x00
    int m_nAllocSize; // +0x04
    T* m_pElements;   // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiListBox : public CGuiControl {
public:
    int m_nPad3c[28];
    int m_bFlagAC;                 // +0xac
    int m_nPadB0[98];
    CGuiScrollBar m_ScrollBar;     // +0x238..+0x2eb
    int m_nPad2ec[127];
    int m_nInnerWidth;             // +0x4e8
    int m_nInnerHeight;            // +0x4ec
    CExoVector<CGuiControl*> m_lstItems; // +0x4f0..+0x4fb
    int m_nPad4fc[4];
    int m_nMaxItemHeight;          // +0x50c
    int m_nPad510;
    unsigned int m_bBit0 : 1;      // +0x514 bit 0
    unsigned int m_bBit1 : 1;      // bit 1
    unsigned int m_bDirty : 1;     // bit 2 (0x4)
    unsigned int m_bBit3 : 1;      // bit 3
    unsigned int m_bShowScrollBar : 1; // bit 4 (0x10)
    unsigned int m_bBit5 : 1;      // bit 5
    unsigned int m_bTopAnchor : 1; // bit 6 (0x40)
    unsigned int m_bBit7 : 1;      // bit 7
    unsigned int m_bBit8 : 1;      // bit 8
    unsigned int m_bLockScroll : 1;// bit 9 (0x200)
    unsigned char m_nPadding;      // +0x518
    unsigned char m_nPad519[3];
    short m_nVisibleCount;         // +0x51c
    short m_nSelectedRow;          // +0x51e
    short m_nTopRow;               // +0x520
    short m_nBottomRow;            // +0x522

    short ComputeTopForRow(short nRow);
    void UpdateLayout();
};

void CGuiListBox::UpdateLayout() {
    int nCount = m_lstItems.m_nCount;
    CExoString sUnused;

    if (m_bDirty) {
        if (nCount == 1) {
            m_nMaxItemHeight = m_lstItems[0]->GetItemHeight();
        } else {
            m_nMaxItemHeight = 0;
            for (int i = 0; i < nCount - 1; ++i) {
                int h = m_lstItems[i]->GetItemHeight();
                if (h > m_nMaxItemHeight) {
                    m_nMaxItemHeight = h;
                }
            }
        }

        m_bTopAnchor = 1;
        m_nTopRow = 0;
        m_nBottomRow = -1;

        if (m_nMaxItemHeight == 0) {
            return;
        }

        m_nVisibleCount = (short)((m_Rect.height + 5) / m_nMaxItemHeight);
        m_ScrollBar.SetPageSize(m_nVisibleCount);

        int bSavedLock = m_bLockScroll;
        m_bLockScroll = 1;
        short nMaxTop = ComputeTopForRow((short)(nCount - 1));
        m_ScrollBar.SetMaxValue(nMaxTop);
        m_bLockScroll = bSavedLock;
        m_bDirty = 0;
    }

    short nSel = m_nSelectedRow;
    if (nSel != -1) {
        if (m_nTopRow != -1 && nSel < m_nTopRow) {
            m_nTopRow = nSel;
            m_bTopAnchor = 1;
            m_nBottomRow = -1;
        } else if (!m_bLockScroll && m_nBottomRow != -1 && nSel > m_nBottomRow) {
            m_nTopRow = -1;
            m_nBottomRow = nSel;
            m_bTopAnchor = 0;
        } else {
            short nComputed = ComputeTopForRow(nSel);
            if (nComputed > m_nTopRow && m_bFlagAC == 0) {
                m_nTopRow = nComputed;
            }
            m_bTopAnchor = 1;
            m_nBottomRow = -1;
        }
    }

    SGuiRect rc(m_nPadding, 0, m_nInnerWidth - 2 * m_nPadding, 0);

    int nAnchor = 0;
    int nCurY = 0;
    if (m_bTopAnchor) {
        nAnchor = m_nTopRow;
        nCurY = m_nPadding;
    } else {
        nAnchor = m_nBottomRow;
        nCurY = m_nInnerHeight - m_lstItems[nAnchor]->m_Rect.height - m_nPadding;
    }

    rc.top = nCurY;
    rc.height = m_lstItems[nAnchor]->m_Rect.height;
    m_lstItems[nAnchor]->SetRect(&rc);

    for (int i = nAnchor - 1; i >= 0; --i) {
        int h = m_lstItems[i]->m_Rect.height;
        nCurY -= h + m_nPadding;
        rc.height = h;
        rc.top = nCurY;
        m_lstItems[i]->SetRect(&rc);
    }

    nCurY = m_lstItems[nAnchor]->GetRect().GetBottom() + m_nPadding;
    for (int i = nAnchor + 1; i < nCount; ++i) {
        int h = m_lstItems[i]->m_Rect.height;
        rc.top = nCurY;
        nCurY += h + m_nPadding;
        rc.height = h;
        m_lstItems[i]->SetRect(&rc);
    }

    if (m_bTopAnchor) {
        for (int i = m_nTopRow + 1; i < nCount; ++i) {
            if (m_lstItems[i]->GetRect().GetBottom() > m_nInnerHeight) {
                m_nBottomRow = (short)(i - 1);
                break;
            }
        }
        if (m_nBottomRow == -1) {
            m_nBottomRow = (short)(nCount - 1);
        }
    } else {
        for (int i = m_nBottomRow - 1; i >= 0; --i) {
            if (m_lstItems[i]->m_Rect.top < 0) {
                m_nTopRow = (short)(i + 1);
                break;
            }
        }
        if (m_nTopRow == -1) {
            m_nTopRow = 0;
        }
    }

    for (int i = 0; i < m_nTopRow; ++i) {
        m_lstItems[i];
    }

    m_ScrollBar.m_nThumbSize = m_nTopRow;
    for (int i = m_nTopRow; i < m_nSelectedRow; ++i) {
        m_lstItems[i];
    }

    m_ScrollBar.SetValue(m_nTopRow);

    if (m_ScrollBar.CanScrollUp() || m_ScrollBar.CanScrollDown()) {
        m_bShowScrollBar = 1;
        m_ScrollBar.Show();
    }
}
