// Function: je_game_00591a30
// Address:  0x00591a30 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:52:56.308Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591a30
/*
 * Notes:
 * CPartySelectionMenu::OnControlFocusChanged (0x00591a30, 331 B, BioWare_GameLogic.cpp) handles focus-change events for interactive widgets inside the party selection screen and updates list-item highlight states before refreshing the selection summary.
 * 
 * Parameters and key class layout:
 * - pControl (void*): pointer to the newly focused child widget within the menu instance.
 * - nUnused (int): unused event parameter (callee cleans 8 bytes via ret 0x8).
 * - Child widget subobjects on CPartySelectionMenu: m_tabA (+0x398), m_tabB (+0x65C), m_memberList (+0xD00, CGuiListBox), m_nMemberCount (+0x11F0, int), m_slotA (+0x1B78), m_slotB (+0x208C), and m_slotC (+0x25A0).
 * - Virtual dispatch: CPartySelectionMenu::SetFocusedWidget at vtable +0x08; CGuiListElement::SetHighlight(int) at vtable +0x34.
 * 
 * Algorithm & side effects:
 * 1. Compares pControl sequentially against &m_tabA, &m_tabB, and the three party slot controls (&m_slotA, &m_slotB, &m_slotC).
 * 2. In each of those three branches, iterates i from 0 to m_nMemberCount - 1, querying m_memberList.GetItem(i) and clearing highlight via SetHighlight(0) whenever the element pointer is non-null (calling GetItem(i) both for the null guard and for the virtual dispatch, reproducing the original uncached double-lookup pattern).
 * 3. If pControl matches &m_memberList or falls into the default else branch, explicitly directs focus to &m_memberList via SetFocusedWidget(&m_memberList, 0).
 * 4. Concludes by calling RefreshSelectionDisplay() to synchronize visual indicators with the current focus state.
 * 
 * Compiler codegen details:
 * - Keeping the three separate else-if branches for m_tabA, m_tabB, and the m_slotA/B/C disjunction reproduces all three unmerged highlight-clearing loops and the duplicated SetFocusedWidget tail branch emitted by MSVC 7.1 /O2.
 */

class CGuiListElement {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void SetHighlight(int bHighlight); // +0x34 (slot 13)
};

class CGuiListBox {
public:
    CGuiListElement* GetItem(int nIndex);
};

class CPartySelectionMenu {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void SetFocusedWidget(void* pWidget, int bFlag); // +0x08

    uint32_t m_pad04[(0x398 - 0x04) / 4];
    uint32_t m_tabA;                // 0x398
    uint32_t m_pad39C[(0x65C - 0x39C) / 4];
    uint32_t m_tabB;                // 0x65C
    uint32_t m_pad660[(0xD00 - 0x660) / 4];
    CGuiListBox m_memberList;       // 0xD00
    uint32_t m_padD04[(0x11F0 - 0xD04) / 4];
    int m_nMemberCount;             // 0x11F0
    uint32_t m_pad11F4[(0x1B78 - 0x11F4) / 4];
    uint32_t m_slotA;               // 0x1B78
    uint32_t m_pad1B7C[(0x208C - 0x1B7C) / 4];
    uint32_t m_slotB;               // 0x208C
    uint32_t m_pad2090[(0x25A0 - 0x2090) / 4];
    uint32_t m_slotC;               // 0x25A0

    void RefreshSelectionDisplay();
    void OnControlFocusChanged(void* pControl, int nUnused);
};

void CPartySelectionMenu::OnControlFocusChanged(void* pControl, int nUnused)
{
    (void)nUnused;
    if (pControl == &m_tabA) {
        for (int i = 0; i < m_nMemberCount; ++i) {
            if (m_memberList.GetItem(i) != 0) {
                m_memberList.GetItem(i)->SetHighlight(0);
            }
        }
    } else if (pControl == &m_tabB) {
        for (int i = 0; i < m_nMemberCount; ++i) {
            if (m_memberList.GetItem(i) != 0) {
                m_memberList.GetItem(i)->SetHighlight(0);
            }
        }
    } else if (pControl == &m_slotA || pControl == &m_slotB || pControl == &m_slotC) {
        for (int i = 0; i < m_nMemberCount; ++i) {
            if (m_memberList.GetItem(i) != 0) {
                m_memberList.GetItem(i)->SetHighlight(0);
            }
        }
    } else if (pControl == &m_memberList) {
        SetFocusedWidget(&m_memberList, 0);
    } else {
        SetFocusedWidget(&m_memberList, 0);
    }

    RefreshSelectionDisplay();
}
