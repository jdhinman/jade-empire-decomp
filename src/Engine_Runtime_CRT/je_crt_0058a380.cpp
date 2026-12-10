// Function: je_crt_0058a380
// Address:  0x0058a380 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:59:29.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a380
/*
 * Notes:
 * CSaveMenuPanel::OnNavigationBoundary handles focus transfer between the main list widget (+0x2c4) and an alternate button control (+0x1790) when directional navigation hits a boundary. Parameters: implicit this pointer in ecx, unused nDirection, and boundary status code nStatus (__thiscall, ret 0x8). If nStatus is not -1, it returns immediately. Otherwise it clears bit 10 (0x400, byte +0x49 &= 0xfb) in m_nPanelFlags (+0x48). If m_pCurrentFocus (+0x2c) already points to &m_cAlternateControl (+0x1790), it calls m_cMainList.ClearSelection(0, 0) (0x523a40) and moves focus back to &m_cMainList via virtual SetFocusedChild (+0x8). Else if sign-extended m_nSelectedIndex (+0x7e2) equals m_nItemCount (+0x7b4) - 1, it moves focus to &m_cAlternateControl; otherwise it re-sets bit 10 (0x400) in m_nPanelFlags.
 */

struct CGuiListWidget {
    void ClearSelection(int a, int b);
};

struct CSaveMenuPanel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void SetFocusedChild(void* pChild, int bFlag) = 0;

    unsigned int m_pad04[10];
    void* m_pCurrentFocus;
    unsigned int m_pad30[6];
    unsigned int m_nPanelFlags;
    unsigned int m_pad4C[158];
    CGuiListWidget m_cMainList;
    unsigned int m_pad2C8[315];
    int m_nItemCount;
    unsigned int m_pad7B8[10];
    unsigned short m_pad7E0;
    short m_nSelectedIndex;
    unsigned int m_pad7E4[1003];
    int m_cAlternateControl;

    void OnNavigationBoundary(int nDirection, int nStatus);
};

void CSaveMenuPanel::OnNavigationBoundary(int nDirection, int nStatus) {
    if (nStatus != -1) {
        return;
    }
    m_nPanelFlags &= ~0x400;
    if (m_pCurrentFocus == &m_cAlternateControl) {
        m_cMainList.ClearSelection(0, 0);
        SetFocusedChild(&m_cMainList, 0);
    } else if (m_nSelectedIndex == m_nItemCount - 1) {
        SetFocusedChild(&m_cAlternateControl, 0);
    } else {
        m_nPanelFlags |= 0x400;
    }
}
