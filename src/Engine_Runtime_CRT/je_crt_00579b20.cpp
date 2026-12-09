// Function: je_crt_00579b20
// Address:  0x00579b20 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T13:57:38.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579b20
/*
 * Notes:
 * CCharacterScreen::OnEvent(__thiscall, 304 B) handles UI event 1 by resolving the target CGuiListBox (checking pControl->AsListBox() and falling back to m_pParent->AsListBox()). When neither pending slot (m_nPendingPrimary, m_nPendingSecondary) is active, synchronizes selection across the 5 linked list boxes (m_aLists[0..4]) and moves focus accordingly, then unconditionally clears bit 2 (0x04) of m_nScreenFlags at offset 0x49.
 */

#define PAD1(a) virtual void Pad##a();

struct CGuiListBox
{
    char  m_aData0[0x4f0];
    int   m_nItemCount;
    char  m_aData1[0x51e - 0x4f4];
    short m_nSelected;
    char  m_aData2[0x54c - 0x520];

    void SetSelection(int nIndex, int bNotify);
};

struct CGuiControl
{
    PAD1(a0) PAD1(a1) PAD1(a2) PAD1(a3)
    virtual CGuiListBox* AsListBox();

    char         m_aData[0x28 - 4];
    CGuiControl* m_pParent;
};

struct CCharacterScreen
{
    virtual void Pad0();
    virtual void Pad1();
    virtual void SetFocus(void* pControl, int bSilent);

    char          m_aData0[0x49 - 4];
    unsigned char m_nScreenFlags;
    char          m_aData1[0x6a8 - 0x4a];
    CGuiListBox   m_aLists[5];
    char          m_aData2[0x23e8 - 0x2124];
    int           m_nPendingPrimary;
    int           m_nPendingSecondary;

    void OnEvent(CGuiControl* pControl, int nEvent);
};

void CCharacterScreen::OnEvent(CGuiControl* pControl, int nEvent)
{
    if (nEvent == 1) {
        CGuiListBox* pList = pControl->AsListBox();
        if (pList == 0) {
            pList = pControl->m_pParent->AsListBox();
            if (pList == 0) {
                return;
            }
        }
        if (m_nPendingPrimary < 0 && m_nPendingSecondary < 0) {
            int nSelected = pList->m_nSelected;
            if (pList == &m_aLists[0] || pList == &m_aLists[1]) {
                if (nSelected >= m_aLists[4].m_nItemCount) {
                    nSelected = m_aLists[4].m_nItemCount - 1;
                }
                m_aLists[4].SetSelection(nSelected, 0);
                m_aLists[2].SetSelection(nSelected, 0);
                m_aLists[3].SetSelection(nSelected, 0);
                m_aLists[0].SetSelection(-1, 0);
                m_aLists[1].SetSelection(-1, 0);
                SetFocus(&m_aLists[3], 0);
            } else {
                if (nSelected >= m_aLists[1].m_nItemCount) {
                    nSelected = m_aLists[1].m_nItemCount - 1;
                }
                m_aLists[0].SetSelection(nSelected, 0);
                m_aLists[1].SetSelection(nSelected, 0);
                m_aLists[4].SetSelection(-1, 0);
                m_aLists[2].SetSelection(-1, 0);
                m_aLists[3].SetSelection(-1, 0);
                SetFocus(&m_aLists[1], 0);
            }
        }
        m_nScreenFlags &= ~4;
    }
}
