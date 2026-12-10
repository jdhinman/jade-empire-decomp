// Function: je_game_005436c0
// Address:  0x005436c0 (1813 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:52:50.574Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005436c0
/*
 * Notes:
 * CGuiConfigureControls::UpdateState() (BioWare_GameLogic / UI key-binding configuration panel) advances the key-rebinding state machine and refreshes the prompt banner and 20-entry keybind list box.
 * 
 * Parameters & Key Struct Offsets:
 * - Implicit this pointer (ECX) points to CGuiConfigureControls.
 * - +0x00d4: CGuiListBox m_ListBox1 (size 0x54c; +0x38 m_nFlags bit 2 cleared on disable).
 * - +0x0620: CGuiListBox m_ListBox2 (size 0x54c; +0x38 m_nFlags, +0x51e short m_nSelectedIndex = panel offset +0x0b3e).
 * - +0x2d3c: CGuiText m_TextBox (status/prompt text control).
 * - +0x2d78: unsigned int m_nTimerDuration (set to 1500 ms = 0x5dc).
 * - +0x2d7c: unsigned long m_dwTimerStart (timestamp from winmm timeGetTime()).
 * - +0x2d80: CKeyConfig m_KeyConfig (GetKeyName(int) and GetKeyStrRef(const char*) lookup helpers).
 * - +0x6038: unsigned int m_nState (switch discriminant over values 0..6).
 * 
 * Algorithm & Side Effects:
 * - State 0: Advances m_nState to 1. If m_ListBox2.m_nSelectedIndex == 15, sets m_TextBox via STRREF 0x1fe88; otherwise fetches STRREF 0x1fe59 from g_pExoBase->m_pTlkTable (clearing m_bUseAlt before Fetch) and sets m_TextBox text.
 * - State 1: Advances m_nState to 2, sets timer duration to 1500 ms, and records timeGetTime().
 * - State 2: Advances m_nState to 3. States 3 and 4 perform no action.
 * - State 6 and State 5: Reset m_nState to 0, start a 1500 ms timer, disable both list boxes (SetEnabled(0) and clearing flag bit 2), update m_TextBox from STRREF 0x1fe5d (state 6) or 0x1fe5c (state 5), and refresh all 20 rows of m_ListBox2. For each non-null list item with a non-null virtual GetSubControl() (vtable slot +0x48): row 14 formats either the combined 3-key label via STRREF 0x1fe82 and sprintf (when keys 16 and 17 are not "-" via _stricmp and g_bDisableComboKeys is 0) or copies key 18 directly into a zeroed 128-byte stack buffer; row 15 assigns STRREF 0x1fe87; all other rows map index i >= 6 to i + 4 and resolve the key name to its STRREF.
 * 
 * Compiler & Codegen Notes:
 * - Compiled with MSVC 7.1 /O2 /GS /EHsc /G7 with an 8-byte aligned 0x110-byte stack frame protected by __security_cookie (due to the 128-byte char szBuf[128] buffer), a 7-entry direct jump table, and 10 C++ EH unwind states covering the 16-byte CTlkString locals (derived from 12-byte CExoString) and temporary CExoString arguments.
 * - Inline CTlkTable::GetString and CGuiListBox::SetSelectable helpers reproduce the single g_pExoBase->m_pTlkTable load and ESI-cached list box pointer across SetEnabled(0) and m_nFlags &= ~4.
 */

#include <stdio.h>
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    const char* CStr() const;
};

struct CTlkString : public CExoString {
    int m_nField0C;
};

struct CTlkTable {
    unsigned char m_pad00[0x0c];
    unsigned char m_bUseAlt;

    void Fetch(unsigned int nStrRef, CTlkString* pOut, int nArg3, int nArg4);
    void GetString(unsigned int nStrRef, CTlkString* pOut) {
        m_bUseAlt = 0;
        Fetch(nStrRef, pOut, 0, 1);
    }
};

struct CExoBase {
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CExoBase* g_pExoBase;
extern unsigned char g_bDisableComboKeys;

struct CGuiText {
    unsigned char m_pad00[0x3c];

    void SetText(const CExoString& sText);
    void SetTextByStrRef(unsigned int nStrRef);
};

struct CGuiKeyControl {
    unsigned char m_pad00[0x28c];
    CGuiText m_Text;
};

struct CGuiListItem {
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
    virtual CGuiKeyControl* GetSubControl();
};

struct CGuiListBox {
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags;          // +0x38
    unsigned char m_pad3C[0x4e2];
    short m_nSelectedIndex;         // +0x51e
    unsigned char m_pad520[0x2c];   // total size 0x54c

    void SetEnabled(int bEnabled);
    void SetSelectable(int bVal) {
        SetEnabled(bVal);
        m_nFlags &= ~4;
    }
    CGuiListItem* GetItem(int nIndex);
};

struct CKeyConfig {
    unsigned char m_pad00[0x100];

