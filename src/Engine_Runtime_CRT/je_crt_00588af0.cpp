// Function: je_crt_00588af0
// Address:  0x00588af0 (3807 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:12:28.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00588af0
/*
 * Notes:
 * Constructs the Martial Style Level-Up GUI panel CGuiStyleLevelUp::CGuiStyleLevelUp(CGuiManager* pGuiManager, CWarStyleEntry* pStyle) (size 0x3140 bytes, Engine_Runtime_CRT / Warriors GUI subsystem).
 * 
 * Key Struct Layout:
 * - Inherits CGuiPanel (+0x00..0xd3); +0x00d4 C2DA* m_pLevelUp2DA (allocated via new C2DA()).
 * - Member controls: 9 CGuiLabel headers/readouts (+0xd8..+0x1247), CGuiListBox m_lbDesc (+0x1248, 0x54cB), CGuiButton m_btnBack (+0x1794), 4 stat CGuiLabels (+0x1a58 Power/Speed/Range/Special), CAuroraArray<CGuiIconButton> m_aIcons (+0x2218, element stride 0x38cB), 4 CGuiProgressBar meters (+0x2224..+0x2ad3, 0x22cB each), and up/down CGuiButtons (+0x2ad4, +0x2d98).
 * - Tail state: +0x305c CWarStyleEntry* m_pOriginalStyle, +0x3060 CWarStyleEntry m_WorkingStyle (+0x05 m_nLevel), +0x3128 m_nSelectedRow, +0x312c m_nMode (1), +0x3130 m_bDirty, +0x3134 m_nTotalStylePoints, +0x3138 m_nNextLevel, +0x313c m_nAvailableStylePoints.
 * 
 * Algorithm & Modding Hooks:
 * Reads style 2DA (ID 0x12) columns 0x04 (level-up map row), 0x1d/0x1f/0x21/0x23 (Power/Speed/Range/Special bar values), and 0x1e/0x20/0x22/0x24 (label StrRefs). Resolves the style's level-up table from 2DA 0x4d via optional Excel ("Workbook"/"LevelUpWorksheet") with fallback to "LevelUp2DA". Copies pStyle into m_WorkingStyle, loads layout "lti_stylelevel", configures lbDesc margins (3,-4) and (4,4), allocates 15 icon buttons ("bIcon1".."bIcon15") with "ui_impact" highlight textures and click/focus handlers, binds stat labels/progress bars and panel events, loads active player style points (+0x83c), advances through current style levels plus next preview level via AdvanceLevel(0,1), focuses m_aIcons[0], and calls UpdateDisplay/UpdateSelection. Modders editing style upgrade trees can modify 2DA 0x12/0x4d or the 15-icon bIcon grid in lti_stylelevel.
 */

struct CExoDebug {
    void AssertLog(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_pad0[2];
    CExoDebug* m_pDebug; // 0x08
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* sz);
    CExoString(int nVal);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
};

struct CResRef {
    int m_resRef[4];
    CResRef(const char* sz);
    CResRef(const CExoString& s);
};

struct C2DA {
    int m_pad0[33]; // 0x84 bytes

    C2DA();
    int GetINTEntry(int nRow, int nCol, int* pOut);
    int GetINTEntry(int nRow, const CExoString& sCol, int* pOut);
    int GetCExoStringEntry(int nRow, const CExoString& sCol, CExoString* pOut);
    int LoadFromExcel(const CExoString& sWorkbook, const CExoString& sWorksheet);
    void SetResRef(const CResRef& resRef, int bFlag);
    int Load2DArray();
};

struct CTwoDimArrays {
    int m_pad0[4];          // 0x00..0x0f
    int m_bUseExcel;        // 0x10

    C2DA* Get2DA(int nId);
    int GetUseExcel() const { return m_bUseExcel; }
};

struct CGameRules {
    CTwoDimArrays* m_p2DAs; // 0x00

