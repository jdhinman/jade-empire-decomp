// Function: je_crt_00563730
// Address:  0x00563730 (820 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:57:33.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563730
/*
 * Notes:
 * Subsystem & Role:
 * CGuiInGamePlayerDeath::CGuiInGamePlayerDeath(CGuiInGame* pInGame) constructs the in-game player death overlay panel loaded from the GUI resource "lti_playerdeath" (Engine_Runtime_CRT / Aurora GUI layer).
 * 
 * Parameters & Key Struct Layout:
 * - `this` (CGuiInGamePlayerDeath*, size >= 0xd00): inherits from CGuiPanel (size 0xd4, vtable overwritten at +0x0) and embeds five GUI controls: m_labelDeath (+0xd4, CGuiLabel, 0x1f0 bytes; inner CGuiTextField at +0x1b8 -> +0x28c), m_labelDead (+0x2c4, CGuiLabel), m_btnLoad (+0x4b4, CGuiButton, 0x2c4 bytes; inner CGuiFadeAnimation at +0x54 -> +0x508), m_btnReload (+0x778, CGuiButton; fade animation at +0x7cc), and m_btnQuit (+0xa3c, CGuiButton).
 * - `pInGame` (CGuiInGame*): exposes m_pGuiRoot at +0x8c, which points to m_pFadeOverlay at +0x1a8 with its fade animation subobject at +0x80.
 * - `g_pAppManager->m_pClientExoApp` (+0xa0): provides m_nPlayerDeathStrRef at +0x148 and m_sLastSaveName (12-byte CExoString) at +0x328.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs the base CGuiPanel and all five child controls, loads "lti_playerdeath", and binds LabelDeath, Ldead, ButtonLoad, ButtonReload, and ButtonQuit.
 * 2. Registers click (5), confirm/gamepad (41), and focus (29) callbacks on the three buttons.
 * 3. Switches the in-game overlay state to 106, starts a screen fade-in from 0.0 to 1.0 (rate 0.05, duration 0.5), focuses ButtonReload, and unpauses the client app.
 * 4. If m_sLastSaveName is empty (""), dims ButtonLoad and ButtonReload from alpha 1.0 to 0.4 over 2.0 seconds (rate -0.1) to indicate no savegame is available.
 * 5. Refreshes layout, applies a custom death message string reference to LabelDeath if m_nPlayerDeathStrRef != -1, and makes the panel visible.
 * 
 * Compiler Codegen Notes:
 * Passing string literals via implicit CResRef/CExoString conversion to LoadLayout/BindControl causes MSVC 7.1 (/O2 /EHsc) to reload the temporary stack slot with `lea` rather than reusing `eax` from the constructor return, while preserving the exact 20-byte frame (this + shared 16-byte temp slot) and 11-state SEH unwind table. Caching g_pAppManager->m_pClientExoApp in a local pointer before checking m_sLastSaveName emits `mov eax, [eax+0xa0]; lea ecx, [eax+0x328]` instead of `mov ecx; add ecx`.
 */

#include <stddef.h>

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

class CResRef {
public:
    char m_resRef[16];
    CResRef(const char* szName);
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* szSource);
    ~CExoString();
    int operator==(const char* szOther) const;
};

class CGuiFadeAnimation {
public:
    void StartFade(float fStartAlpha, float fEndAlpha, float fRate, float fDuration, int nMode, int bActive);
};

class CGuiTextField {
public:
    void SetStrRef(int nStrRef);
};

class CGuiControl {
public:
    int m_nPad0[21];
    CGuiFadeAnimation m_fadeAnim;
};

class CGuiLabel {
public:
    int m_nPad0[110];
    CGuiTextField m_textField;
    int m_nPad1[13];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiPanel;

typedef void (*GuiEventCallback)(CGuiPanel* pPanel);

class CGuiButton {
public:
    int m_nPad0[21];
    CGuiFadeAnimation m_fadeAnim;
    int m_nPad1[155];

