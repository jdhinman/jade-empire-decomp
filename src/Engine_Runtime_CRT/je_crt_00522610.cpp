// Function: je_crt_00522610
// Address:  0x00522610 (1696 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:13:28.199Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522610
/*
 * Notes:
 * Exact clean-room match for je_crt_00522610.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern "C" void LogGuiError(const char* sFmt);

struct CGuiRect {
    int left;
    int top;
    int width;
    int height;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CGuiText {
public:
    int GetFontHeight();
};

class CGuiLabel {
public:
    unsigned char m_pad000[0x15C];
    CGuiText m_text;
};

class CGuiControl {
public:
    virtual void VFunc0();
    virtual void SetRect(const CGuiRect* pRect);
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual int GetHeight();        // +0x28 (slot 10)
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual CGuiLabel* GetLabel();  // +0x40 (slot 16)
};

class CGuiScrollBar {
public:
    virtual void VFunc0();
    virtual void SetRect(const CGuiRect* pRect);

    CGuiRect m_rect;            // +0x04
    unsigned char m_pad14[0x24];
    uint32_t m_dwFlags;         // +0x38
    unsigned char m_pad3C[0x5C];
    int m_nMaxValue;            // +0x98
    int m_nCurValue;            // +0x9C
    int m_nVisibleAmount;       // +0xA0
    int m_nScrollPos;           // +0xA4 (esi + 0x2DC)
    unsigned char m_padA8[0x08];
    uint32_t m_dwThumbFlags;    // +0xB0

    void SetMaxValue(int nMax, uint8_t bScrollByOne);
    void SetPageSize(int nPageSize);

    __forceinline void ClearMaxValue() {
        if (m_nMaxValue != 0) {
            m_dwThumbFlags &= ~2;
            m_nMaxValue = 0;
            SetRect(&m_rect);
        }
    }

    __forceinline void SetCurValue(int nVal) {
        if (nVal < 0) {
            nVal = 0;
        } else if (nVal > m_nMaxValue) {
            nVal = m_nMaxValue;
        }
        m_nCurValue = nVal;
        SetRect(&m_rect);
    }

    __forceinline bool CanScrollUp() { return m_nMaxValue > 0 && m_nScrollPos >= 1; }
    __forceinline bool CanScrollDown() { return m_nMaxValue > 0 && m_nScrollPos < m_nMaxValue; }
    __forceinline void SetVisibleAmount(int nAmt) {
        if (m_nVisibleAmount != nAmt) {
            m_nVisibleAmount = nAmt;
        }
        SetRect(&m_rect);
    }
};

class CGuiListBox {
public:
    unsigned char m_pad000[0x238];
    CGuiScrollBar m_scrollBar;              // +0x238 (m_nScrollPos at +0x2DC)
    unsigned char m_pad2EC[0x1FC];
    int m_nInnerWidth;                      // +0x4E8
    int m_nInnerHeight;                     // +0x4EC
    CExoArrayList<CGuiControl*> m_aItems;   // +0x4F0
    CExoArrayList<CGuiRect> m_aItemRects;   // +0x4FC
    int m_nPageHeight;                      // +0x508
    int m_nItemHeight;                      // +0x50C
    float m_fScrollScale;                   // +0x510
    uint32_t m_dwFlags;                     // +0x514
    uint8_t m_nItemSpacing;                 // +0x518
    unsigned char m_pad519[0x03];
    int16_t m_nVisibleRows;                 // +0x51C
    int16_t m_nSelectedRow;                 // +0x51E
    int16_t m_nTopRow;                      // +0x520

    void UpdateVariableHeightLayout();
    void UpdateOversizedItemLayout();
    void UpdateLayout();
};

void CGuiListBox::UpdateLayout() {
    int nCount = m_aItems.m_nNum;
    int16_t& rVis = m_nVisibleRows;
    m_dwFlags &= ~0x10;
    CGuiScrollBar* pScroll = &m_scrollBar;
    pScroll->m_dwFlags &= ~2;

    if (nCount == 0) {
        if (m_dwFlags & 0x04) {
            m_scrollBar.ClearMaxValue();
            m_scrollBar.SetCurValue(0);
            m_scrollBar.SetVisibleAmount(1);
            m_dwFlags &= ~0x04;
            m_scrollBar.m_nScrollPos = 0;
        }
        return;
    }

    if (m_dwFlags & 0x80) {
        UpdateVariableHeightLayout();
        return;
    }

    int nRowStep = m_nItemHeight + m_nItemSpacing;
    if (m_dwFlags & 0x04) {
        m_nItemHeight = 0;
        for (int i = 0; i < nCount; ++i) {
            m_aItems[i]->SetRect(&m_aItemRects[i]);
            int nH = m_aItems[i]->GetHeight();
            if (nH > m_nItemHeight) {
                m_nItemHeight = nH;
            }
        }

        m_nTopRow = 0;
        if (m_nItemHeight == 0) {
            m_scrollBar.ClearMaxValue();
            m_scrollBar.SetCurValue(0);
            m_scrollBar.SetVisibleAmount(1);
            m_scrollBar.m_nScrollPos = 0;
            return;
        }

        nRowStep = m_nItemHeight + m_nItemSpacing;
        m_nVisibleRows = (int16_t)((m_nInnerHeight - m_nItemSpacing) / nRowStep);

        if (nRowStep > m_nInnerHeight && m_aItems.m_nNum > 0 && !(m_dwFlags & 0x80)) {
            CGuiLabel* pLabel = m_aItems[0]->GetLabel();
            if (pLabel != 0) {
                int nFontH = pLabel->m_text.GetFontHeight();
                if (nFontH != 0) {
                    m_nPageHeight = (m_nInnerHeight / nFontH) * nFontH;
                    m_fScrollScale = (float)m_nPageHeight / (float)nFontH;
                    m_nItemHeight = ((m_nItemHeight + nFontH - 1) / nFontH) * nFontH;
                    m_scrollBar.SetMaxValue(m_nItemHeight - m_nPageHeight, (uint8_t)((m_dwFlags >> 8) & 1));
                    m_scrollBar.SetPageSize(m_nPageHeight);
                } else {
                    LogGuiError("!!! An oversized label without font height!\n");
                    m_fScrollScale = 1.0f;
                }
            } else {
                LogGuiError("!!! An oversized control that doesn't use a label!\n");
                m_fScrollScale = 1.0f;
            }
            if (m_fScrollScale == 1.0f) {
                m_scrollBar.SetMaxValue(m_nItemHeight, (uint8_t)((m_dwFlags >> 8) & 1));
                m_scrollBar.SetPageSize(m_nInnerHeight);
            }
        } else {
            if ((m_dwFlags >> 8) & 1) {
                int nMax = nCount - m_nVisibleRows;
                if (nMax <= 1) {
                    nMax = 1;
                }
                m_scrollBar.SetMaxValue(nMax, (uint8_t)((m_dwFlags >> 8) & 1));
                m_scrollBar.SetVisibleAmount(1);
            } else {
                m_scrollBar.SetMaxValue(nCount - m_nVisibleRows, (uint8_t)((m_dwFlags >> 8) & 1));
                int nPage = (m_nVisibleRows < nCount) ? m_nVisibleRows : nCount;
                m_scrollBar.SetPageSize(nPage);
            }
        }
        m_dwFlags &= ~0x04;
    }

    if (m_nItemHeight + m_nItemSpacing > m_nInnerHeight && m_aItems.m_nNum > 0 && !(m_dwFlags & 0x80)) {
        UpdateOversizedItemLayout();
        return;
    }

    int16_t& rTop = m_nTopRow;
    if (m_nSelectedRow != -1) {
        if (m_nSelectedRow < m_nTopRow || m_nSelectedRow >= rTop + m_nVisibleRows) {
            m_nTopRow = (m_nSelectedRow < m_nTopRow)
                ? m_nSelectedRow
                : (int16_t)(((m_nSelectedRow - m_nVisibleRows + 1) < 0) ? 0 : (m_nSelectedRow - m_nVisibleRows + 1));
        }
    }

    m_scrollBar.m_nScrollPos = m_nTopRow;
    pScroll->SetCurValue(m_nTopRow);

    if (m_scrollBar.CanScrollUp() || m_scrollBar.CanScrollDown()) {
        m_dwFlags |= 0x10;
        pScroll->m_dwFlags |= 2;
    }

    int nRemainder = m_nInnerHeight - m_nVisibleRows * nRowStep - m_nItemSpacing;
    int nExtraPerRow = nRemainder / m_nVisibleRows;
    CGuiRect rect;
    rect.left = m_nItemSpacing;
    rect.top = 0;
    nRemainder -= m_nVisibleRows * nExtraPerRow;
    rect.width = m_nInnerWidth - 2 * m_nItemSpacing;
    rect.height = m_nItemHeight;

    int nY = m_nItemSpacing - m_nTopRow * nRowStep;
    for (int i = 0; i < m_nTopRow; ++i) {
        rect.top = nY;
        m_aItems[i]->SetRect(&rect);
        nY += nRowStep;
    }

    int nEnd = (m_nTopRow + m_nVisibleRows < nCount) ? (m_nTopRow + m_nVisibleRows) : nCount;
    int nVisItemH = m_nItemHeight + nExtraPerRow;
    for (int i = m_nTopRow; i < nEnd; ++i) {
        rect.height = nVisItemH;
        rect.top = nY;
        if (nRemainder != 0) {
            rect.height++;
            nY++;
            nRemainder--;
        }
        m_aItems[i]->SetRect(&rect);
        nY += nVisItemH + m_nItemSpacing;
    }

    rect.height = m_nItemHeight;
    for (int i = m_nTopRow + rVis; i < nCount; ++i) {
        rect.top = nY;
        m_aItems[i]->SetRect(&rect);
        nY += nRowStep;
    }
}
