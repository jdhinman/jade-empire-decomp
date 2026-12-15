// Function: je_crt_005831d0
// Address:  0x005831d0 (424 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:27:06.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005831d0
/*
 * Notes:
 * CSWGuiStore::OnControlFocus(CGuiControl* pControl, int nParam) is the control-focus/hover callback for the Store/Merchant GUI panel (registered during panel setup around 0x58624F). It uses __thiscall (this in ECX, pControl at [esp+4], unused nParam at [esp+8], ret 0x8).
 * 
 * Class layout and key offsets:
 * - 0x0028: CGuiManager* m_pGuiManager (in CGuiPanel base; vtable slot +0x00 returns CSWGuiHelpPanel*).
 * - 0x00d8 (0x02c4 bytes): CGuiButton m_btnPurchase ("ButtonPurchase").
 * - 0x039c (0x02c4 bytes): CGuiButton m_btnSell ("ButtonD").
 * - 0x0660 (0x02c4 bytes): CGuiButton m_btnInv ("ButtonInv").
 * - 0x0924 (0x02c4 bytes): CGuiButton m_btnExit ("ButtonExit").
 * - 0x0be8: int m_bSellMode (0 = buy mode, non-zero = sell mode).
 * 
 * Behavior:
 * Compares pControl against each of the four store action buttons and updates the help panel text with the corresponding TLK string reference via CSWGuiHelpPanel::SetHelpText(unsigned int):
 * - m_btnPurchase: 0x1FCD5 (buy) or 0x1FCD6 (sell)
 * - m_btnSell: 0x1FCD7 (buy) or 0x1FCD8 (sell)
 * - m_btnInv: 0x1FCD9 (buy) or 0x1FCDA (sell)
 * - m_btnExit: 0x1FCDB
 * For any other control, constructs a temporary empty CExoString("") under the x86 SEH frame and clears the help text via CSWGuiHelpPanel::SetHelpText(const CExoString&).
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /EHsc) pushes the StrRef or CExoString argument before invoking the virtual GetHelpPanel() call, and emits an inline SEH epilogue at each early return.
 */

class CExoString {
public:
    CExoString(const char* szText);
    ~CExoString();

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

class CSWGuiHelpPanel {
public:
    void SetHelpText(const CExoString& sText);
    void SetHelpText(unsigned int nStrRef);
};

class CGuiManager {
public:
    virtual CSWGuiHelpPanel* GetHelpPanel();
};

class CGuiControl {
public:
    unsigned char m_pad00[0x1f0];
};

class CGuiButton : public CGuiControl {
public:
    unsigned char m_pad1f0[0xd4];
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2c[0xac];
};

class CSWGuiStore : public CGuiPanel {
public:
    void OnControlFocus(CGuiControl* pControl, int nParam);

    CGuiButton m_btnPurchase;
    CGuiButton m_btnSell;
    CGuiButton m_btnInv;
    CGuiButton m_btnExit;
    int m_bSellMode;
};

void CSWGuiStore::OnControlFocus(CGuiControl* pControl, int nParam) {
    if (pControl == &m_btnPurchase) {
        if (m_bSellMode == 0) {
            m_pGuiManager->GetHelpPanel()->SetHelpText(0x1fcd5);
        } else {
            m_pGuiManager->GetHelpPanel()->SetHelpText(0x1fcd6);
        }
        return;
    }

    if (pControl == &m_btnSell) {
        if (m_bSellMode == 0) {
            m_pGuiManager->GetHelpPanel()->SetHelpText(0x1fcd7);
        } else {
            m_pGuiManager->GetHelpPanel()->SetHelpText(0x1fcd8);
        }
        return;
    }

    if (pControl == &m_btnInv) {
        if (m_bSellMode == 0) {
            m_pGuiManager->GetHelpPanel()->SetHelpText(0x1fcd9);
        } else {
            m_pGuiManager->GetHelpPanel()->SetHelpText(0x1fcda);
        }
        return;
    }

    if (pControl == &m_btnExit) {
        m_pGuiManager->GetHelpPanel()->SetHelpText(0x1fcdb);
        return;
    }

    m_pGuiManager->GetHelpPanel()->SetHelpText("");
}
