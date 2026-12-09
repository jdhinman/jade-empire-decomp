// Function: je_ui_005446c0
// Address:  0x005446c0 (832 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:06:50.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005446c0
/*
 * Notes:
 * CGuiInventoryPanel::OnControlSelected(CGuiControl* pControl, int nEvent) handles selection and focus synchronization across a multi-column list view (a primary list plus two paired column sub-lists) and three action buttons in the GUI menu subsystem.
 * 
 * Key class layout (CGuiInventoryPanel):
 * - vtable +0x08: SetFocusedControl(CGuiControl* pControl, int bFlag)
 * - +0xd4: CGuiListBox m_mainList (0x54c bytes; +0x51e int16_t m_nSelectedIndex, +0x520 int16_t m_nTopIndex)
 * - +0x620: CGuiListBox m_aSubLists[2] (sublist 0 at +0x620, sublist 1 at +0xb6c; stride 0x54c)
 * - +0x2228 / +0x24ec / +0x27b0: three CGuiButton controls (stride 0x2c4)
 * - +0x34b0: int m_nItemCount (valid list entry count)
 * - +0x34bc: int m_nActiveSubList (currently active column index, 0 or 1)
 * 
 * Algorithm & side effects:
 * 1. Calls pControl->CastToListBox() (vtable +0x10). When non-null, reads nSelected = m_nSelectedIndex and dispatches on control identity:
 *    - m_aSubLists[0] or m_aSubLists[1]: focuses m_mainList, sets m_nActiveSubList to 0 or 1, and if 0 <= nSelected < m_nItemCount and nSelected != m_mainList.m_nSelectedIndex, activates the selected item via GetSelectedItem()->OnSelect(), syncs m_mainList.m_nTopIndex, and selects nSelected on m_mainList. Then syncs the sibling sub-list's scroll top and clears its highlight via SelectItem(nIdx, 0) followed by SelectItem(-1, 0).
 *    - m_mainList: focuses m_mainList, syncs and clears highlights on both sub-lists, then selects the matching row on m_aSubLists[m_nActiveSubList].
 * 2. When pControl is not a list box, checks each of the three buttons independently; if matched, clears selection (-1) on both m_mainList and m_aSubLists[m_nActiveSubList] and focuses the button.
 * 
 * Compiler notes:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy) with zero stack frame. Inline GetTopIndex()/GetSelectedIndex() accessors and capturing nIdx before SelectItem(nIdx, 0) reproduce the exact virtual-call ordering and 16-bit mov cx/ax codegen across all 259 instructions.
 */

#include "je_common.h"

struct CGuiListItem {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void OnSelect();
};

struct CGuiListBox;

struct CGuiControl {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual CGuiListBox* CastToListBox();
};

struct CGuiListBox : public CGuiControl {
    unsigned char m_pad04[0x51a];
    int16_t m_nSelectedIndex;     // +0x51e
    int16_t m_nTopIndex;          // +0x520
    unsigned char m_pad522[0x2a]; // total 0x54c

    CGuiListItem* GetSelectedItem();
    void SelectItem(int nIndex, int bNotify);
    int16_t GetTopIndex() { return m_nTopIndex; }
    int16_t GetSelectedIndex() { return m_nSelectedIndex; }
};

struct CGuiButton : public CGuiControl {
    unsigned char m_pad04[0x2c0]; // total 0x2c4
};

struct CGuiInventoryPanel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocusedControl(CGuiControl* pControl, int bFlag);

    unsigned char m_pad04[0xd0];
    CGuiListBox m_mainList;        // +0xd4 (size 0x54c -> ends 0x620)
    CGuiListBox m_aSubLists[2];    // +0x620 (size 0xa98 -> ends 0x10b8)
    unsigned char m_pad10B8[0x1170];
    CGuiButton m_btn0;             // +0x2228 (size 0x2c4 -> ends 0x24ec)
    CGuiButton m_btn1;             // +0x24ec (size 0x2c4 -> ends 0x27b0)
    CGuiButton m_btn2;             // +0x27b0 (size 0x2c4 -> ends 0x2a74)
    unsigned char m_pad2A74[0xa3c];
    int m_nItemCount;              // +0x34b0
    int m_nField34B4;              // +0x34b4
    int m_nField34B8;              // +0x34b8
    int m_nActiveSubList;          // +0x34bc

    void OnControlSelected(CGuiControl* pControl, int nEvent);
};