    CGuiButton();
    ~CGuiButton();
    void RegisterCallback(int nEventType, CGuiPanel* pOwner, GuiEventCallback pCallback);
};

class CGuiFadeOverlay {
public:
    int m_nPad0[32];
    CGuiFadeAnimation m_fadeAnim;
};

class CGuiRoot {
public:
    int m_nPad0[106];
    CGuiFadeOverlay* m_pFadeOverlay;
};

class CGuiInGame {
public:
    int m_nPad0[35];
    CGuiRoot* m_pGuiRoot;

    void SetOverlayState(int nState, int bForce);
};

class CGuiPanel {
public:
    int m_nPad0[52];

    CGuiPanel(CGuiInGame* pInGame);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sControlName, int bRequired);
    void SetFocusedControl(void* pControl, int bImmediate);
    void RefreshLayout();
    void SetVisible(int bVisible);
};

class CClientExoApp {
public:
    int m_nPad0[82];
    int m_nPlayerDeathStrRef;
    int m_nPad1[119];
    CExoString m_sLastSaveName;

    void SetGamePaused(int bPaused);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

extern void OnLoadButtonActivated(CGuiPanel* pPanel);
extern void OnReloadButtonActivated(CGuiPanel* pPanel);
extern void OnQuitButtonActivated(CGuiPanel* pPanel);
extern void OnDeathMenuButtonFocus(CGuiPanel* pPanel);

class CGuiInGamePlayerDeath : public CGuiPanel {
public:
    CGuiLabel m_labelDeath;
    CGuiLabel m_labelDead;
    CGuiButton m_btnLoad;
    CGuiButton m_btnReload;
    CGuiButton m_btnQuit;

    CGuiInGamePlayerDeath(CGuiInGame* pInGame);
    virtual ~CGuiInGamePlayerDeath();
};

CGuiInGamePlayerDeath::CGuiInGamePlayerDeath(CGuiInGame* pInGame)
    : CGuiPanel(pInGame)
{
    LoadLayout("lti_playerdeath");
    BindControl(&m_labelDeath, "LabelDeath", 1);
    BindControl(&m_labelDead, "Ldead", 1);
    BindControl(&m_btnLoad, "ButtonLoad", 1);
    BindControl(&m_btnReload, "ButtonReload", 1);
    BindControl(&m_btnQuit, "ButtonQuit", 1);

    m_btnLoad.RegisterCallback(5, this, OnLoadButtonActivated);
    m_btnLoad.RegisterCallback(41, this, OnLoadButtonActivated);
    m_btnLoad.RegisterCallback(29, this, OnDeathMenuButtonFocus);

    m_btnReload.RegisterCallback(5, this, OnReloadButtonActivated);
    m_btnReload.RegisterCallback(41, this, OnReloadButtonActivated);
    m_btnReload.RegisterCallback(29, this, OnDeathMenuButtonFocus);

    m_btnQuit.RegisterCallback(5, this, OnQuitButtonActivated);
    m_btnQuit.RegisterCallback(41, this, OnQuitButtonActivated);
    m_btnQuit.RegisterCallback(29, this, OnDeathMenuButtonFocus);

    pInGame->SetOverlayState(106, 0);
    pInGame->m_pGuiRoot->m_pFadeOverlay->m_fadeAnim.StartFade(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);

    SetFocusedControl(&m_btnReload, 0);
    g_pAppManager->m_pClientExoApp->SetGamePaused(0);

    CClientExoApp* pClientApp = g_pAppManager->m_pClientExoApp;
    if (pClientApp->m_sLastSaveName == "") {
        m_btnLoad.m_fadeAnim.StartFade(1.0f, 0.4f, -0.1f, 2.0f, 0, 1);
        m_btnReload.m_fadeAnim.StartFade(1.0f, 0.4f, -0.1f, 2.0f, 0, 1);
    }

    RefreshLayout();

    int nDeathStrRef = g_pAppManager->m_pClientExoApp->m_nPlayerDeathStrRef;
    if (nDeathStrRef != -1) {
        m_labelDeath.m_textField.SetStrRef(nDeathStrRef);
    }

    SetVisible(1);
}
