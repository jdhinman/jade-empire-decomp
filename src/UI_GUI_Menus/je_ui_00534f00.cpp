// Function: je_ui_00534f00
// Address:  0x00534f00 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:58:12.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534f00
/*
 * Notes:
 * Updates the silver/currency label on the store GUI panel using a localized format string from dialog.tlk. It retrieves the global CTlkTable pointer from g_pGameApp+0xbc and fetches StrRef 0x1d268 (119400) with flags (1, 0), receiving a 12-byte CExoString via hidden sret stack space (SEH state 0). It then reads the integer silver count from this+0x5c4, constructs a second CExoString sOut (SEH state 1), and calls the cdecl variadic CExoString::Format(sFmt.CStr(), nSilver) to render the formatted text. Finally, it passes sOut to the label control at this+0x3004 and destroys both strings in reverse order. Modders can edit StrRef 0x1d268 in dialog.tlk to customize the store currency display format.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    CExoString();
    ~CExoString();
    const char* CStr() const;
    void Format(const char* szFmt, ...);

    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CTlkTable {
public:
    CExoString GetString(uint32_t nStrRef, int32_t bParam2, int32_t bParam3);
};

struct CGameApp {
    uint8_t m_pad00[0xbc];
    CTlkTable* m_pTlkTable;
};

extern CGameApp* g_pGameApp;
inline CGameApp* GetGameApp() { return g_pGameApp; }

class CGuiLabel {
public:
    void SetText(const CExoString& sText);
    uint32_t m_pad00;
};

class CGuiStorePanel {
public:
    uint8_t m_pad00[0x5c4];
    int32_t m_nSilver5C4;
    uint8_t m_pad5C8[0x2a3c];
    CGuiLabel m_lblSilver3004;

    void UpdateSilverDisplay();
};

void CGuiStorePanel::UpdateSilverDisplay() {
    CTlkTable* pTlk = g_pGameApp->m_pTlkTable;
    CExoString sFmt = pTlk->GetString(0x1d268, 1, 0);
    int32_t nSilver = m_nSilver5C4;
    CExoString sOut;
    sOut.Format(sFmt.CStr(), nSilver);
    m_lblSilver3004.SetText(sOut);
}
