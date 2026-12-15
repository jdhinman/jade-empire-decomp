// Function: je_ui_00570840
// Address:  0x00570840 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:28:07.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570840
/*
 * Notes:
 * CGuiMenuPanel::~CGuiMenuPanel tears down a derived GUI menu panel, stopping menu audio, triggering a fade-in animation on a root-screen widget if idle, and destroying its nine member controls plus base CGuiPanel.
 * 
 * Parameters & Layout:
 * - Implicit `this` (`CGuiMenuPanel*`, ECX), 0 stack arguments.
 * - Inherits from `CGuiPanel` (size 0xD4), which stores `CGuiManager* m_pGuiManager` at offset +0x28.
 * - Nine non-trivial member subobjects destroyed in reverse declaration order (EH states 8 down to 0, followed by base `~CGuiPanel` at state -1):
 *   - +0x00D4, +0x0398: two `CGuiButtonControl` members (size 0x2C4 each)
 *   - +0x065C: `CGuiTextControl` (size 0x1F0)
 *   - +0x084C: `CGuiListBoxControl` (size 0x54C)
 *   - +0x0D98, +0x0F88, +0x1178, +0x1368: four `CGuiTextControl` members (size 0x1F0 each)
 *   - +0x1558: `CGuiSoundListener` member
 * 
 * Algorithm & Side Effects:
 * - Calls `g_pClientExoApp->m_pGuiAudioSystem->StopMenuSound()` (via `g_pClientExoApp` offset +0xB8).
 * - Queries `m_pGuiManager->GetRootScreen()` (vtable slot 0) and checks `m_bIsActive` at offset +0x88.
 * - If active, fetches root-screen widget ID `0x6A` (106) and checks its `CGuiAnimationController` (at widget offset +0x80) via `GetActiveAnimationCount()`.
 * - If no animation is active, starts a fade animation via `StartFadeAnimation(0.0f, 1.0f, 0.05f, 0.5f, 0, 1)`.
 * 
 * Compiler Codegen Notes:
 * - Inline accessors (`IsActive()`, `GetAnimController()`) and splitting `GetRootScreen()` into a local before `GetWidgetById(0x6a)` reproduce the exact `mov eax,[eax+0x88]; test eax,eax`, `lea ecx,[eax+0x80]`, and `call DWORD PTR [eax]/[edx]` before `push 0x6a` ordering.
 */

class CGuiAnimationController {
public:
    unsigned char m_pad00[0x30];
    int GetActiveAnimationCount();
    void StartFadeAnimation(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, int nMode, int bReplaceExisting);
};

class CGuiWidget {
public:
    unsigned char m_pad00[0x80];
    CGuiAnimationController m_animController;

    CGuiAnimationController* GetAnimController() { return &m_animController; }
};

class CGuiRootScreen {
public:
    unsigned char m_pad00[0x88];
    int m_bIsActive;

    int IsActive() { return m_bIsActive; }
    CGuiWidget* GetWidgetById(int nWidgetId);
};

class CGuiManager {
public:
    virtual CGuiRootScreen* GetRootScreen();
};

class CGuiAudioSystem {
public:
    void StopMenuSound();
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xb8];
    CGuiAudioSystem* m_pGuiAudioSystem;
};

extern CClientExoApp* g_pClientExoApp;

class CGuiButtonControl {
public:
    unsigned char m_pad00[0x2c4];
    ~CGuiButtonControl();
};

class CGuiTextControl {
public:
    unsigned char m_pad00[0x1f0];
    ~CGuiTextControl();
};

class CGuiListBoxControl {
public:
    unsigned char m_pad00[0x54c];
    ~CGuiListBoxControl();
};

class CGuiSoundListener {
public:
    unsigned char m_pad00[0x4];
    ~CGuiSoundListener();
};

class CGuiPanel {
public:
    unsigned char m_pad04[0x24];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2c[0xd4 - 0x2c];

    virtual ~CGuiPanel();
};

class CGuiMenuPanel : public CGuiPanel {
public:
    CGuiButtonControl m_primaryButton;
    CGuiButtonControl m_secondaryButton;
    CGuiTextControl m_headerText;
    CGuiListBoxControl m_itemListBox;
    CGuiTextControl m_detailLabelA;
    CGuiTextControl m_detailLabelB;
    CGuiTextControl m_detailLabelC;
    CGuiTextControl m_detailLabelD;
    CGuiSoundListener m_soundListener;

    virtual ~CGuiMenuPanel();
};

CGuiMenuPanel::~CGuiMenuPanel() {
    g_pClientExoApp->m_pGuiAudioSystem->StopMenuSound();
    if (m_pGuiManager->GetRootScreen()->IsActive()) {
        CGuiRootScreen* pRoot = m_pGuiManager->GetRootScreen();
        CGuiWidget* pWidget = pRoot->GetWidgetById(0x6a);
        if (!pWidget->GetAnimController()->GetActiveAnimationCount()) {
            CGuiRootScreen* pRoot2 = m_pGuiManager->GetRootScreen();
            CGuiWidget* pWidget2 = pRoot2->GetWidgetById(0x6a);
            pWidget2->GetAnimController()->StartFadeAnimation(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);
        }
    }
}
