// Function: je_crt_004121c0
// Address:  0x004121c0 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:08:20.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004121c0
/*
 * Notes:
 * Loading screen / transition handler that displays GUI panel 0x41 (a splash or loading screen panel) for a single rendered frame. It first clears the engine subsystem at g_pEngine+0xDC with (-1, 0), opens GUI panel 0x41 via g_pEngine->m_pGuiMgr (+0xB4), obtains the resource name string from this->GetName() (0x00412170), converts it to a 16-byte CResRef, and assigns it to panel 0x41 subobject +0x10A0 while clearing +0x1090. It then sets the engine loading/render flag at g_pEngine+0xED48 to 1, invokes the frame render function (0x004A34D0) with (0, 1), closes panel 0x41, clears +0xED48, resets the global UI/input state object (0x0051C2E0), notifies the application object (0x0040B840), and returns 1. Modders customizing loading screens can hook 0x00412170 or inspect GUI panel ID 0x41.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    ~CExoString();
};

struct CResRef {
    uint32_t m_a[4];

    CResRef(const CExoString& rStr);
};

struct CSub10A0 {
    void SetResRef(const CResRef& rRef);
};

struct CPanel {
    char m_pad0[0x1090];
    int32_t m_n1090;
    char m_pad1094[0x0c];
    CSub10A0 m_sub10A0;

    void SetResRef(const CExoString& rStr) {
        CResRef resRef(rStr);
        m_sub10A0.SetResRef(resRef);
    }
};

struct CGuiMgr {
    void OpenPanel(int32_t nId, int32_t nFlag);
    CPanel* GetPanel(int32_t nId);
    void ClosePanel(int32_t nId);
};

struct CSubDC {
    void Clear(int32_t a, int32_t b);
};

struct CEngine {
    char m_pad0[0xb4];
    CGuiMgr* m_pGuiMgr;
    char m_padB8[0x24];
    CSubDC m_subDC;
    char m_padE0[0xec68];
    int32_t m_nED48;
};

struct CGlobalObj {
    int32_t m_n00;
    void Reset();
};

struct CApp {
    void Notify();
};

extern CEngine* g_pEngine;
extern CGlobalObj g_globalObj;
extern CApp* g_pApp;
extern void __cdecl RenderFrame(int32_t a, int32_t b);

struct CLoadHandler {
    CExoString GetName();
    int32_t OnLoad();
};

int32_t CLoadHandler::OnLoad() {
    g_pEngine->m_subDC.Clear(-1, 0);
    g_pEngine->m_pGuiMgr->OpenPanel(0x41, 0);
    g_pEngine->m_pGuiMgr->GetPanel(0x41)->SetResRef(GetName());
    g_pEngine->m_pGuiMgr->GetPanel(0x41)->m_n1090 = 0;
    g_pEngine->m_nED48 = 1;
    RenderFrame(0, 1);
    g_pEngine->m_pGuiMgr->ClosePanel(0x41);
    g_pEngine->m_nED48 = 0;
    g_globalObj.Reset();
    g_pApp->Notify();
    return 1;
}