void CGuiInventoryPanel::OnControlSelected(CGuiControl* pControl, int nEvent) {
    if (pControl->CastToListBox() != 0) {
        int nSelected = pControl->CastToListBox()->GetSelectedIndex();
        if (pControl == &m_aSubLists[0]) {
            SetFocusedControl(&m_mainList, 0);
            m_nActiveSubList = 0;
            if (nSelected >= 0 && nSelected < m_nItemCount && nSelected != m_mainList.m_nSelectedIndex) {
                pControl->CastToListBox()->GetSelectedItem()->OnSelect();
                m_mainList.m_nTopIndex = pControl->CastToListBox()->GetTopIndex();
                m_mainList.SelectItem(nSelected, 0);
            }
            m_aSubLists[1].m_nTopIndex = pControl->CastToListBox()->GetTopIndex();
            int nIdx = pControl->CastToListBox()->GetSelectedIndex();
            m_aSubLists[1].SelectItem(nIdx, 0);
            m_aSubLists[1].SelectItem(-1, 0);
        } else if (pControl == &m_aSubLists[1]) {
            SetFocusedControl(&m_mainList, 0);
            m_nActiveSubList = 1;
            if (nSelected >= 0 && nSelected < m_nItemCount && nSelected != m_mainList.m_nSelectedIndex) {
                pControl->CastToListBox()->GetSelectedItem()->OnSelect();
                m_mainList.m_nTopIndex = pControl->CastToListBox()->GetTopIndex();
                m_mainList.SelectItem(nSelected, 0);
            }
            m_aSubLists[0].m_nTopIndex = pControl->CastToListBox()->GetTopIndex();
            int nIdx = pControl->CastToListBox()->GetSelectedIndex();
            m_aSubLists[0].SelectItem(nIdx, 0);
            m_aSubLists[0].SelectItem(-1, 0);
        } else if (pControl == &m_mainList) {
            SetFocusedControl(&m_mainList, 0);
            m_aSubLists[0].m_nTopIndex = pControl->CastToListBox()->GetTopIndex();
            int nIdx0 = pControl->CastToListBox()->GetSelectedIndex();
            m_aSubLists[0].SelectItem(nIdx0, 0);
            m_aSubLists[0].SelectItem(-1, 0);
            m_aSubLists[1].m_nTopIndex = pControl->CastToListBox()->GetTopIndex();
            int nIdx1 = pControl->CastToListBox()->GetSelectedIndex();
            m_aSubLists[1].SelectItem(nIdx1, 0);
            m_aSubLists[1].SelectItem(-1, 0);
            int nIdx2 = pControl->CastToListBox()->GetSelectedIndex();
            m_aSubLists[m_nActiveSubList].SelectItem(nIdx2, 0);
        }
    } else {
        if (pControl == &m_btn0) {
            m_mainList.SelectItem(-1, 0);
            m_aSubLists[m_nActiveSubList].SelectItem(-1, 0);
            SetFocusedControl(&m_btn0, 0);
        }
        if (pControl == &m_btn1) {
            m_mainList.SelectItem(-1, 0);
            m_aSubLists[m_nActiveSubList].SelectItem(-1, 0);
            SetFocusedControl(&m_btn1, 0);
        }
        if (pControl == &m_btn2) {
            m_mainList.SelectItem(-1, 0);
            m_aSubLists[m_nActiveSubList].SelectItem(-1, 0);
            SetFocusedControl(&m_btn2, 0);
        }
    }
}
