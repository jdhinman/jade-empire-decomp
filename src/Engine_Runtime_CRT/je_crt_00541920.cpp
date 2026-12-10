// Function: je_crt_00541920
// Address:  0x00541920 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:59:21.481Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541920
/*
 * Notes:
 * CControlMenuPanel::UpdateControlPanel updates the panel's availability bitflag and synchronizes its UI layout whenever the active input device switches between keyboard/mouse and gamepad. Parameters: implicit this pointer in ecx and frame tick argument nDeltaTime (__thiscall, ret 0x4). First, if global g_bLastGamepadActive (0x76cbe8) is non-zero, it retrieves the active server module from g_pAppManager->m_pServerExoApp->GetModule() (0x424700); if the module exists and its m_bRestrictedMode field (+0x588) is 0, it sets bit 1 (0x2) in m_nPanelFlags (+0x1674), otherwise it clears bit 1 (&= ~0x2). Next it checks whether g_pExoGlobals->m_pInputConfig (+0x10)->m_nInputDeviceMode (+0x4c) equals 1, and if that boolean differs from g_bLastGamepadActive, invokes RefreshInputLayout (0x541740). Finally it delegates to CBaseMenuPanel::OnUpdatePanel(nDeltaTime) (0x51b920).
 */

struct CServerModule {
    unsigned int m_pad00[354];
    int m_bRestrictedMode;
};

struct CServerExoApp {
    CServerModule* GetModule();
};

struct CAppManager {
    unsigned int m_pad00[40];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CInputConfig {
    unsigned int m_pad00[19];
    int m_nInputDeviceMode;
};

struct CExoGlobals {
    unsigned int m_pad00[4];
    CInputConfig* m_pInputConfig;
};

extern CExoGlobals* g_pExoGlobals;
extern int g_bLastGamepadActive;

struct CBaseMenuPanel {
    void OnUpdatePanel(int nDeltaTime);
};

struct CControlMenuPanel : CBaseMenuPanel {
    unsigned int m_pad00[1437];
    unsigned int m_nPanelFlags;

    void RefreshInputLayout(int bUseGamepad);
    void UpdateControlPanel(int nDeltaTime);
};

void CControlMenuPanel::UpdateControlPanel(int nDeltaTime) {
    if (g_bLastGamepadActive != 0) {
        CServerModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
        if (pModule != 0 && pModule->m_bRestrictedMode == 0) {
            m_nPanelFlags |= 2;
        } else {
            m_nPanelFlags &= ~2;
        }
    }
    int bIsGamepad = (g_pExoGlobals->m_pInputConfig->m_nInputDeviceMode == 1);
    if (bIsGamepad != g_bLastGamepadActive) {
        RefreshInputLayout(bIsGamepad);
    }
    CBaseMenuPanel::OnUpdatePanel(nDeltaTime);
}
