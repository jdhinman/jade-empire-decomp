// Function: je_crt_00564580
// Address:  0x00564580 (3631 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:05:43.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00564580
/*
 * Notes:
 * Constructs the character Level-Up GUI panel CGuiLevelUp::CGuiLevelUp(CGuiManager* pGuiManager) (size 0x4d90 bytes, Engine_Runtime_CRT / Warriors GUI subsystem).
 * 
 * Key Layout & Control Hierarchy:
 * - Inherits CGuiPanel (+0x00..0xd3, +0x28 CGuiManager* m_pGuiManager).
 * - Constructs 38 child controls in member order: m_lblTitle (+0xd4), three CGuiProtoLabel attribute headers (+0x2c4 Body, +0x578 Mind, +0x82c Spirit; 0x2b4B each), 30 CGuiLabel controls (+0xae0..+0x4310, 0x1f0B each, text box at +0x1b8, text color at +0x1d8, control flags bitfield at +0x38), and three CGuiButton controls (+0x4500 Done, +0x47c4 Balanced, +0x4a88 Cancel; 0x2c4B each, alpha at +0x10c).
 * - Tail state (+0x4d4c..+0x4d8f): base/derived stat caches (m_nBody/Mind/Spirit, m_nMaxHealth/Focus/Chi), pending increments (m_nAddedBody/Mind/Spirit), m_nLevelUpPoints (+0x4d70), CExoString m_sPointsHelp (+0x4d74), focused label pointer (+0x4d80), and default text color (+0x4d84).
 * 
 * Initialization & Modding Hooks:
 * Loads layout "lti_levelup", registers panel/button/arrow event callbacks, binds all named controls, configures focusable/clickable flag bitfields, finalizes layout, and caches default text color. Queries g_pClientExoApp->m_pObjMgr->GetActivePlayer(), flushes pending level-ups, clamps Body/Mind/Spirit >= 1, reads virtual GetMaxHealth/GetMaxChi and float m_fMaxFocus (+0x488), populates display labels, fetches TLK string 0x927 for points help, dims Done button alpha to 0.3f when points remain, focuses m_lblBodyDisplay, and attaches to GUI sub-panel 0x5f. Modders can adjust the lti_levelup layout, TLK 0x927 help text, or stat clamping thresholds here.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* sz);
    CExoString(int nVal);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CResRef {
    char m_resRef[16];
    CResRef(const char* sz);
};

struct SColor3 {
    int r;
    int g;
    int b;
};

struct CGuiText {
    int m_pad0[8];          // 0x00..0x1f
    SColor3 m_colText;      // 0x20..0x2b
    int m_pad1[3];          // 0x2c..0x37 (total 0x38)

    void SetText(const CExoString& sText);
};

struct CGuiPanel;
typedef void (*GuiEventCallback)(CGuiPanel*, int);

struct CGuiControl {
    int m_pad0[14];         // 0x00..0x37
    struct {
        unsigned int m_bFlag0 : 1;
        unsigned int m_bFlag1 : 1;
        unsigned int m_bFlag2 : 1; // 0x04
        unsigned int m_bFlag3 : 1; // 0x08
        unsigned int m_bFlag4 : 1; // 0x10
        unsigned int m_bFlag5 : 1; // 0x20
    }; // 0x38

    void SetModeSelectable() {
        m_bFlag2 = 0;
        m_bFlag4 = 1;
        m_bFlag5 = 0;
    }
    void SetModeClickable() {
        m_bFlag2 = 0;
        m_bFlag3 = 1;
    }

    void RegisterEvent(int nEventId, CGuiPanel* pTarget, GuiEventCallback pfn);
};

struct CGuiLabel : public CGuiControl {
    int m_pad1[95];         // 0x3c..0x1b7
    CGuiText m_TextBox;     // 0x1b8..0x1ef (total 0x1f0)

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiProtoLabel : public CGuiControl {
    int m_pad1[158];        // 0x3c..0x2b3 (total 0x2b4)

    CGuiProtoLabel();
    ~CGuiProtoLabel();
};

struct CGuiButton : public CGuiControl {
    int m_pad1[52];         // 0x3c..0x10b
    float m_fAlpha;         // 0x10c
    int m_pad2[109];        // 0x110..0x2c3 (total 0x2c4)

    CGuiButton();
    ~CGuiButton();
};

struct CGuiSubPanel {
    void AttachPanel(CGuiPanel* pParent);
};

struct CGuiSystem {
    int m_pad0[35];         // 0x00..0x8b
    CGuiSubPanel** m_ppPanels; // 0x8c

    void CreatePanel(int nPanelId, int bFlag);
};

struct CGuiManager {
    virtual CGuiSystem* GetGuiSystem();
};

struct CGuiPanel {
    int m_pad0[9];          // 0x04..0x27
    CGuiManager* m_pGuiManager; // 0x28
    int m_pad1[42];         // 0x2c..0xd3 (total 0xd4)

    CGuiPanel(CGuiManager* pGuiManager);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void RegisterEvent(int nEventId, CGuiPanel* pTarget, GuiEventCallback pfn);
    void BindControl(CGuiControl* pCtrl, const CExoString& sName, int bRequired);
    void FinalizeLayout();
    void SetFocusedControl(CGuiControl* pCtrl, int bFlag);
};

struct CWarPlayer {
    int m_pad0[289];            // 0x004..0x487
    float m_fMaxFocus;          // 0x488
    int m_pad1[238];            // 0x48c..0x843
    unsigned char m_padByte[2]; // 0x844..0x845
    unsigned char m_nLevel;     // 0x846
    unsigned char m_padByte2;   // 0x847
    int m_pad2[61];             // 0x848..0x93b
    int m_nBody;                // 0x93c
    int m_nMind;                // 0x940
    int m_nSpirit;              // 0x944
    int m_pad3[4];              // 0x948..0x957
    int m_nLevelUpPoints;       // 0x958

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual int GetMaxHealth(); // 56 = 0xe0
    virtual int GetMaxChi();    // 57 = 0xe4

    int HasPendingLevelUp();
    void ApplyPendingLevelUp();
    int GetLevelUpPoints() const { return m_nLevelUpPoints; }
};

struct CClientObjectManager {
    CWarPlayer* GetActivePlayer();
};

struct CTlkTable {
    CExoString GetSimpleString(unsigned long nStrRef, int bGender, int bAlt);
};

struct CClientExoApp {
    int m_pad0[40];                 // 0x00..0x9f
    CClientObjectManager* m_pObjMgr;// 0xa0
    int m_pad1[6];                  // 0xa4..0xbb
    CTlkTable* m_pTlkTable;         // 0xbc
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CClientExoApp* g_pClientExoApp;

extern void OnLevelUpEventD(CGuiPanel*, int);
extern void OnLevelUpEvent19(CGuiPanel*, int);
extern void OnLevelUpEvent16(CGuiPanel*, int);
extern void OnLevelUpEvent12(CGuiPanel*, int);
extern void OnLevelUpCancel(CGuiPanel*, int);
extern void OnLevelUpDone(CGuiPanel*, int);
extern void OnLevelUpBalanced(CGuiPanel*, int);
extern void OnLevelUpFocus(CGuiPanel*, int);
extern void OnLevelUpDecStat(CGuiPanel*, int);
extern void OnLevelUpIncStat(CGuiPanel*, int);

struct CGuiLevelUp : public CGuiPanel {
    CGuiLabel m_lblTitle;           // 0x00d4
    CGuiProtoLabel m_lblBody;       // 0x02c4
    CGuiProtoLabel m_lblMind;       // 0x0578
    CGuiProtoLabel m_lblSpirit;     // 0x082c
    CGuiLabel m_lblBodyDisplay;     // 0x0ae0
    CGuiLabel m_lblMindDisplay;     // 0x0cd0
    CGuiLabel m_lblSpiritDisplay;   // 0x0ec0
    CGuiLabel m_lblHealth;          // 0x10b0
    CGuiLabel m_lblFocus;           // 0x12a0
    CGuiLabel m_lblChi;             // 0x1490
    CGuiLabel m_lblHealthDisplay;   // 0x1680
    CGuiLabel m_lblFocusDisplay;    // 0x1870
    CGuiLabel m_lblChiDisplay;      // 0x1a60
    CGuiLabel m_lblLevel;           // 0x1c50
    CGuiLabel m_lblLevelDisplay;    // 0x1e40
    CGuiLabel m_lblUnused0;         // 0x2030
    CGuiLabel m_lblUnused1;         // 0x2220
    CGuiLabel m_lblUnused2;         // 0x2410
    CGuiLabel m_lblUnused3;         // 0x2600
    CGuiLabel m_lblUnused4;         // 0x27f0
    CGuiLabel m_lblUnused5;         // 0x29e0
    CGuiLabel m_lblUnused6;         // 0x2bd0
    CGuiLabel m_lblUnused7;         // 0x2dc0
    CGuiLabel m_lblBaseScores;      // 0x2fb0
    CGuiLabel m_lblBodyL;           // 0x31a0
    CGuiLabel m_lblBodyR;           // 0x3390
    CGuiLabel m_lblMindL;           // 0x3580
    CGuiLabel m_lblMindR;           // 0x3770
    CGuiLabel m_lblSpiritL;         // 0x3960
    CGuiLabel m_lblSpiritR;         // 0x3b50
    CGuiLabel m_lblBorder;          // 0x3d40
    CGuiLabel m_lblPoints;          // 0x3f30
    CGuiLabel m_lblPointsNum;       // 0x4120
    CGuiLabel m_lblHelp;            // 0x4310
    CGuiButton m_btnDone;           // 0x4500
    CGuiButton m_btnBalanced;       // 0x47c4
    CGuiButton m_btnCancel;         // 0x4a88
    int m_nBody;                    // 0x4d4c
    int m_nMind;                    // 0x4d50
    int m_nSpirit;                  // 0x4d54
    int m_nMaxHealth;               // 0x4d58
    int m_nMaxFocus;                // 0x4d5c
    int m_nMaxChi;                  // 0x4d60
    int m_nAddedBody;               // 0x4d64
    int m_nAddedMind;               // 0x4d68
    int m_nAddedSpirit;             // 0x4d6c
    int m_nLevelUpPoints;           // 0x4d70
    CExoString m_sPointsHelp;       // 0x4d74
    CGuiLabel* m_pFocusedLabel;     // 0x4d80
    SColor3 m_colDefaultText;       // 0x4d84

    CGuiLevelUp(CGuiManager* pGuiManager);
    virtual ~CGuiLevelUp();
};

CGuiLevelUp::CGuiLevelUp(CGuiManager* pGuiManager) : CGuiPanel(pGuiManager) {
    m_colDefaultText.r = 0;
    m_colDefaultText.g = 0;
    m_colDefaultText.b = 0;

    LoadLayout("lti_levelup");

    RegisterEvent(0xd, this, OnLevelUpEventD);
    RegisterEvent(0x19, this, OnLevelUpEvent19);
    RegisterEvent(0x16, this, OnLevelUpEvent16);
    RegisterEvent(0x12, this, OnLevelUpEvent12);
    RegisterEvent(0x6, this, OnLevelUpCancel);
    RegisterEvent(0x25, this, OnLevelUpCancel);

    BindControl(&m_lblTitle, "LabelTitle", 1);
    BindControl(&m_lblBody, "LabelBody", 1);
    BindControl(&m_lblMind, "LabelMind", 1);
    BindControl(&m_lblSpirit, "LabelSpirit", 1);
    BindControl(&m_lblBodyDisplay, "LabelBodyDisplay", 1);
    BindControl(&m_lblMindDisplay, "LabelMindDisplay", 1);
    BindControl(&m_lblSpiritDisplay, "LabelSpiritDisplay", 1);
    BindControl(&m_lblHealth, "LabelHealth", 1);
    BindControl(&m_lblFocus, "LabelFocus", 1);
    BindControl(&m_lblChi, "LabelChi", 1);
    BindControl(&m_lblHealthDisplay, "LabelHealthDisplay", 1);
    BindControl(&m_lblFocusDisplay, "LabelFocusDisplay", 1);
    BindControl(&m_lblChiDisplay, "LabelChiDisplay", 1);
    BindControl(&m_lblLevel, "LabelLevel", 1);
    BindControl(&m_lblLevelDisplay, "LabelLevelDisplay", 1);
    BindControl(&m_lblPoints, "LabelPoints", 1);
    BindControl(&m_lblPointsNum, "lPointsNum", 1);
    BindControl(&m_lblHelp, "LabelHelp", 1);

    BindControl(&m_btnDone, "ButtonDone", 1);
    m_btnDone.RegisterEvent(0x5, this, OnLevelUpDone);
    m_btnDone.RegisterEvent(0x29, this, OnLevelUpDone);

    BindControl(&m_btnBalanced, "ButtonBalanced", 1);
    m_btnBalanced.RegisterEvent(0x5, this, OnLevelUpBalanced);
    m_btnBalanced.RegisterEvent(0x29, this, OnLevelUpBalanced);

    BindControl(&m_btnCancel, "ButtonCancel", 1);
    m_btnCancel.RegisterEvent(0x5, this, OnLevelUpCancel);
    m_btnCancel.RegisterEvent(0x29, this, OnLevelUpCancel);

    m_lblBodyDisplay.SetModeSelectable();
    m_lblBodyDisplay.RegisterEvent(0x1d, this, OnLevelUpFocus);

    m_lblMindDisplay.SetModeSelectable();
    m_lblMindDisplay.RegisterEvent(0x1d, this, OnLevelUpFocus);

    m_lblSpiritDisplay.SetModeSelectable();
    m_lblSpiritDisplay.RegisterEvent(0x1d, this, OnLevelUpFocus);

    BindControl(&m_lblBaseScores, "LabelBaseScores", 1);
    BindControl(&m_lblBodyL, "LabelBodyL", 1);
    BindControl(&m_lblBodyR, "LabelBodyR", 1);
    BindControl(&m_lblMindL, "LabelMindL", 1);
    BindControl(&m_lblMindR, "LabelMindR", 1);
    BindControl(&m_lblSpiritL, "LabelSpiritL", 1);
    BindControl(&m_lblSpiritR, "LabelSpiritR", 1);
    BindControl(&m_lblBorder, "LBorder", 1);

    m_lblBodyL.SetModeClickable();
    m_lblBodyR.SetModeClickable();
    m_lblMindL.SetModeClickable();
    m_lblMindR.SetModeClickable();
    m_lblSpiritL.SetModeClickable();
    m_lblSpiritR.SetModeClickable();

    m_lblBodyL.RegisterEvent(0x29, this, OnLevelUpDecStat);
    m_lblMindL.RegisterEvent(0x29, this, OnLevelUpDecStat);
    m_lblSpiritL.RegisterEvent(0x29, this, OnLevelUpDecStat);
    m_lblBodyR.RegisterEvent(0x29, this, OnLevelUpIncStat);
    m_lblMindR.RegisterEvent(0x29, this, OnLevelUpIncStat);
    m_lblSpiritR.RegisterEvent(0x29, this, OnLevelUpIncStat);

    FinalizeLayout();

    m_colDefaultText = m_lblBodyDisplay.m_TextBox.m_colText;
    m_btnDone.RegisterEvent(0x1d, this, OnLevelUpFocus);
    m_btnBalanced.RegisterEvent(0x1d, this, OnLevelUpFocus);
    m_btnCancel.RegisterEvent(0x1d, this, OnLevelUpFocus);

    CWarPlayer* pPlayer = g_pClientExoApp->m_pObjMgr->GetActivePlayer();
    if (pPlayer) {
        while (pPlayer->HasPendingLevelUp()) {
            pPlayer->ApplyPendingLevelUp();
        }
        int nLevel = pPlayer->m_nLevel;
        m_nBody = (pPlayer->m_nBody >= 1) ? pPlayer->m_nBody : 1;
        m_nMind = (pPlayer->m_nMind >= 1) ? pPlayer->m_nMind : 1;
        m_nSpirit = (pPlayer->m_nSpirit >= 1) ? pPlayer->m_nSpirit : 1;
        m_nMaxHealth = pPlayer->GetMaxHealth();
        m_nMaxFocus = (int)pPlayer->m_fMaxFocus;
        m_nMaxChi = pPlayer->GetMaxChi();
        m_nLevelUpPoints = pPlayer->GetLevelUpPoints();

        m_lblBodyDisplay.m_TextBox.SetText(CExoString(m_nBody));
        m_lblMindDisplay.m_TextBox.SetText(CExoString(m_nMind));
        m_lblSpiritDisplay.m_TextBox.SetText(CExoString(m_nSpirit));
        m_lblHealthDisplay.m_TextBox.SetText(CExoString(m_nMaxHealth));
        m_lblFocusDisplay.m_TextBox.SetText(CExoString(m_nMaxFocus));
        m_lblChiDisplay.m_TextBox.SetText(CExoString(m_nMaxChi));
        m_lblLevelDisplay.m_TextBox.SetText(CExoString(nLevel));
    } else {
        m_nBody = 0;
        m_nMind = 0;
        m_nSpirit = 0;
        m_nLevelUpPoints = 0;
    }

    m_nAddedBody = 0;
    m_nAddedMind = 0;
    m_nAddedSpirit = 0;
    m_sPointsHelp = g_pClientExoApp->GetTlkTable()->GetSimpleString(0x927, 1, 0);
    m_lblPointsNum.m_TextBox.SetText(CExoString(m_nLevelUpPoints));

    if (m_nLevelUpPoints > 0) {
        m_btnDone.m_fAlpha = 0.3f;
    }

    SetFocusedControl(&m_lblBodyDisplay, 0);
    m_pFocusedLabel = &m_lblBodyDisplay;

    CGuiSubPanel* pSubPanel = m_pGuiManager->GetGuiSystem()->m_ppPanels[0x5f];
    if (!pSubPanel) {
        m_pGuiManager->GetGuiSystem()->CreatePanel(0x5f, 0);
        pSubPanel = m_pGuiManager->GetGuiSystem()->m_ppPanels[0x5f];
    }
    pSubPanel->AttachPanel(this);
}
