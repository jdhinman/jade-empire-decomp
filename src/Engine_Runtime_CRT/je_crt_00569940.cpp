// Function: je_crt_00569940
// Address:  0x00569940 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:32:23.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569940
/*
 * Notes:
 * UI screen transition/action handler triggered when nCount > 0. It formats a configuration/tutorial key into a local CExoString and queries g_pCfg->GetInt(sKey). If the value is not 3, it writes (1, 1, 1) via SetInt, activates/prepares panel 0x67 via m_pSub28->V00()->Method38(0x67, 0), and fades panel 0x67 with duration 1.5f (0x3fc00000) and flag 1; otherwise it fades panel 0x67 with duration 0.25f (0x3e800000) and flag 1. Finally it sets state flag m_n1268 (+0x1268) to 1. Modders tweaking UI transition speeds can adjust the 1.5f and 0.25f fade durations.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

void __cdecl FormatString(CExoString* psOut, const char* szFmt);

struct CConfig {
    int32_t GetInt(const CExoString& sKey);
    void SetInt(const CExoString& sKey, int32_t a, int32_t b, int32_t c);
};

extern CConfig* g_pCfg;

struct CPanel {
    void Fade(float fTime, int32_t nFlag);
};

struct CHelper {
    void Method38(int32_t nId, int32_t nFlag);
    CPanel* Method44(int32_t nId);
};

struct CSub28 {
    virtual CHelper* V00();
};

struct CScreen {
    char m_pad0[0x28];
    CSub28* m_pSub28;
    char m_pad2C[0x1268 - 0x2c];
    int32_t m_n1268;

    void OnAction(int32_t nUnused, int32_t nCount);
};

void CScreen::OnAction(int32_t nUnused, int32_t nCount) {
    if (nCount > 0) {
        CExoString sKey;
        FormatString(&sKey, "fmt");
        if (g_pCfg->GetInt(sKey) != 3) {
            g_pCfg->SetInt(sKey, 1, 1, 1);
            m_pSub28->V00()->Method38(0x67, 0);
            CHelper* pHelper = m_pSub28->V00();
            CPanel* pPanel = pHelper->Method44(0x67);
            pPanel->Fade(1.5f, 1);
        } else {
            m_pSub28->V00()->Method38(0x67, 0);
            CHelper* pHelper = m_pSub28->V00();
            CPanel* pPanel = pHelper->Method44(0x67);
            pPanel->Fade(0.25f, 1);
        }
        m_n1268 = 1;
    }
}
