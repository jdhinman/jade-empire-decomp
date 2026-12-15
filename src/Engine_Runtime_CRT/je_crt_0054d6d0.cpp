// Function: je_crt_0054d6d0
// Address:  0x0054d6d0 (314 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:03:45.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d6d0
/*
 * Notes:
 * Implements CGuiOverlayPanel::~CGuiOverlayPanel() in Engine_Runtime_CRT.cpp, the virtual destructor for an Aurora GUI overlay panel derived from CGuiPanel.
 * 
 * Class Layout & Key Offsets:
 * - Base class CGuiPanel (+0x0..+0xd3) provides a virtual destructor and stores CGuiManager* m_pGuiManager at +0x28.
 * - Twelve embedded UI widget sub-objects are laid out at +0xd4 (8-byte timer ref), +0xdc and +0x628 (two 0x54c-byte list boxes), +0xb74/+0xd64/+0xf54 (three 0x1f0-byte labels), +0x1144/+0x1408/+0x16cc (three 0x2c4-byte buttons), +0x1990/+0x1b80 (two 0x1f0-byte labels), a 4-byte field at +0x1d70, and an icon widget at +0x1d74.
 * 
 * Algorithm & Side Effects:
 * - Restores the class vftable pointer and enters EH state 12 (0xc).
 * - Queries m_pGuiManager->GetGuiSystem() via virtual slot 0, fetches target panel ID 0x6a via GetPanel(0x6a), and triggers m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1) at panel offset +0x80 to fade out the companion panel.
 * - Destroys all twelve widget members in reverse declaration order (EH states 11 down to 0), then invokes base ~CGuiPanel() at EH state -1.
 * 
 * Codegen Notes:
 * - Storing GetGuiSystem() in a local variable prevents MSVC 7.1 from pushing 0x6a before the virtual call, keeping the EH state store at [esp+0x10] and matching all 69 instructions with 0 stack delta.
 */

class CGuiFadeController {
public:
    void StartFade(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, int nMode, int bFlag);
};

class CGuiTargetPanel {
public:
    unsigned char m_pad00[0x80];
    CGuiFadeController m_fadeController;
};

class CGuiSystem {
public:
    CGuiTargetPanel* GetPanel(int nPanelId);
};

class CGuiManager {
public:
    virtual CGuiSystem* GetGuiSystem();
};

class CGuiTimerRef {
public:
    unsigned char m_data[0x08];
    ~CGuiTimerRef();
};

class CGuiListBox {
public:
    unsigned char m_data[0x54c];
    ~CGuiListBox();
};

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];
    ~CGuiLabel();
};

class CGuiButton {
public:
    unsigned char m_data[0x2c4];
    ~CGuiButton();
};

class CGuiIconWidget {
public:
    unsigned char m_data[0x10];
    ~CGuiIconWidget();
};

class CGuiPanel {
public:
    unsigned char m_pad04[0x24];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2c[0xa8];

    virtual ~CGuiPanel();
};

class CGuiOverlayPanel : public CGuiPanel {
public:
    CGuiTimerRef m_timerRef;          // 0x00d4
    CGuiListBox m_leftListBox;        // 0x00dc
    CGuiListBox m_rightListBox;       // 0x0628
    CGuiLabel m_titleLabel;           // 0x0b74
    CGuiLabel m_subtitleLabel;        // 0x0d64
    CGuiLabel m_statusLabel;          // 0x0f54
    CGuiButton m_confirmButton;       // 0x1144
    CGuiButton m_cancelButton;        // 0x1408
    CGuiButton m_detailsButton;       // 0x16cc
    CGuiLabel m_hintLabel;            // 0x1990
    CGuiLabel m_footerLabel;          // 0x1b80
    int m_nActiveIndex;               // 0x1d70
    CGuiIconWidget m_iconWidget;      // 0x1d74

    virtual ~CGuiOverlayPanel();
};

CGuiOverlayPanel::~CGuiOverlayPanel() {
    CGuiSystem* pGuiSystem = m_pGuiManager->GetGuiSystem();
    CGuiTargetPanel* pPanel = pGuiSystem->GetPanel(0x6a);
    pPanel->m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
}