    const char* GetKeyName(int nIndex);
    unsigned int GetKeyStrRef(const char* szKeyName);
};

struct CGuiConfigureControls {
    unsigned char m_pad00[0xd4];
    CGuiListBox m_ListBox1;         // +0x00d4..+0x061f (0x54c)
    CGuiListBox m_ListBox2;         // +0x0620..+0x0b6b (0x54c; +0x51e = +0xb3e)
    unsigned char m_padB6C[0x21d0];
    CGuiText m_TextBox;             // +0x2d3c..+0x2d77 (0x3c)
    unsigned int m_nTimerDuration;  // +0x2d78
    unsigned long m_dwTimerStart;   // +0x2d7c
    CKeyConfig m_KeyConfig;         // +0x2d80..+0x2e7f
    unsigned char m_pad2E80[0x31b8];
    unsigned int m_nState;          // +0x6038

    void UpdateState();
};

void CGuiConfigureControls::UpdateState() {
    switch (m_nState) {
    case 0:
        m_nState = 1;
        if (m_ListBox2.m_nSelectedIndex == 15) {
            m_TextBox.SetTextByStrRef(0x1fe88);
        } else {
            CTlkString sText;
            g_pExoBase->m_pTlkTable->GetString(0x1fe59, &sText);
            m_TextBox.SetText(sText.CStr());
        }
        break;

    case 1:
        m_nState = 2;
        m_nTimerDuration = 1500;
        m_dwTimerStart = timeGetTime();
        break;

    case 2:
        m_nState = 3;
        break;

    case 6: {
        m_nState = 0;
        m_nTimerDuration = 1500;
        m_dwTimerStart = timeGetTime();
        m_ListBox1.SetSelectable(0);
        m_ListBox2.SetSelectable(0);

        CTlkString sPrompt;
        g_pExoBase->m_pTlkTable->GetString(0x1fe5d, &sPrompt);
        m_TextBox.SetText(sPrompt.CStr());

        for (int i = 0; i < 20; i++) {
            if (m_ListBox2.GetItem(i) && m_ListBox2.GetItem(i)->GetSubControl()) {
                CGuiKeyControl* pCtrl = m_ListBox2.GetItem(i)->GetSubControl();
                if (i == 14) {
                    char szBuf[128];
                    memset(szBuf, 0, sizeof(szBuf));
                    if (_stricmp(m_KeyConfig.GetKeyName(16), "-") != 0 &&
                        _stricmp(m_KeyConfig.GetKeyName(17), "-") != 0 &&
                        !g_bDisableComboKeys) {
                        CTlkString sFmt;
                        g_pExoBase->m_pTlkTable->GetString(0x1fe82, &sFmt);
                        sprintf(szBuf, sFmt.CStr(),
                            m_KeyConfig.GetKeyName(18),
                            m_KeyConfig.GetKeyName(17),
                            m_KeyConfig.GetKeyName(16));
                    } else {
                        strcpy(szBuf, m_KeyConfig.GetKeyName(18));
                    }
                    pCtrl->m_Text.SetText(szBuf);
                } else if (i == 15) {
                    pCtrl->m_Text.SetTextByStrRef(0x1fe87);
                } else {
                    int nKeyIdx = (i >= 6) ? (i + 4) : i;
                    pCtrl->m_Text.SetTextByStrRef(m_KeyConfig.GetKeyStrRef(m_KeyConfig.GetKeyName(nKeyIdx)));
                }
            }
        }
        break;
    }

    case 5: {
        m_nState = 0;
        m_nTimerDuration = 1500;
        m_dwTimerStart = timeGetTime();
        m_ListBox1.SetSelectable(0);
        m_ListBox2.SetSelectable(0);

        CTlkString sPrompt;
        g_pExoBase->m_pTlkTable->GetString(0x1fe5c, &sPrompt);
        m_TextBox.SetText(sPrompt.CStr());

        for (int i = 0; i < 20; i++) {
            if (m_ListBox2.GetItem(i) && m_ListBox2.GetItem(i)->GetSubControl()) {
                CGuiKeyControl* pCtrl = m_ListBox2.GetItem(i)->GetSubControl();
                if (i == 14) {
                    char szBuf[128];
                    memset(szBuf, 0, sizeof(szBuf));
                    if (_stricmp(m_KeyConfig.GetKeyName(16), "-") != 0 &&
                        _stricmp(m_KeyConfig.GetKeyName(17), "-") != 0 &&
                        !g_bDisableComboKeys) {
                        CTlkString sFmt;
                        g_pExoBase->m_pTlkTable->GetString(0x1fe82, &sFmt);
                        sprintf(szBuf, sFmt.CStr(),
                            m_KeyConfig.GetKeyName(18),
                            m_KeyConfig.GetKeyName(17),
                            m_KeyConfig.GetKeyName(16));
                    } else {
                        strcpy(szBuf, m_KeyConfig.GetKeyName(18));
                    }
                    pCtrl->m_Text.SetText(szBuf);
                } else if (i == 15) {
                    pCtrl->m_Text.SetTextByStrRef(0x1fe87);
                } else {
                    int nKeyIdx = (i >= 6) ? (i + 4) : i;
                    pCtrl->m_Text.SetTextByStrRef(m_KeyConfig.GetKeyStrRef(m_KeyConfig.GetKeyName(nKeyIdx)));
                }
            }
        }
        break;
    }
    }
}
