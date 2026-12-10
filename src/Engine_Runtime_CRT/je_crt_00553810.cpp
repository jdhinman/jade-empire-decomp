// Function: je_crt_00553810
// Address:  0x00553810 (2142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:39:02.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00553810
/*
 * Notes:
 * CGuiPanelFollowers::CGuiPanelFollowers (constructor, 2,142 bytes) builds and initializes the Followers ("lti_henchmen") GUI panel, wiring its Attack/Support/Back buttons, 13 follower portrait buttons, scrolling description box, 2DA-driven button mapping, and initial follower selection.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CGuiPanelFollowers*`, `0x3ED4` bytes): inherits `CGuiPanel` (`0x000..0x0D3`, title owner at `+0x28`), followed by `CGuiLabel m_lblUnused` (`+0x00D4`), `CGuiButton m_aHenchButtons[13]` (`+0x02C4`, stride `0x2C4`), `m_btnUnused` (`+0x26B8`), `m_btnAttack` (`+0x297C`), `m_btnSupport` (`+0x2C40`), `m_btnBack` (`+0x2F04`), `m_lblSelect` (`+0x31C8`), `m_lblMode` (`+0x33B8`), `CGuiListBox m_lbDesc` (`+0x35A8`, scroll bounds at `+0x538..+0x544`), `m_lblLegend` (`+0x3AF4`), and `m_lblHench` (`+0x3CE4`).
 * - `pGuiMgr` (`CGuiManager*`): parent GUI manager (`+0x88` alternate Back-label toggle; `GetPanel(0x2C)` returns the parent menu panel for Close callbacks).
 * - `CPlayerData`: follower array `m_aFollowers` (`+0x0A88`, stride `0x8C`, variant byte at `+0x00`), active follower byte `m_nActiveFollower` (`+0x1144`, `0xFF` = none), and `m_bFollowersLocked` (`+0x1230`).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs `CGuiPanel(pGuiMgr)` and all 11 child control members (including the 13-element `m_aHenchButtons` array), then loads layout `"lti_henchmen"`.
 * 2. Binds `"ButtonAttack"`, `"ButtonSupport"`, and `"ButtonBack"` (overriding the Back text to StrRef `0x1C236` if `m_bAltBackLabel` is set), registers click/focus/prev/next callbacks, shows panel title StrRef `0x1FCE3`, binds labels and `"lbDesc"` with scroll bounds `(0.01f, 1000.0f)`, and disables `m_lblSelect`.
 * 3. Reads the active follower from `g_pAppManager->GetClient()->GetPlayerData()`; if `> 13`, resets to `0` and greys out Attack/Support buttons with tint `(1.0, 0.3, 0.1, 0.5)`.
 * 4. Queries 2DA table `0x54` column `"GUIIndex"` across all 13 rows to bind `"<idx+1>_ButtonHench"` controls, set `m_nUserData = i`, and wire click/focus callbacks.
 * 5. Finalizes layout and refreshes followers; maps dual-spirit follower index `10` to `7` or `8` based on `GetActiveVariant()`, focuses and selects the active follower's button if `nGuiIndex >= 0`, updates display, and greys out Attack/Support plus all 13 follower buttons if `m_bFollowersLocked != 0`.
 * 
 * Compiler Codegen Notes:
 * - 26 SEH unwind states (`0..25`) under MSVC 7.1 `/O2 /G7 /EHsc` with zero `/GS` cookie (`CResRef` uses `uint32_t[4]`), temporary `CResRef` slot reuse at `ebp-0x1C`, dead-parameter reuse of `pGuiMgr` (`ebp+0x04`) for `nGuiIndex`, and jump-threaded ternary `pPlayer ? pPlayer->m_nActiveFollower : 0`.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    CExoString(int nValue);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
};

struct CResRef {
    uint32_t m_nData[4];

    CResRef(const char* pName);
};

struct CGuiTextCtrl {
    void SetStrRef(int nStrRef);
};

struct CGuiButtonInnerObj {
    int m_pad00[163];        // 0x000..0x28B
    CGuiTextCtrl m_textCtrl; // 0x28C
    CGuiTextCtrl* GetTextCtrl() { return &m_textCtrl; }
};

struct CGuiColorTint {
    void SetTint(float fR, float fG, float fB, float fA, int nP5, int nP6);
};

struct CGuiPanel;
struct CGuiPanelFollowers;
typedef void (*GuiCallbackFn)(void*, void*);

struct CGuiButton {
    int m_pad04[13];           // 0x004..0x037 (vptr at 0x000)
    uint32_t m_nFlags;         // 0x038
    int m_pad3C[4];            // 0x03C..0x04B
    int m_nUserData;           // 0x04C
    int m_pad50;               // 0x050
    CGuiColorTint m_tint;      // 0x054
    int m_pad58[155];          // 0x058..0x2C3 (total 0x2C4 = 708 bytes)

    CGuiButton();
    ~CGuiButton();

    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual CGuiButtonInnerObj* GetInnerObj(); // 0x48

    void BindCallback(int nEvent, void* pReceiver, GuiCallbackFn pFn);
    void SetUserData(int nData) { m_nUserData = nData; }
};

struct CGuiLabel {
    int m_pad00[14];    // 0x000..0x037
    uint32_t m_nFlags;  // 0x038
    int m_pad3C[109];   // 0x03C..0x1EF (total 0x1F0 = 496 bytes)

    CGuiLabel();
    ~CGuiLabel();

    void SetDisabled() {
        m_nFlags = (m_nFlags & 0xffffffc7) | 4;
    }
};

struct CGuiListBox {
    int m_pad00[334];     // 0x000..0x537
    float m_fScrollMinX;  // 0x538
    float m_fScrollMinY;  // 0x53C
    float m_fScrollMaxX;  // 0x540
    float m_fScrollMaxY;  // 0x544
    int m_pad548;         // 0x548 (total 0x54C = 1356 bytes)

    CGuiListBox();
    ~CGuiListBox();

    void SetScrollBounds(float fMin, float fMax) {
        m_fScrollMinY = fMin;
        m_fScrollMinX = fMin;
        m_fScrollMaxY = fMax;
        m_fScrollMaxX = fMax;
    }
};

struct CGuiTitleText {
    void ShowTitle();
};

struct CGuiTitleOwner {
    virtual CGuiTitleText* GetTitleText(int nStrRef); // 0x00
};

struct CGuiManager {
    int m_pad00[34];      // 0x00..0x87
    int m_bAltBackLabel;  // 0x88

    void* GetPanel(int nPanelId);
};

struct CFollowerSlot {
    unsigned char m_bVariant; // 0x00
    unsigned char m_pad01[3];
    int m_pad04[34];          // 0x04..0x8B (total 0x8C = 140 bytes)
};

struct CPlayerData {
    int m_pad00[674];                // 0x0000..0x0A87
    CFollowerSlot m_aFollowers[12];  // 0x0A88..0x1117
    int m_pad1118[11];               // 0x1118..0x1143
    unsigned char m_nActiveFollower; // 0x1144
    unsigned char m_pad1145[3];
    int m_pad1148[58];               // 0x1148..0x122F
    int m_bFollowersLocked;          // 0x1230

    unsigned char GetActiveVariant() {
        if (m_nActiveFollower != 0xFF) {
            return m_aFollowers[m_nActiveFollower].m_bVariant;
        }
        return 0;
    }
};

struct CClientExoApp {
    CPlayerData* GetPlayerData();
};

struct CAppManager {
    int m_pad00[40];          // 0x00..0x9F
    CClientExoApp* m_pClient; // 0xA0
    int m_padA4[4];           // 0xA4..0xB3
    CGuiManager* m_pGuiMgr;   // 0xB4
    CGuiManager* GetGuiMgr() { return m_pGuiMgr; }
    CClientExoApp* GetClient() { return m_pClient; }
};

struct C2DATable {
    void GetIntEntry(int nRow, const CExoString& sCol, int* pOut);
};

struct C2DATableList {
    C2DATable* GetTable(int nTableId);
};

struct CRules {
    C2DATableList* m_pTables;
    C2DATableList* GetTables() { return m_pTables; }
};

extern CAppManager* g_pAppManager;
extern CRules* g_pRules;

extern void OnAttackSupportClick(void*, void*);
extern void OnButtonFocusChange(void*, void*);
extern void OnClosePanelClick(void*, void*);
extern void OnPrevFollowerKey(void*, void*);
extern void OnNextFollowerKey(void*, void*);
extern void OnScrollDescUp(void*, void*);
extern void OnScrollDescDown(void*, void*);
extern void OnHenchButtonClick(void*, void*);

struct CGuiPanel {
    int m_pad04[9];              // 0x004..0x027 (vptr at 0x000)
    CGuiTitleOwner* m_pTitle;    // 0x028
    int m_pad2C[42];             // 0x02C..0x0D3 (total 0xD4 bytes)

    CGuiPanel(CGuiManager* pGuiMgr);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pCtrl, const CExoString& sName, int nP3);
    void BindPanelCallback(int nEvent, void* pReceiver, GuiCallbackFn pFn);
    void SetFocusedControl(void* pCtrl, int nP2);
    void FinalizeLayout();
};

struct CGuiPanelFollowers : public CGuiPanel {
    CGuiLabel m_lblUnused;            // 0x00D4..0x02C3
    CGuiButton m_aHenchButtons[13];   // 0x02C4..0x26B7
    CGuiButton m_btnUnused;           // 0x26B8..0x297B
    CGuiButton m_btnAttack;           // 0x297C..0x2C3F
    CGuiButton m_btnSupport;          // 0x2C40..0x2F03
    CGuiButton m_btnBack;             // 0x2F04..0x31C7
    CGuiLabel m_lblSelect;            // 0x31C8..0x33B7
    CGuiLabel m_lblMode;              // 0x33B8..0x35A7
    CGuiListBox m_lbDesc;             // 0x35A8..0x3AF3
    CGuiLabel m_lblLegend;            // 0x3AF4..0x3CE3
    CGuiLabel m_lblHench;             // 0x3CE4..0x3ED3

    void RefreshFollowers();
    void SelectFollower(int nFollowerId);
    void UpdateFollowerDisplay();

    CGuiPanelFollowers(CGuiManager* pGuiMgr);
};

CGuiPanelFollowers::CGuiPanelFollowers(CGuiManager* pGuiMgr)
    : CGuiPanel(pGuiMgr)
{
    LoadLayout("lti_henchmen");

    BindControl(&m_btnAttack, "ButtonAttack", 1);
    m_btnAttack.BindCallback(5, this, OnAttackSupportClick);
    m_btnAttack.BindCallback(0x29, this, OnAttackSupportClick);
    m_btnAttack.BindCallback(0x1d, this, OnButtonFocusChange);

    BindControl(&m_btnSupport, "ButtonSupport", 1);
    m_btnSupport.BindCallback(5, this, OnAttackSupportClick);
    m_btnSupport.BindCallback(0x29, this, OnAttackSupportClick);
    m_btnSupport.BindCallback(0x1d, this, OnButtonFocusChange);

    BindControl(&m_btnBack, "ButtonBack", 1);
    if (g_pAppManager->GetGuiMgr()->m_bAltBackLabel) {
        m_btnBack.GetInnerObj()->GetTextCtrl()->SetStrRef(0x1c236);
    }

    m_btnBack.BindCallback(5, pGuiMgr->GetPanel(0x2c), OnClosePanelClick);
    m_btnBack.BindCallback(0x29, pGuiMgr->GetPanel(0x2c), OnClosePanelClick);
    m_btnBack.BindCallback(0x1d, this, OnButtonFocusChange);

    BindPanelCallback(6, pGuiMgr->GetPanel(0x2c), OnClosePanelClick);
    BindPanelCallback(0x25, pGuiMgr->GetPanel(0x2c), OnClosePanelClick);
    BindPanelCallback(0x2e, this, OnPrevFollowerKey);
    BindPanelCallback(0x2f, this, OnNextFollowerKey);

    m_pTitle->GetTitleText(0x1fce3)->ShowTitle();

    BindControl(&m_lblSelect, "lSelect", 1);
    BindControl(&m_lblMode, "lMode", 1);
    BindControl(&m_lblLegend, "Llegend", 1);
    BindControl(&m_lblHench, "Lhen", 1);
    BindControl(&m_lbDesc, "lbDesc", 1);

    m_lbDesc.SetScrollBounds(0.01f, 1000.0f);

    BindPanelCallback(3, this, OnScrollDescUp);
    BindPanelCallback(4, this, OnScrollDescDown);

    m_lblSelect.SetDisabled();

    CExoString sSuffix("_ButtonHench");
    CExoString sButtonName;

    CPlayerData* pPlayer = g_pAppManager->GetClient()->GetPlayerData();
    int nActiveFollower = pPlayer ? pPlayer->m_nActiveFollower : 0;
    if (nActiveFollower > 13) {
        nActiveFollower = 0;
        m_btnAttack.m_tint.SetTint(1.0f, 0.3f, 0.1f, 0.5f, 0, 1);
        m_btnAttack.m_nFlags = (m_btnAttack.m_nFlags & 0xffffffc7) | 4;
        m_btnSupport.m_tint.SetTint(1.0f, 0.3f, 0.1f, 0.5f, 0, 1);
        m_btnSupport.m_nFlags = (m_btnSupport.m_nFlags & 0xffffffc7) | 4;
    }

    int nGuiIndex = -1;
    C2DATable* pTable = g_pRules->GetTables()->GetTable(0x54);

    for (int i = 0; i < 13; i++) {
        pTable->GetIntEntry(i, "GUIIndex", &nGuiIndex);
        if (nGuiIndex != -1) {
            sButtonName = CExoString(nGuiIndex + 1) + sSuffix;
            BindControl(&m_aHenchButtons[nGuiIndex], sButtonName, 1);
            m_aHenchButtons[nGuiIndex].SetUserData(i);
            m_aHenchButtons[nGuiIndex].BindCallback(0x1d, this, OnButtonFocusChange);
            m_aHenchButtons[nGuiIndex].BindCallback(5, this, OnHenchButtonClick);
            m_aHenchButtons[nGuiIndex].BindCallback(0x29, this, OnHenchButtonClick);
            m_aHenchButtons[nGuiIndex].BindCallback(0x1d, this, OnButtonFocusChange);
        }
    }

    BindPanelCallback(0xe, this, OnScrollDescDown);
    BindPanelCallback(0x1a, this, OnScrollDescUp);
    FinalizeLayout();
    RefreshFollowers();

    if (nActiveFollower == 10 && pPlayer) {
        int nVar = pPlayer->GetActiveVariant();
        nActiveFollower = (nVar != 0) ? 8 : 7;
    }

    pTable->GetIntEntry(nActiveFollower, "GUIIndex", &nGuiIndex);
    if (nGuiIndex >= 0) {
        SetFocusedControl(&m_aHenchButtons[nGuiIndex], 0);
        SelectFollower(nActiveFollower);
    }

    UpdateFollowerDisplay();

    if (pPlayer->m_bFollowersLocked) {
        m_btnAttack.m_tint.SetTint(1.0f, 0.3f, 0.1f, 0.5f, 0, 1);
        m_btnAttack.m_nFlags = (m_btnAttack.m_nFlags & 0xffffffc7) | 4;
        m_btnSupport.m_tint.SetTint(1.0f, 0.3f, 0.1f, 0.5f, 0, 1);
        m_btnSupport.m_nFlags = (m_btnSupport.m_nFlags & 0xffffffc7) | 4;
        for (int j = 0; j < 13; j++) {
            m_aHenchButtons[j].m_tint.SetTint(1.0f, 0.3f, 0.1f, 0.5f, 0, 1);
        }
    }
}