    CTwoDimArrays* Get2DAs() const { return m_p2DAs; }
};

extern CGameRules* g_pRules;

template <typename T>
struct CAuroraArray {
    int m_nNum;
    int m_nArraySize;
    T* m_pArray;

    CAuroraArray() : m_nNum(0), m_nArraySize(0), m_pArray(0) {}
    ~CAuroraArray();

    void Allocate(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertLog(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pArray[nIndex];
    }

    __forceinline void SetSize(int nSize) {
        if (nSize < 0) {
            g_pExoBase->m_pDebug->AssertLog(0x75f, "../commoninclude\\exobase.h", 0);
        }
        if (nSize == 0) {
            if (m_pArray) {
                delete[] m_pArray;
                m_pArray = 0;
                m_nArraySize = 0;
            }
        } else {
            Allocate(nSize);
        }
        m_nNum = nSize;
    }
};

struct CGuiText {
    int m_pad0[14]; // 0x38 bytes

    void SetStrRef(int nStrRef);
};

struct CGuiPanel;
typedef void (*GuiEventCallback)(CGuiPanel*, int);

struct CGuiControl {
    int m_pad0[14]; // 0x04..0x3b

    virtual void Slot00();  // +0x00
    virtual void Slot01();  // +0x04
    virtual void Slot02();  // +0x08
    virtual void Slot03();  // +0x0c
    virtual void Slot04();  // +0x10
    virtual void Slot05();  // +0x14
    virtual void SetMargin(int nSide, int nVal); // +0x18

    void RegisterEvent(int nEventId, CGuiPanel* pTarget, GuiEventCallback pfn);
};

struct CGuiLabel : public CGuiControl {
    int m_pad1[95];         // 0x3c..0x1b7
    CGuiText m_TextBox;     // 0x1b8..0x1ef (total 0x1f0)

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiListBox : public CGuiControl {
    int m_pad1[324];        // 0x3c..0x54b (total 0x54c)

    CGuiListBox();
    ~CGuiListBox();
};

struct CGuiButton : public CGuiControl {
    int m_pad1[162];        // 0x3c..0x2c3 (total 0x2c4)

    CGuiButton();
    ~CGuiButton();
};

struct CGuiProgressBar : public CGuiControl {
    int m_pad1[124];        // 0x3c..0x22b (total 0x22c)

    CGuiProgressBar();
    ~CGuiProgressBar();
    void SetProgress(int nVal, int bFlag);
};

struct CGuiBorder {
    int m_pad0[21]; // 0x58 bytes with vptr

    virtual void Slot00();
    virtual void CopyFrom(CGuiBorder* pOther); // +0x04
};

struct CGuiHighlight {
    int m_pad0[27]; // 0x6c bytes

    void SetTextureImpl(const CResRef& resRef, int bFlag);
    void SetTexture(const CResRef& resRef, int bFlag = 0) { SetTextureImpl(resRef, bFlag); }
};

struct CGuiIconButton : public CGuiControl {
    int m_pad1[28];                 // 0x3c..0xab
    CGuiBorder m_NormalBorder;      // 0xac..0x103
    int m_pad2[48];                 // 0x104..0x1c3
    CGuiHighlight m_NormalHighlight;// 0x1c4..0x22f
    int m_pad3[38];                 // 0x230..0x2c7
    CGuiBorder m_ActiveBorder;      // 0x2c8..0x31f
    CGuiHighlight m_ActiveHighlight;// 0x320..0x38b (total 0x38c)
};

struct CGuiManager;

struct CGuiPanel {
    int m_pad0[52];         // 0x04..0xd3 (total 0xd4)

