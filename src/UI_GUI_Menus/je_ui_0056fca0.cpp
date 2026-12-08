// Function: je_ui_0056fca0
// Address:  0x0056fca0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:43:02.939Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056fca0
/*
 * Notes:
 * sub_0056fca0 is the click/activate handler (OnEvent(CGuiControl* pControl, int nEvent), __thiscall, ret 8) of an inventory/selection-style GUI screen. It reacts to event 1 or to a second event code that is a relocated address constant (a static event-tag object). If the screen's focus pointer (+0x2c) is the embedded sub-control at +0x143c, the acting control is that sub-control's active child (je_crt_00521c00); otherwise it is the sender. It reads the control's id through vtable slot 17 (+0x44, returns an info struct whose +0x1c4 is the GUI control id). Id 0xab triggers a screen action via je_ui_0056faa0(1), likely 'use/equip/confirm'. Id 0xa9 is explicitly ignored, likely a cancel or label control. Any other id toggles a check flag: it fetches the list entry at the selected index (short at +0x195a) from the entry list embedded at +0xef0 (je_crt_00521bd0), flips bit 0 of the entry's flags dword at +0x2c8, and updates the entry's label (+0x28c) through je_crt_005292f0 with string ref 0x93 when checked or 0x94 when unchecked. 0x93/0x94 are probably talk-table (TLK) entries for paired texts such as 'Selected'/'Not selected'. Compiler note: write the target selection by reassigning the pControl parameter; a fresh local swaps esi/edi.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CControlInfo
{
    char m_aData[0x1c4];
    int  m_nControlId;
};

struct CGuiControl
{
    PAD10(a)
    PAD1(b0) PAD1(b1) PAD1(b2) PAD1(b3) PAD1(b4) PAD1(b5) PAD1(b6)
    virtual CControlInfo* GetInfo();
};

struct CGuiLabel
{
    char m_aData[4];
    void SetStrRef(int nStrRef);
};

struct CListEntry
{
    char         m_aData[0x28c];
    CGuiLabel    m_Label;
    char         m_aData2[0x2c8 - 0x290];
    unsigned int m_bChecked : 1;
};

struct CEntryList
{
    char        m_aData[4];
    CListEntry* GetEntry(int nIndex);
};

struct CSubControl
{
    char         m_aData[4];
    CGuiControl* GetActiveControl();
};

extern char g_GuiEventActivate;

struct CInventoryScreen
{
    char        m_aData0[0x2c];
    void*       m_pFocusControl;
    char        m_aData1[0xef0 - 0x30];
    CEntryList  m_EntryList;
    char        m_aData2[0x143c - 0xef4];
    CSubControl m_SubControl;
    char        m_aData3[0x195a - 0x1440];
    short       m_nSelectedEntry;

    void UseItem(int nMode);
    void OnEvent(CGuiControl* pControl, int nEvent);
};

void CInventoryScreen::OnEvent(CGuiControl* pControl, int nEvent)
{
    if (nEvent == 1 || nEvent == (int)&g_GuiEventActivate) {
        if (m_pFocusControl == &m_SubControl) {
            pControl = m_SubControl.GetActiveControl();
        }
        if (pControl->GetInfo() != 0) {
            int nControlId = pControl->GetInfo()->m_nControlId;
            if (nControlId == 0xab) {
                UseItem(1);
            } else if (nControlId != 0xa9) {
                CListEntry* pEntry = m_EntryList.GetEntry(m_nSelectedEntry);
                if (pEntry != 0) {
                    pEntry->m_bChecked = !pEntry->m_bChecked;
                    pEntry->m_Label.SetStrRef(pEntry->m_bChecked ? 0x93 : 0x94);
                }
            }
        }
    }
}
