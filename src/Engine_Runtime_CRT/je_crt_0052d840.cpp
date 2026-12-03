// Function: je_crt_0052d840
// Address:  0x0052d840 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:58:58.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d840
/*
 * Notes:
 * CGuiTextPanel::AddTextEntry populates a scrollable GUI text list (+0x1f14) with a single auto-sized text item (+0x2460) formatted from a by-value CExoString parameter (protected by EH state 0). It first clears m_list1F14, copies its bounding rectangle from +0x1f18 while subtracting the scrollbar width at +0x2158 from rect.right, and applies the initial width to m_item2460 via virtual slot +0x04 (SetRect). It then sets the item's label text at +0x2618, queries the wrapped text height at +0x25bc via GetHeight(-1), adds 2 pixels of padding (clamping 0 to 1), updates rect.bottom and calls SetRect a second time, and appends &m_item2460 to m_list1F14 via AddItem(&m_item2460, 1, 0, 0, 0, 1). Finally, it destroys the by-value CExoString parameter. Modders adjusting text padding or word-wrap width in journal/description panels can tune the +2 height padding or scrollbar width offset here.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    ~CExoString();
};

struct CRect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
};

class CGuiLabel {
public:
    uint32_t m_pad;
    void SetText(const CExoString& sText);
};

class CGuiText {
public:
    uint32_t m_pad;
    int32_t GetHeight(int32_t nArg);
};

class CGuiItem {
public:
    virtual void V0();
    virtual void SetRect(const CRect* pRect);
    uint8_t m_pad04[0x158];
    CGuiText m_text15C;
    uint8_t m_pad160[0x58];
    CGuiLabel m_lbl1B8;
};

class CGuiList {
public:
    uint32_t m_pad00;
    CRect m_rect;
    uint8_t m_pad14[0x230];
    int32_t m_nScrollWidth;
    uint8_t m_pad248[0x304];

    void Clear();
    void AddItem(CGuiItem* const& pItem, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
};

class CGuiTextPanel {
public:
    uint8_t m_pad00[0x1f14];
    CGuiList m_list1F14;
    CGuiItem m_item2460;

    void AddTextEntry(CExoString sText);
};

void CGuiTextPanel::AddTextEntry(CExoString sText) {
    m_list1F14.Clear();
    CRect rect = m_list1F14.m_rect;
    rect.right -= m_list1F14.m_nScrollWidth;
    m_item2460.SetRect(&rect);
    m_item2460.m_lbl1B8.SetText(sText);
    int32_t nHeight = m_item2460.m_text15C.GetHeight(-1) + 2;
    if (nHeight == 0) {
        nHeight = 1;
    }
    rect.bottom = nHeight;
    m_item2460.SetRect(&rect);
    m_list1F14.AddItem(&m_item2460, 1, 0, 0, 0, 1);
}
