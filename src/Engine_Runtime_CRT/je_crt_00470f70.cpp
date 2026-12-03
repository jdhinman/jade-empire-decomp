// Function: je_crt_00470f70
// Address:  0x00470f70 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:31:40.113Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00470f70
/*
 * Notes:
 * CMessageHelper::ShowGuiMessage opens GUI panel ID 0x50 (80) and displays a text message passed by value as a 12-byte CExoString. It installs an EH guard at state 0 to ensure the by-value CExoString parameter is properly destroyed on unwind, then dereferences the GUI manager at offset +0xb4 of g_pApp to call OpenPanel(0x50, 0) followed by GetPanel(0x50). It copy-constructs sMsg directly into the outgoing stack argument slot and invokes SetMessage(sMsg) on the returned panel pointer. Finally, it resets the EH state to -1, destroys the incoming CExoString parameter, and returns with ret 0xc. Modders customizing in-game popup notifications or panel 0x50 text can hook ShowGuiMessage or SetMessage to intercept or reformat displayed strings.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(const CExoString& rhs);
    ~CExoString();
};

class CGuiPanel {
public:
    void SetMessage(CExoString sMsg);
};

class CGuiMgr {
public:
    void OpenPanel(int32_t nPanelId, int32_t flag);
    CGuiPanel* GetPanel(int32_t nPanelId);
};

class CApp {
public:
    uint8_t m_pad00[0xb4];
    CGuiMgr* m_pGuiMgr;
};

extern CApp* g_pApp;

class CMessageHelper {
public:
    void ShowGuiMessage(CExoString sMsg);
};

void CMessageHelper::ShowGuiMessage(CExoString sMsg) {
    g_pApp->m_pGuiMgr->OpenPanel(0x50, 0);
    CGuiPanel* pPanel = g_pApp->m_pGuiMgr->GetPanel(0x50);
    pPanel->SetMessage(sMsg);
}
