// Function: je_crt_00556d50
// Address:  0x00556d50 (284 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:29:29.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556d50
/*
 * Notes:
 * ShowSystemErrorDialog (0x00556D50, __cdecl, 2 stack args) resets and opens GUI panel 7 (the system error message dialog), formats a localized TLK message using custom token 0, and displays the modal dialog.
 * 
 * Parameters & Key Offsets:
 * - nErrorCode ([esp+0x2C]): error category code switched over cases 1..4.
 * - nTokenValue ([esp+0x30]): value passed to CTlkTable::SetCustomToken(0, nTokenValue) (0x0065B170).
 * - g_pAppManager->m_pGuiManager (+0xB4): manages panel 7 via GetPanel (0x0055D9F0), ClosePanel (0x005613A0), and OpenPanel(7, 0) (0x005653B0).
 * - g_pExoBase->m_pTlkTable (+0x10): global CTlkTable with m_bUseAlternate at +0x0C and FetchString (0x0065A180).
 * 
 * Algorithm & Compiler Codegen:
 * 1. If panel 7 is already open, closes it, then opens panel 7 (flags=0) and retrieves pDialog.
 * 2. If pDialog is non-null, constructs a 16-byte CExoTlkString (12-byte CExoString base + 4-byte m_nStrRef, accounting for the 0x14-byte local frame) under fs:0 SEH, sets custom token 0, and switches nErrorCode across cases 1..4 (a 4-entry jump table at 0x00556E5C whose entries all tail-merge to 0x00556DF9, fetching StrRef 0x1620).
 * 3. Passes sMessage by value (copy-constructed as 12-byte CExoString via 0x00653540) to SetMessageText (0x00533BA0) and calls ShowDialog(1) (0x00533C00).
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nLanguageId;

    CExoString();
    CExoString(const CExoString& sOther);
    ~CExoString();
};

class CExoTlkString : public CExoString {
public:
    uint32_t m_nStrRef;
};

class CTlkTable {
public:
    uint8_t m_pad00[0x0c];
    uint8_t m_bUseAlternate;
    uint8_t m_pad0d[0x03];

    void FetchString(int32_t nStrRef, CExoString& sOut, int32_t bProcessTokens, int32_t bUseGender);
    void SetCustomToken(int32_t nTokenIndex, int32_t nTokenValue);

    void GetString(int32_t nStrRef, CExoString& sOut, int32_t bProcessTokens, int32_t bUseGender) {
        m_bUseAlternate = 0;
        FetchString(nStrRef, sOut, bProcessTokens, bUseGender);
    }
};

class CExoBase {
public:
    uint8_t m_pad00[0x10];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlkTable() {
        return m_pTlkTable;
    }
};

extern CExoBase* g_pExoBase;

class CGuiMessageDialog {
public:
    void SetMessageText(CExoString sMessage);
    void ShowDialog(int32_t bModal);
};

class CGuiManager {
public:
    CGuiMessageDialog* GetPanel(int32_t nPanelId);
    void ClosePanel(int32_t nPanelId);
    void OpenPanel(int32_t nPanelId, int32_t nFlags);
};

class CAppManager {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() {
        return m_pGuiManager;
    }
};

extern CAppManager* g_pAppManager;

void __cdecl ShowSystemErrorDialog(int32_t nErrorCode, int32_t nTokenValue) {
    if (g_pAppManager->m_pGuiManager->GetPanel(7)) {
        g_pAppManager->m_pGuiManager->ClosePanel(7);
    }
    g_pAppManager->m_pGuiManager->OpenPanel(7, 0);

    CGuiMessageDialog* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
    if (pDialog != 0) {
        CExoTlkString sMessage;
        g_pExoBase->GetTlkTable()->SetCustomToken(0, nTokenValue);

        switch (nErrorCode) {
        case 1:
            g_pExoBase->GetTlkTable()->GetString(0x1620, sMessage, 1, 1);
            break;
        case 2:
            g_pExoBase->GetTlkTable()->GetString(0x1620, sMessage, 1, 1);
            break;
        case 3:
            g_pExoBase->GetTlkTable()->GetString(0x1620, sMessage, 1, 1);
            break;
        case 4:
            g_pExoBase->GetTlkTable()->GetString(0x1620, sMessage, 1, 1);
            break;
        }

        pDialog->SetMessageText(sMessage);
        pDialog->ShowDialog(1);
    }
}