    CGuiPanel(CGuiManager* pGuiManager);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void RegisterEvent(int nEventId, CGuiPanel* pTarget, GuiEventCallback pfn);
    void BindControl(CGuiControl* pCtrl, const CExoString& sName, int bRequired);
    void FinalizeLayout();
    void SetFocusedControl(CGuiControl* pCtrl, int bFlag);
};

struct CWarStyleEntry {
    int m_nStyleId;             // 0x00
    unsigned char m_nSchool;    // 0x04
    unsigned char m_nLevel;     // 0x05
    unsigned char m_pad0[2];    // 0x06..0x07
    int m_pad1[28];             // 0x08..0x77
    int m_nNameStrRef;          // 0x78
    int m_pad2[19];             // 0x7c..0xc7 (total 0xc8)

    CWarStyleEntry();
    ~CWarStyleEntry();
    void CopyFrom(const CWarStyleEntry* pOther);
};

struct CWarPlayer {
    int m_pad0[527];            // 0x000..0x83b
    int m_nStylePoints;         // 0x83c
};

struct CClientObjectManager {
    CWarPlayer* GetActivePlayer();
};

struct CClientExoApp {
    int m_pad0[40];                 // 0x00..0x9f
    CClientObjectManager* m_pObjMgr;// 0xa0
};

extern CClientExoApp* g_pClientExoApp;

extern void OnStyleLevelBack(CGuiPanel*, int);
extern void OnStyleLevelFocus(CGuiPanel*, int);
extern void OnStyleLevelEvent2E(CGuiPanel*, int);
extern void OnStyleLevelEvent2F(CGuiPanel*, int);
extern void OnStyleLevelIconClick(CGuiPanel*, int);
extern void OnStyleLevelEvent19(CGuiPanel*, int);
extern void OnStyleLevelEventD(CGuiPanel*, int);
extern void OnStyleLevelEvent12(CGuiPanel*, int);
extern void OnStyleLevelEvent16(CGuiPanel*, int);
extern void OnStyleLevelEventE(CGuiPanel*, int);
extern void OnStyleLevelEvent1A(CGuiPanel*, int);

struct CGuiStyleLevelUp : public CGuiPanel {
    C2DA* m_pLevelUp2DA;                // 0x00d4
    CGuiLabel m_lblStyleName;           // 0x00d8
    CGuiLabel m_lblOption1;             // 0x02c8
    CGuiLabel m_lblOption2;             // 0x04b8
    CGuiLabel m_lblOption3;             // 0x06a8
    CGuiLabel m_lblDescription;         // 0x0898
    CGuiLabel m_lblPoints;              // 0x0a88
    CGuiLabel m_lblPointsNum;           // 0x0c78
    CGuiLabel m_lblCost;                // 0x0e68
    CGuiLabel m_lblCostNum;             // 0x1058
    CGuiListBox m_lbDesc;               // 0x1248
    CGuiButton m_btnBack;               // 0x1794
    CGuiLabel m_lblPower;               // 0x1a58
    CGuiLabel m_lblSpeed;               // 0x1c48
    CGuiLabel m_lblRange;               // 0x1e38
    CGuiLabel m_lblSpecial;             // 0x2028
    CAuroraArray<CGuiIconButton> m_aIcons; // 0x2218
    CGuiProgressBar m_pbPower;          // 0x2224
    CGuiProgressBar m_pbSpeed;          // 0x2450
    CGuiProgressBar m_pbRange;          // 0x267c
    CGuiProgressBar m_pbSpecial;        // 0x28a8
    CGuiButton m_btnUp;                 // 0x2ad4
    CGuiButton m_btnDown;               // 0x2d98
    CWarStyleEntry* m_pOriginalStyle;   // 0x305c
    CWarStyleEntry m_WorkingStyle;      // 0x3060
    int m_nSelectedRow;                 // 0x3128
    int m_nMode;                        // 0x312c
    unsigned char m_bDirty;             // 0x3130
    unsigned char m_padTail[3];         // 0x3131..0x3133
    int m_nTotalStylePoints;            // 0x3134
    int m_nNextLevel;                   // 0x3138
    int m_nAvailableStylePoints;        // 0x313c

