// Function: je_game_00592b10
// Address:  0x00592b10 (1231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:19:11.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592b10
/*
 * Notes:
 * Role & Subsystem:
 * CPanelMinigameShipSelect::CPanelMinigameShipSelect (GUI / Minigame panel subsystem) constructs the Jade Empire flying-minigame ship/power-up selection panel from the "lti_mgspsel" layout, binds all child controls, and wires panel and widget input events.
 * 
 * Parameters & Key Offsets:
 * - this (CPanelMinigameShipSelect*, derives from CGuiPanel of size 0xD4):
 *   - +0x00D4, +0x0398, +0x065C: three CGuiButton controls (0x2C4 bytes each; m_btnUnused, m_btnBack, m_btnStart).
 *   - +0x0920, +0x0B10, +0x124C, +0x143C: four CGuiLabel controls (0x1F0 bytes each; m_lblSelected, m_lblAvailable, m_lblTitle, m_lblDesc with flags at +0x38).
 *   - +0x0D00, +0x162C: two CGuiListBox controls (0x54C bytes each; m_listAvailable, m_listDesc).
 *   - +0x1B78: CGuiSpecialButton m_aBtnSpecial[3] (0x514 bytes each, constructed via __ehvec_ctor).
 *   - +0x2AB4..+0x2AC0: int m_aSpecialIds[3] and int m_nSpecialCount.
 *   - +0x2AC4: CExoArrayListU32 m_aShipIds (12 bytes, zero-initialized inline).
 *   - +0x2AD4..+0x2AF8: m_nSelectedIndex (0), CExoString m_sSelectedName (+0x2AD8) and m_sSelectedDesc (+0x2AE4), m_bFlag2AF0 (false), m_nActiveSlot (-1), m_bFlag2AF8 (false).
 * - pManager (CGuiManager*): forwarded to CGuiPanel base constructor.
 * 
 * Algorithm & Side Effects:
 * Constructs all sub-controls, initializes scalar state, loads "lti_mgspsel", binds 6 named labels/lists, loops 0..2 over "BtnSpecial0".."BtnSpecial2" to bind and attach highlight event 0x1D while zeroing m_aSpecialIds[i], binds "ButtonBack" and "ButtonStart", registers 15 panel/button/list event callbacks (confirm, back, start, highlight, vertical/horizontal navigation, cancel), calls FinalizeLayout(), clears bit 1 of m_lblDesc.m_nFlags (+0x1474), and resets global GUI input state via g_guiInputManager.ResetInputState().
 * 
 * Codegen Details:
 * Stack buffer char szName[12] triggers MSVC 7.1 /GS security cookie protection at [esp+0x34], while CResRef uses 4x unsigned int so it shares [esp+0x10] with temporary 12-byte CExoString objects. The 13 SEH member states plus event 0x0D cause MSVC to hoist constants 0 and 0x0D into ebx and spill loop counter i into the argument slot [esp+0x48].
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nAllocId;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();
};

class CResRef {
public:
    unsigned int m_resRef[4];

    CResRef(const char* szName);
};

class CExoArrayListU32 {
public:
    unsigned long* m_pElements;
    int m_nNum;
    int m_nArraySize;

    CExoArrayListU32() : m_pElements(0), m_nNum(0), m_nArraySize(0) {}
    ~CExoArrayListU32();
};

class CGuiManager;
class CPanelMinigameShipSelect;

typedef void (CPanelMinigameShipSelect::*PanelEventCallback)(void*, int);

class CGuiControl {
public:
    virtual ~CGuiControl();
    void RegisterEventHandler(int nEventId, CPanelMinigameShipSelect* pTarget, PanelEventCallback pfnCallback);
};

class CGuiButton : public CGuiControl {
public:
    unsigned char m_pad04[0x2C0];
    CGuiButton();
    ~CGuiButton();
};

class CGuiLabel : public CGuiControl {
public:
    unsigned char m_pad04[0x34];
    unsigned int m_nFlags;
    unsigned char m_pad3C[0x1B4];
    CGuiLabel();
    ~CGuiLabel();
};

class CGuiListBox : public CGuiControl {
public:
    unsigned char m_pad04[0x548];
    CGuiListBox();
    ~CGuiListBox();
};

class CGuiSpecialButton : public CGuiControl {
public:
    unsigned char m_pad04[0x510];
    CGuiSpecialButton();
    ~CGuiSpecialButton();
};

class CGuiInputManager {
public:
    void ResetInputState();
};

extern CGuiInputManager g_guiInputManager;

class CGuiPanel : public CGuiControl {
public:
    unsigned char m_pad04[0xD0];

    CGuiPanel(CGuiManager* pManager);
    virtual ~CGuiPanel();

    void LoadPanel(const CResRef& resPanel);
    void BindControl(CGuiControl* pControl, const CExoString& sName, int bRequired);
    void RegisterPanelEvent(int nEventId, CPanelMinigameShipSelect* pTarget, PanelEventCallback pfnCallback);
    void FinalizeLayout();
    void OnDefaultCancel(void* pControl, int nEvent);
};

class CPanelMinigameShipSelect : public CGuiPanel {
public:
    CGuiButton m_btnUnused;
    CGuiButton m_btnBack;
    CGuiButton m_btnStart;
    CGuiLabel m_lblSelected;
    CGuiLabel m_lblAvailable;
    CGuiListBox m_listAvailable;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblDesc;
    CGuiListBox m_listDesc;
    CGuiSpecialButton m_aBtnSpecial[3];
    int m_aSpecialIds[3];
    int m_nSpecialCount;
    CExoArrayListU32 m_aShipIds;
    int m_nPad2AD0;
    int m_nSelectedIndex;
    CExoString m_sSelectedName;
    CExoString m_sSelectedDesc;
    bool m_bFlag2AF0;
    int m_nActiveSlot;
    bool m_bFlag2AF8;

    void OnControlHighlight(void* pControl, int nEvent);
    void OnPanelConfirm(void* pControl, int nEvent);
    void OnBackButton(void* pControl, int nEvent);
    void OnStartButton(void* pControl, int nEvent);
    void OnNavigateVertical(void* pControl, int nEvent);
    void OnNavigateHorizontal(void* pControl, int nEvent);

    CPanelMinigameShipSelect(CGuiManager* pManager);
};

CPanelMinigameShipSelect::CPanelMinigameShipSelect(CGuiManager* pManager)
    : CGuiPanel(pManager)
{
    m_nSelectedIndex = 0;
    m_bFlag2AF0 = false;
    m_nActiveSlot = -1;
    m_bFlag2AF8 = false;

    LoadPanel("lti_mgspsel");

    BindControl(&m_lblSelected, "LabelSelected", 1);
    BindControl(&m_lblAvailable, "LabelAvailable", 1);
    BindControl(&m_listAvailable, "ListAvailable", 1);
    BindControl(&m_lblTitle, "TGuiLabel", 1);
    BindControl(&m_lblDesc, "LabelDescStr", 1);
    BindControl(&m_listDesc, "ListDesc", 1);

    char szName[12] = "BtnSpecial0";
    for (int i = 0; i < 3; ++i) {
        szName[10] = (char)(i + '0');
        BindControl(&m_aBtnSpecial[i], szName, 1);
        m_aBtnSpecial[i].RegisterEventHandler(0x1D, this, &CPanelMinigameShipSelect::OnControlHighlight);
        m_aSpecialIds[i] = 0;
    }
    m_nSpecialCount = 0;

    BindControl(&m_btnBack, "ButtonBack", 1);
    BindControl(&m_btnStart, "ButtonStart", 1);

    RegisterPanelEvent(0x05, this, &CPanelMinigameShipSelect::OnPanelConfirm);
    RegisterPanelEvent(0x2A, this, &CPanelMinigameShipSelect::OnPanelConfirm);

    m_btnBack.RegisterEventHandler(0x05, this, &CPanelMinigameShipSelect::OnBackButton);
    m_btnBack.RegisterEventHandler(0x29, this, &CPanelMinigameShipSelect::OnBackButton);
    m_btnBack.RegisterEventHandler(0x1D, this, &CPanelMinigameShipSelect::OnControlHighlight);

    m_btnStart.RegisterEventHandler(0x05, this, &CPanelMinigameShipSelect::OnStartButton);
    m_btnStart.RegisterEventHandler(0x29, this, &CPanelMinigameShipSelect::OnStartButton);
    m_btnStart.RegisterEventHandler(0x1D, this, &CPanelMinigameShipSelect::OnControlHighlight);

    m_listAvailable.RegisterEventHandler(0x1D, this, &CPanelMinigameShipSelect::OnControlHighlight);

    RegisterPanelEvent(0x19, this, &CPanelMinigameShipSelect::OnNavigateVertical);
    RegisterPanelEvent(0x0D, this, &CPanelMinigameShipSelect::OnNavigateVertical);
    RegisterPanelEvent(0x12, this, &CPanelMinigameShipSelect::OnNavigateHorizontal);
    RegisterPanelEvent(0x16, this, &CPanelMinigameShipSelect::OnNavigateHorizontal);
    RegisterPanelEvent(0x21, this, &CPanelMinigameShipSelect::OnDefaultCancel);
    RegisterPanelEvent(0x25, this, &CPanelMinigameShipSelect::OnBackButton);

    FinalizeLayout();
    m_lblDesc.m_nFlags &= ~2;
    g_guiInputManager.ResetInputState();
}
