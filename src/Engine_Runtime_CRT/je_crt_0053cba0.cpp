// Function: je_crt_0053cba0
// Address:  0x0053cba0 (1207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:28:11.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053cba0
typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    CExoString(int32_t nStrRef);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, int32_t bFatal);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CStyleEntry {
    uint32_t m_pad0[0x24 / 4];
    int32_t m_nDescStrRef;
    uint32_t m_pad1;
    int32_t m_nBonusId1;
    uint32_t m_pad2;
    int32_t m_nBonusId2;
};

struct CStyleMgr {
    int32_t GetBonusVal(int32_t nId);
    int32_t GetBonusName(int32_t nId);
};

struct CRulesHolder {
    uint32_t m_pad[0xac / 4];
    CStyleMgr* m_pStyleMgr;
};

extern CRulesHolder* g_pRulesHolder;

struct CTlkTable {
    CExoString GetString(int32_t nStrRef, int32_t bFlag1, int32_t bFlag2);
};

struct CTlkHolder {
    uint32_t m_pad[0xbc / 4];
    CTlkTable* m_pTlk;
};

extern CTlkHolder* g_pTlkHolder;

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct CGuiTextLayout {
    int32_t GetHeight(int32_t nMaxWidth);
};

struct CGuiTextSub {
    void SetText(const CExoString& sText);
};

struct CGuiTextCtrl {
    virtual void Slot00();
    virtual void SetRect(const CGuiRect* pRect);
    uint8_t m_pad0[0x15c - 4];
    CGuiTextLayout m_layout;
    uint8_t m_pad1[0x1b8 - 0x15d];
    CGuiTextSub m_text;
};

struct CGuiListBox {
    uint32_t m_vptr;
    CGuiRect m_rect;
    uint8_t m_pad0[0x244 - 0x14];
    int32_t m_nScrollWidth;
    uint8_t m_pad1[0x515 - 0x248];
    uint8_t m_nScrollFlags;
    void Clear();
    void AddItem(CGuiTextCtrl** ppCtrl, int32_t nCount, int32_t a, int32_t b, int32_t c, int32_t d);
    void ShowScrollBar() { m_nScrollFlags |= 0x80; }
    void HideScrollBar() { m_nScrollFlags &= ~0x80; }
    const CGuiRect& GetRect() const { return m_rect; }
};

struct GuiStylePanel {
    uint8_t m_pad0[0xa18];
    CGuiTextCtrl m_textCtrl;
    uint8_t m_pad1[0x220c - 0xa18 - sizeof(CGuiTextCtrl)];
    CGuiListBox m_listBox;
    uint8_t m_pad2[0x40e4 - 0x220c - sizeof(CGuiListBox)];
    int32_t m_nStyleCount;
    uint32_t m_nStyleAlloc;
    CStyleEntry** m_pStyles;

    void UpdateStyleDescription(int32_t nIndex);
};

void GuiStylePanel::UpdateStyleDescription(int32_t nIndex) {
    m_listBox.Clear();
    CExoString sDesc;

    if (nIndex != -5) {
        int32_t nDescStrRef;
        int32_t nVal1;
        int32_t nVal2;
        int32_t nName1;
        int32_t nName2;

        if (nIndex >= 0) {
            if (nIndex >= m_nStyleCount) {
                g_pLogHolder->m_pLog->Assert(0x72b, "GuiStylePanel.cpp", 0);
            }
            CStyleEntry* pEntry = m_pStyles[nIndex];
            nDescStrRef = pEntry->m_nDescStrRef;
            CStyleMgr* pMgr = g_pRulesHolder->m_pStyleMgr;
            int32_t nId1 = pEntry->m_nBonusId1;
            nVal1 = pMgr->GetBonusVal(nId1);
            int32_t nId2 = pEntry->m_nBonusId2;
            nVal2 = pMgr->GetBonusVal(nId2);
            nName1 = pMgr->GetBonusName(nId1);
            nName2 = pMgr->GetBonusName(nId2);
        } else {
            nDescStrRef = 0xc9f0;
            nVal1 = 0;
            nVal2 = 0;
            nName1 = 0;
            nName2 = 0;
        }

        CTlkTable* pTlk = g_pTlkHolder->m_pTlk;
        sDesc = pTlk->GetString(nDescStrRef, 1, 0);

        if (nVal1 != 0) {
            sDesc = sDesc + CExoString("\n\n");
            sDesc = sDesc + pTlk->GetString(nName1, 1, 0) + CExoString(": ");
            sDesc = sDesc + pTlk->GetString(nVal1, 1, 0);
        }

        if (nVal2 != 0) {
            sDesc = sDesc + CExoString("\n\n");
            sDesc = sDesc + pTlk->GetString(nName2, 1, 0) + CExoString(": ");
            sDesc = sDesc + pTlk->GetString(nVal2, 1, 0);
        }
    } else {
        sDesc = 0x1fe58;
    }

    CGuiRect rc = m_listBox.GetRect();
    rc.w -= m_listBox.m_nScrollWidth;
    m_textCtrl.SetRect(&rc);
    m_textCtrl.m_text.SetText(sDesc);

    int32_t nHeight = m_textCtrl.m_layout.GetHeight(-1);
    if (nHeight == 0) {
        nHeight = 1;
    }
    rc.h = nHeight;
    m_textCtrl.SetRect(&rc);

    CGuiTextCtrl* pCtrl = &m_textCtrl;
    m_listBox.AddItem(&pCtrl, 1, 0, 0, 0, 1);

    if (nHeight > m_listBox.m_rect.h) {
        m_listBox.ShowScrollBar();
    } else {
        m_listBox.HideScrollBar();
    }
}
