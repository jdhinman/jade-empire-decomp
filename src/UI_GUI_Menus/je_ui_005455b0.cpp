// Function: je_ui_005455b0
// Address:  0x005455b0 (531 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:39:34.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005455b0
/*
 * Notes:
 * Role: CGuiControlsConfigPanel::OnControlFocus in the controls configuration GUI menu. Synchronizes the paired action (+0xd4) and binding (+0x620) list boxes, updates the help label (+0x2d3c), and clears list selection when focus moves to one of the three panel buttons (+0x1aec, +0x1db0, +0x2074).
 * 
 * Parameters & layout: __thiscall taking (CGuiControl* pControl, int32_t nEvent). Returns immediately if m_nPanelState (+0x6038) is 7 or 3. CGuiListBox (0x54c B) stores int16_t m_nSelectedIndex (+0x51e) and m_nScrollPosition (+0x520); CGuiButton is 0x2c4 B.
 * 
 * Algorithm: If pControl->AsListBox() (vtable +0x10) is non-null, reads nSelected, focuses m_lstBindings, and sets m_lblHelp via SetStrRef(0x1fe88) when nSelected == 15 or TLK lookup 0x1fe59 into a 16-byte CExoTlkString passed via CStr() to SetText. For m_lstBindings, if nSelected in [0, m_nMaxEntries) differs from m_lstActions, notifies the selected item (+0x48) and syncs scroll/selection to m_lstActions; for m_lstActions, syncs to m_lstBindings. For matching buttons, clears m_lstActions (-1) and focuses that button.
 * 
 * Codegen: 16-byte CExoTlkString + 12-byte temp CExoString yield sub esp, 0x1c with two-state SEH; inline listbox accessors produce shrink-wrapped push ebp and tail-merged SelectIndex.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocationTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    const char* CStr() const;
};

class CExoTlkString : public CExoString {
public:
    uint32_t m_nGenderMode;
    CExoTlkString() : CExoString() {}
    ~CExoTlkString() {}
};

class CTlkTable {
public:
    uint8_t m_padHeader[0x0c];
    uint8_t m_bUseGenderVariant;

    void GetString(int32_t nStrRef, CExoString* pOut, int32_t nGender, int32_t bProcessTokens);
};

class CStringSystem {
public:
    uint8_t m_padBase[0x10];
    CTlkTable* m_pTlkTable;
};

extern CStringSystem* g_pStringSystem;

class CGuiListItem {
public:
    virtual void VFunc0();  virtual void VFunc1();  virtual void VFunc2();  virtual void VFunc3();
    virtual void VFunc4();  virtual void VFunc5();  virtual void VFunc6();  virtual void VFunc7();
    virtual void VFunc8();  virtual void VFunc9();  virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17();
    virtual void OnSelect();
};

class CGuiListBox;

class CGuiControl {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual CGuiListBox* AsListBox();
};

class CGuiListBox : public CGuiControl {
public:
    uint8_t m_padControl[0x51a];
    int16_t m_nSelectedIndex;
    int16_t m_nScrollPosition;
    uint8_t m_padTail[0x2a];

    CGuiListItem* GetSelectedItem();
    void SelectIndex(int32_t nIndex, int32_t bNotify);
    int16_t GetSelectedIndex() const { return m_nSelectedIndex; }
    int16_t GetScrollPosition() const { return m_nScrollPosition; }
    void SetScrollPosition(int16_t nPosition) { m_nScrollPosition = nPosition; }
};

class CGuiButton : public CGuiControl {
public:
    uint8_t m_aButtonData[0x2c0];
};

class CGuiHelpLabel {
public:
    uint8_t m_aLabelData[0x38];
    void SetStrRef(int32_t nStrRef);
    void SetText(const CExoString& sText);
};

class CGuiControlsConfigPanel {
public:
    uint8_t m_padBase[0xd0];
    CGuiListBox m_lstActions;
    CGuiListBox m_lstBindings;
    uint8_t m_padMid[0xf80];
    CGuiButton m_btnPrimaryAction;
    CGuiButton m_btnSecondaryAction;
    CGuiButton m_btnTertiaryAction;
    uint8_t m_padPostButtons[0xa04];
    CGuiHelpLabel m_lblHelp;
    int32_t m_nMaxEntries;
    uint8_t m_padState[0x32c0];
    int32_t m_nPanelState;

    virtual void VFunc0();
    virtual void VFunc1();
    virtual void SetFocusControl(CGuiControl* pControl, int32_t bNotify);

    void OnControlFocus(CGuiControl* pControl, int32_t nEvent);
};

void CGuiControlsConfigPanel::OnControlFocus(CGuiControl* pControl, int32_t nEvent)
{
    if (m_nPanelState == 7 || m_nPanelState == 3) {
        return;
    }

    if (pControl->AsListBox() != 0) {
        int32_t nSelected = pControl->AsListBox()->GetSelectedIndex();
        SetFocusControl(&m_lstBindings, 0);

        if (nSelected == 15) {
            m_lblHelp.SetStrRef(0x1fe88);
        } else {
            CExoTlkString sText;
            CTlkTable* pTlk = g_pStringSystem->m_pTlkTable;
            pTlk->m_bUseGenderVariant = 0;
            pTlk->GetString(0x1fe59, &sText, 0, 1);
            m_lblHelp.SetText(sText.CStr());
        }

        if (pControl == &m_lstBindings) {
            if (nSelected >= 0 && nSelected < m_nMaxEntries && nSelected != m_lstActions.GetSelectedIndex()) {
                pControl->AsListBox()->GetSelectedItem()->OnSelect();
                m_lstActions.SetScrollPosition(pControl->AsListBox()->GetScrollPosition());
                m_lstActions.SelectIndex(nSelected, 0);
            }
        } else if (pControl == &m_lstActions) {
            m_lstBindings.SetScrollPosition(pControl->AsListBox()->GetScrollPosition());
            m_lstBindings.SelectIndex(pControl->AsListBox()->GetSelectedIndex(), 0);
        }
    } else {
        if (pControl == &m_btnPrimaryAction) {
            m_lstActions.SelectIndex(-1, 0);
            SetFocusControl(&m_btnPrimaryAction, 0);
        }
        if (pControl == &m_btnSecondaryAction) {
            m_lstActions.SelectIndex(-1, 0);
            SetFocusControl(&m_btnSecondaryAction, 0);
        }
        if (pControl == &m_btnTertiaryAction) {
            m_lstActions.SelectIndex(-1, 0);
            SetFocusControl(&m_btnTertiaryAction, 0);
        }
    }
}
