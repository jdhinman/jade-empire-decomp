// Function: je_ui_005343b0
// Address:  0x005343b0 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:29:57.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005343b0
/*
 * Notes:
 * CGuiQuotaPanel::UpdateQuotaLabel formats and displays a remaining-versus-maximum counter (such as available slots or points) on the GUI label at offset +0x31f4. It fetches TLK format string 0x1f979 (129401) from g_pApp->m_pTlkTable (+0xbc) into a stack CExoString under EH state 0. If the backing quota object at +0x323c (m_pObj323C) is non-null, it reads GetMax() and GetUsed() and computes nRem = max(nMax - nUsed, 0) using a branchless sign-bit mask (sets al; sub eax, 1; and eax, ecx); otherwise both values default to 0. It then constructs sOut (EH state 1), formats it with sOut.Format(sFmt.CStr(), nRem, nMax), updates m_lbl31F4 via SetText, and destroys both strings. Modders editing TLK string 129401 must keep two integer format specifiers (%d, %d) matching (nRem, nMax).
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    const char* CStr();
    void Format(const char* szFmt, ...);
};

class CTlkTable {
public:
    CExoString GetString(int32_t nStrRef, int32_t a, int32_t b);
};

class CApp {
public:
    uint8_t m_pad00[0xbc];
    CTlkTable* m_pTlkTable;
};

extern CApp* g_pApp;

class CQuotaObj {
public:
    int32_t GetMax();
    int32_t GetUsed();
};

class CGuiLabel {
public:
    uint32_t m_pad;
    void SetText(const CExoString& sText);
};

class CGuiQuotaPanel {
public:
    uint8_t m_pad00[0x31f4];
    CGuiLabel m_lbl31F4;
    uint8_t m_pad31F8[0x44];
    CQuotaObj* m_pObj323C;

    void UpdateQuotaLabel();
};

void CGuiQuotaPanel::UpdateQuotaLabel() {
    CTlkTable* pTlk = g_pApp->m_pTlkTable;
    CExoString sFmt = pTlk->GetString(0x1f979, 1, 0);
    int32_t nMax = 0;
    int32_t nRem = 0;
    if (m_pObj323C != 0) {
        nMax = m_pObj323C->GetMax();
        int32_t nDiff = nMax - m_pObj323C->GetUsed();
        nRem = (nDiff < 0) ? 0 : nDiff;
    }
    CExoString sOut;
    sOut.Format(sFmt.CStr(), nRem, nMax);
    m_lbl31F4.SetText(sOut);
}