    CGuiStyleLevelUp(CGuiManager* pGuiManager, CWarStyleEntry* pStyle);
    virtual ~CGuiStyleLevelUp();

    void AdvanceLevel(int nArg0, int nArg1);
    void UpdateDisplay();
    void UpdateSelection();
};

CGuiStyleLevelUp::CGuiStyleLevelUp(CGuiManager* pGuiManager, CWarStyleEntry* pStyle) : CGuiPanel(pGuiManager) {
    C2DA* pStyles2DA = g_pRules->m_p2DAs->Get2DA(0x12);
    int nLevelUpRow;
    int nPowerVal;
    int nSpecialVal;
    int nRangeStrRef;
    int nSpecialStrRef;
    int nSpeedVal;
    int nRangeVal;
    int nSpeedStrRef;
    int nPowerStrRef;

    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x4, &nLevelUpRow);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x1d, &nPowerVal);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x1f, &nSpeedVal);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x21, &nRangeVal);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x23, &nSpecialVal);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x1e, &nPowerStrRef);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x20, &nSpeedStrRef);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x22, &nRangeStrRef);
    pStyles2DA->GetINTEntry(pStyle->m_nStyleId, 0x24, &nSpecialStrRef);

    int nStyleNameStrRef = pStyle->m_nNameStrRef;

    C2DA* pLevelMap2DA = g_pRules->m_p2DAs->Get2DA(0x4d);
    int bUseExcel = 0;
    pLevelMap2DA->GetINTEntry(nLevelUpRow, "UseExcel", &bUseExcel);

    m_pLevelUp2DA = new C2DA();

    int bLoadFrom2DA = 1;
    if (g_pRules->Get2DAs()->GetUseExcel() && bUseExcel) {
        CExoString sWorkbook;
        CExoString sWorksheet;
        pLevelMap2DA->GetCExoStringEntry(nLevelUpRow, "Workbook", &sWorkbook);
        pLevelMap2DA->GetCExoStringEntry(nLevelUpRow, "LevelUpWorksheet", &sWorksheet);
        bLoadFrom2DA = !m_pLevelUp2DA->LoadFromExcel(sWorkbook, sWorksheet);
    }
    if (bLoadFrom2DA) {
        CExoString s2DAName;
        pLevelMap2DA->GetCExoStringEntry(nLevelUpRow, "LevelUp2DA", &s2DAName);
        m_pLevelUp2DA->SetResRef(s2DAName, 0);
        m_pLevelUp2DA->Load2DArray();
    }

    m_pOriginalStyle = pStyle;
    m_WorkingStyle.CopyFrom(pStyle);

    m_bDirty = 0;
    m_nSelectedRow = 0;
    m_nMode = 1;

    LoadLayout("lti_stylelevel");

    BindControl(&m_lblStyleName, "lStyleName", 1);
    m_lblStyleName.m_TextBox.SetStrRef(nStyleNameStrRef);

    BindControl(&m_lblDescription, "lDescription", 1);
    BindControl(&m_lblPoints, "lPoints", 1);
    BindControl(&m_lblPointsNum, "lPointsNum", 1);
    BindControl(&m_lblCost, "lCost", 1);
    BindControl(&m_lblCostNum, "lCostNum", 1);

    BindControl(&m_lbDesc, "lbDesc", 1);
    m_lbDesc.SetMargin(3, -4);
    m_lbDesc.SetMargin(4, 4);

    BindControl(&m_btnBack, "ButtonBack", 1);
    m_btnBack.RegisterEvent(0x5, this, OnStyleLevelBack);
    m_btnBack.RegisterEvent(0x29, this, OnStyleLevelBack);
    m_btnBack.RegisterEvent(0x1d, this, OnStyleLevelFocus);

    RegisterEvent(0x6, this, OnStyleLevelBack);
    RegisterEvent(0x25, this, OnStyleLevelBack);
    RegisterEvent(0x2e, this, OnStyleLevelEvent2E);
    RegisterEvent(0x2f, this, OnStyleLevelEvent2F);

    BindControl(&m_lblOption1, "lOption1", 1);
    BindControl(&m_lblOption2, "lOption2", 1);
    BindControl(&m_lblOption3, "lOption3", 1);

    m_aIcons.SetSize(15);
    int nNumIcons = m_aIcons.m_nNum;
    CExoString sIconPrefix("bIcon");
    CExoString sIconName;
    for (int i = 0; i < nNumIcons; i++) {
        m_aIcons[i].m_NormalHighlight.SetTexture("ui_impact");
        sIconName = sIconPrefix + CExoString(i + 1);
        BindControl(&m_aIcons[i], sIconName, 1);
        m_aIcons[i].m_ActiveBorder.CopyFrom(&m_aIcons[i].m_NormalBorder);
        m_aIcons[i].m_ActiveHighlight.SetTexture("ui_impact");
        m_aIcons[i].RegisterEvent(0x5, this, OnStyleLevelIconClick);
        m_aIcons[i].RegisterEvent(0x29, this, OnStyleLevelIconClick);
        m_aIcons[i].RegisterEvent(0x1d, this, OnStyleLevelFocus);
    }

    BindControl(&m_lblPower, "LabelPower", 1);
    if (nPowerStrRef > 0) {
        m_lblPower.m_TextBox.SetStrRef(nPowerStrRef);
    }
    BindControl(&m_lblSpeed, "LabelSpeed", 1);
    if (nSpeedStrRef > 0) {
        m_lblSpeed.m_TextBox.SetStrRef(nSpeedStrRef);
    }
    BindControl(&m_lblRange, "LabelRange", 1);
    if (nRangeStrRef > 0) {
        m_lblRange.m_TextBox.SetStrRef(nRangeStrRef);
    }
    BindControl(&m_lblSpecial, "LabelSpecial", 1);
    if (nSpecialStrRef > 0) {
        m_lblSpecial.m_TextBox.SetStrRef(nSpecialStrRef);
    }

    BindControl(&m_pbPower, "PBPower", 1);
    m_pbPower.SetProgress(nPowerVal, 0);
    BindControl(&m_pbSpeed, "PBSpeed", 1);
    m_pbSpeed.SetProgress(nSpeedVal, 0);
    BindControl(&m_pbRange, "PBRange", 1);
    m_pbRange.SetProgress(nRangeVal, 0);
    BindControl(&m_pbSpecial, "PBSpecial", 1);
    m_pbSpecial.SetProgress(nSpecialVal, 0);

    BindControl(&m_btnUp, "bUp", 1);
    BindControl(&m_btnDown, "bDown", 1);

    RegisterEvent(0x19, this, OnStyleLevelEvent19);
    RegisterEvent(0xd, this, OnStyleLevelEventD);
    RegisterEvent(0x12, this, OnStyleLevelEvent12);
    RegisterEvent(0x16, this, OnStyleLevelEvent16);
    RegisterEvent(0xe, this, OnStyleLevelEventE);
    RegisterEvent(0x1a, this, OnStyleLevelEvent1A);

    FinalizeLayout();

    int nStylePoints = g_pClientExoApp->m_pObjMgr->GetActivePlayer()->m_nStylePoints;
    m_nTotalStylePoints = nStylePoints;
    m_nAvailableStylePoints = nStylePoints;

    for (int i = 0; i < m_WorkingStyle.m_nLevel; i++) {
        AdvanceLevel(0, 1);
    }
    m_nNextLevel = m_WorkingStyle.m_nLevel + 1;
    AdvanceLevel(0, 1);

    SetFocusedControl(&m_aIcons[0], 0);
    UpdateDisplay();
    UpdateSelection();
}
