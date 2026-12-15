// Function: je_ui_00525b10
// Address:  0x00525b10 (440 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:44:40.666Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525b10
/*
 * Notes:
 * CDebugPanelMenu::OnExecuteTrueCommand (UI_GUI_Menus.cpp, layout "debugpanel") is a GUI event callback that confirms/enables the currently selected debug panel entry.
 * 
 * Parameters & Layout:
 * - this (ECX): CDebugPanelMenu: +0x4b4 CGuiListBox m_lsChoices, +0x9d2 short m_nSelectedIndex, +0xa00/+0xa04 int m_nSavedPauseState/m_nSavedPauseFlags, +0xa08 CExoString m_sIniFilePath.
 * - nControlId ([esp+0x44]): unused control ID; nEventType ([esp+0x48]): must be > 0 to execute.
 * 
 * Algorithm & Side Effects:
 * When nEventType > 0 and m_nSelectedIndex >= 0, it fetches the selected CGuiListItem via m_lsChoices.GetItem, obtains its text holder (vtable +0x48), and copies the CExoString at +0x28c into sSection. It reads the "command" key from m_sIniFilePath under sSection via the cdecl INI helper; if sSection contains "t/f", it appends " 1" to sCommand (retail builds omit console dispatch). Finally, if g_pClientExoApp->m_pGuiManager->m_pDebugPanel (+0xb4 -> +0x78) is non-null, it closes it via vtable +0x44 (arg 0), clears the pointer, and restores the saved pause state via SetPauseState.
 * 
 * Codegen:
 * 12-byte CExoString with non-trivial ctor/dtor produces SEH states 0..5 across 2 locals and 2 temporaries. Sign-extending m_nSelectedIndex into a local int and using implicit const char* conversions match all 115 instructions exactly.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocId;

    CExoString();
    CExoString(const char* pText);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
    int Find(const CExoString& sSub) const;
};

struct CGuiTextHolder {
    unsigned char m_pad000[0x28c];
    CExoString m_sText;
};

class CGuiListItem {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual CGuiTextHolder* GetTextHolder();
};

class CGuiListBox {
public:
    unsigned char m_pad000[0x4fc];
    CGuiListItem* GetItem(int nIndex);
};

class CGuiPanel {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void ClosePanel(int bImmediate);
};

class CGuiManager {
public:
    unsigned char m_pad000[0x78];
    CGuiPanel* m_pDebugPanel;
};

class CClientExoApp {
public:
    unsigned char m_pad000[0xb4];
    CGuiManager* m_pGuiManager;

    void SetPauseState(int nPauseState, int nPauseFlags);
};

extern CClientExoApp* g_pClientExoApp;

void __cdecl ReadDebugIniValue(
    CExoString* pOutValue,
    CExoString* pIniPath,
    CExoString* pSection,
    const CExoString& sKey,
    int bStripQuotes);

class CDebugPanelMenu {
public:
    unsigned char m_pad000[0x4b4];
    CGuiListBox m_lsChoices;
    unsigned char m_pad9b0[0x22];
    short m_nSelectedIndex;
    unsigned char m_pad9d4[0x2c];
    int m_nSavedPauseState;
    int m_nSavedPauseFlags;
    CExoString m_sIniFilePath;

    void OnExecuteTrueCommand(int nControlId, int nEventType);
};

void CDebugPanelMenu::OnExecuteTrueCommand(int nControlId, int nEventType) {
    CExoString sSection;
    CExoString sCommand;

    if (nEventType > 0) {
        int nSelected = m_nSelectedIndex;
        if (nSelected >= 0) {
            CGuiListItem* pItem = m_lsChoices.GetItem(nSelected);
            if (pItem != 0) {
                sSection = pItem->GetTextHolder()->m_sText;
                ReadDebugIniValue(&sCommand, &m_sIniFilePath, &sSection, "command", 1);

                if (sSection.Find("t/f") != -1) {
                    sCommand = sCommand + " 1";
                }

                CGuiManager* pGuiMgr = g_pClientExoApp->m_pGuiManager;
                if (pGuiMgr->m_pDebugPanel != 0) {
                    pGuiMgr->m_pDebugPanel->ClosePanel(0);
                    pGuiMgr->m_pDebugPanel = 0;
                }

                g_pClientExoApp->SetPauseState(m_nSavedPauseState, m_nSavedPauseFlags);
            }
        }
    }
}
