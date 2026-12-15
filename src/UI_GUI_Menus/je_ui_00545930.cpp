// Function: je_ui_00545930
// Address:  0x00545930 (637 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:14:29.519Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00545930
/*
 * Notes:
 * Refreshes displayed key-binding labels in the Jade Empire controls options menu (`CGuiControlsPanel::RefreshKeyMappings`, 637 bytes at 0x00545930, SEH + `/GS`).
 * 
 * Layout and globals:
 * - `this` (`CGuiControlsPanel*`): `m_listBox` (`+0x620`), `m_nControlCount` (`+0xb10`), `m_keyMap` (`+0x2d80`), `m_anKeyCodes` (`+0x3054`).
 * - `g_pAppManager` (`0x76c588`): `m_pTlkTable` at `+0x10` (alt flag at `+0x0c`).
 * - `g_bGamepadMode` (`0x76d738`): disables multi-key combo formatting when non-zero.
 * 
 * Algorithm and modding hooks:
 * - Loops `i` from `0` to `m_nControlCount - 1`, mapping `i >= 6` to `i + 4` and caching `GetKeyCode(action)` in `m_anKeyCodes[action]`.
 * - Row `14` uses a 128-byte buffer: if actions `16` and `17` are not `"-"` and `!g_bGamepadMode`, fetches StrRef `0x1fe82` via `CTlkTable::Fetch` and formats keys `18`, `17`, `16` with `sprintf`; else copies key `18` and updates label text.
 * - Row `15` sets StrRef `0x1fe87`; other rows map key names to StrRefs via `GetKeyStrRef`.
 * 
 * Codegen (MSVC 7.1 `/O2 /GS /EHsc`):
 * - `memset(szBuf, 0, 128)` triggers `and esp, -8`, `rep stosd`, and cookie check; 16-byte `CTlkString` + 12-byte `CExoString` match the `0xb8` frame.
 */

#include <string.h>
#include <stdio.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nLength;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();
    const char* CStr() const;
};

class CTlkString : public CExoString {
public:
    unsigned long m_nFlags;
};

class CTlkTable {
public:
    unsigned char m_pad00[0x0c];
    unsigned char m_bUseAlt;

    void Fetch(unsigned long nStrRef, CTlkString& sOut, int bParam2, int bParam3);
};

class CAppManager {
public:
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CAppManager* g_pAppManager;
extern bool g_bGamepadMode;

class CGuiTextField {
public:
    void SetText(const CExoString& sText);
    void SetStrRef(unsigned long nStrRef);
};

class CGuiControl {
public:
    unsigned char m_pad00[0x28c];
    CGuiTextField m_textField;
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
    virtual CGuiControl* GetLabelControl();
};

class CGuiListBox {
public:
    CGuiListItem* GetItem(int nIndex);
};

class CInputKeyMap {
public:
    int GetKeyCode(int nAction);
    const char* GetKeyName(int nAction);
    unsigned long GetKeyStrRef(const char* szKeyName);
};

class CGuiControlsPanel {
public:
    unsigned char m_pad00[0x620];
    CGuiListBox m_listBox;
    unsigned char m_pad621[0xb10 - 0x620 - 1];
    int m_nControlCount;
    unsigned char m_padB14[0x2d80 - 0xb14];
    CInputKeyMap m_keyMap;
    unsigned char m_pad2D81[0x3054 - 0x2d80 - 1];
    int m_anKeyCodes[32];

    void RefreshKeyMappings(int nParam0, int nParam1);
};

void CGuiControlsPanel::RefreshKeyMappings(int nParam0, int nParam1) {
    for (int i = 0; i < m_nControlCount; ++i) {
        m_anKeyCodes[(i >= 6) ? (i + 4) : i] = m_keyMap.GetKeyCode((i >= 6) ? (i + 4) : i);

        if (i == 14) {
            char szBuf[128];
            memset(szBuf, 0, sizeof(szBuf));
            if (_stricmp(m_keyMap.GetKeyName(16), "-") != 0 &&
                _stricmp(m_keyMap.GetKeyName(17), "-") != 0 &&
                !g_bGamepadMode) {
                CTlkString sFormat;
                CTlkTable* pTlk = g_pAppManager->m_pTlkTable;
                pTlk->m_bUseAlt = 0;
                pTlk->Fetch(0x1fe82, sFormat, 0, 1);
                sprintf(szBuf, sFormat.CStr(),
                    m_keyMap.GetKeyName(18),
                    m_keyMap.GetKeyName(17),
                    m_keyMap.GetKeyName(16));
            } else {
                strcpy(szBuf, m_keyMap.GetKeyName(18));
            }

            CExoString sText(szBuf);
            CGuiControl* pCtrl = m_listBox.GetItem(14)->GetLabelControl();
            pCtrl->m_textField.SetText(sText);
        } else if (i == 15) {
            CGuiControl* pCtrl = m_listBox.GetItem(i)->GetLabelControl();
            pCtrl->m_textField.SetStrRef(0x1fe87);
        } else {
            int nMapped = (i >= 6) ? (i + 4) : i;
            CGuiControl* pCtrl = m_listBox.GetItem(i)->GetLabelControl();
            pCtrl->m_textField.SetStrRef(
                m_keyMap.GetKeyStrRef(m_keyMap.GetKeyName(nMapped)));
        }
    }
}
