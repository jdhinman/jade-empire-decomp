// Function: je_crt_0053e560
// Address:  0x0053e560 (2955 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:19:52.975Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e560
/*
 * Notes:
 * Constructor for the character selection UI panel (`CGuiCharSelectPanel::CGuiCharSelectPanel(CGuiScreen* pScreen)`), responsible for loading the `lti_char_select2` layout, binding all 28 child controls, wiring input/navigation callbacks, loading playable character definitions and preview models, and selecting a randomized starting character.
 * 
 * Class layout and key offsets:
 * - Inherits from `CGuiPanel` (`0xd4` bytes, `m_rRect` at `+0x04..+0x13`).
 * - Core state: `m_nState` (`+0xd4`, init `0`), `m_nSelectedCharacter` (`+0xd8`, init `-1`), `m_sCurrentTag` (`+0xdc`), `m_modelPreview` (`+0xe8`, `0x9c` B).
 * - Embedded controls: 11 `CGuiLabel` members (`0x1f0` B each), 3 `CGuiProgressBar` (`0x22c` B each: Mind/Body/Spirit), 1 `CGuiListBox` (`0x54c` B at `+0x220c`), 6 `CGuiButton` (`0x2c4` B each: `bNameStr`, `ButtonAccept`, `ButtonTechnique`, `ButtonBack`, `ButtonHelp`, `ButtonMaster`), and 6 stat/border `CGuiLabel` members (`+0x352c..+0x40cb`).
 * - Trailing fields: `m_nDisplayFlags` (`+0x40cc`), `m_pTempBuffer` (`+0x40d0`), `m_bIsActive` (`+0x40d8`), `m_nAnimationMode` (`+0x40e0`), `m_aCharacters` (`CAuroraArray<CCharSelectEntry*>` at `+0x40e4`), and `m_aSecondaryList` (`+0x40f0`).
 * 
 * Algorithm and side effects:
 * 1. Initializes fields, loads `lti_char_select2`, registers 8 panel event handlers and binds 6 primary buttons with their click/confirm/focus callbacks; hides `m_btnHelp` (clears flag bit `2`) and tints `m_btnMaster` text `(1.0, 0.3, 0.05, 0.5)` if `g_pApp->m_bMasterDifficultyUnlocked` (`+0xed4c`) is zero.
 * 2. Tints screen control `0x6a` text `(0.0, 1.0, 0.05, 0.5)` and binds the remaining 22 label/progress/listbox controls.
 * 3. Updates layout, focuses `m_btnNameStr`, sets up navigation, applies panel bounds, loads character definitions and models, and chooses `nStartIdx = rand() % m_aCharacters.GetSize()`. In demo mode (`g_bDemoMode != 0`), advances circularly until finding an unlocked entry (`m_bLockedInDemo` at `+0x70 == 0`).
 * 4. Calls `SelectCharacter(0)`, resets `g_pApp->m_nCurrentCharIndex` (`+0x34`) to `0`, hides `m_lblDescStr`, and frees `m_pTempBuffer`.
 * 
 * Compiler details:
 * - MSVC 7.1 `/O2 /EHsc` (`sub esp, 0x24`, 61 EH unwind states `0x00..0x3c`, no `/GS`). Implicit `const char*` conversions for `LoadLayout` and `BindControl` emit `lea reg,[esp+0x18]; push reg` for all 29 temporary constructions.
 */

extern "C" int __cdecl rand();

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
};

class CResRef {
public:
    int m_nData[4];

    CResRef(const char* szName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    int m_nPadLead[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;
extern int g_bDemoMode;

struct SGuiRect {
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
};

template <typename T>
class CAuroraArray {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    CAuroraArray() : m_nNum(0), m_nAllocated(0), m_pElements(0) {}
    ~CAuroraArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    int GetSize() { return m_nNum; }
    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiText {
public:
    void SetColor(float fR, float fG, float fB, float fA, int nParam1, int nParam2);
};

class CGuiControl {
public:
    int m_nVtblOrHead;
    int m_nPadBeforeFlags[13];
    unsigned long m_nFlags;
    int m_nPadAfterFlags[6];
    CGuiText m_text;
};

class CGuiLabel {
public:
    int m_nPadBeforeFlags[14];
    unsigned long m_nFlags;
    int m_nPadAfterFlags[109];

    CGuiLabel();
    ~CGuiLabel();
    void ClearFlag(unsigned long f) { m_nFlags &= ~f; }
};

class CGuiButton {
public:
    int m_nPadBeforeFlags[14];
    unsigned long m_nFlags;
    int m_nPadAfterFlags[6];
    CGuiText m_text;
    int m_nPadAfterText[155];

    CGuiButton();
    ~CGuiButton();
    void RegisterEventHandler(int nEvent, void* pTarget, void* pCallback);
    void ClearFlag(unsigned long f) { m_nFlags &= ~f; }
};

class CGuiProgressBar {
public:
    int m_nData[139];

    CGuiProgressBar();
    ~CGuiProgressBar();
};

class CGuiListBox {
public:
    int m_nData[339];

    CGuiListBox();
    ~CGuiListBox();
};

class CGuiCharacterModel {
public:
    int m_nData[39];

    CGuiCharacterModel();
    ~CGuiCharacterModel();
};

class CGuiScreenButton {
public:
    int m_nPadBeforeText[32];
    CGuiText m_text;
};

class CGuiScreenManager {
public:
    CGuiScreenButton* GetControlById(int nControlId);
};

class CGuiScreen {
public:
    virtual CGuiScreenManager* GetManager();
};

class CCharSelectEntry {
public:
    int m_nPadBeforeDemo[28];
    int m_bLockedInDemo;
};

class CAppBase {
public:
    int m_nPadBeforeIndex[13];
    int m_nCurrentCharIndex;
    int m_nPadBeforeMaster[15173];
    int m_bMasterDifficultyUnlocked;
};

extern CAppBase* g_pApp;

class CGuiPanel {
public:
    SGuiRect m_rRect;
    int m_nPadPanel[48];

    CGuiPanel(CGuiScreen* pScreen);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& rLayout);
    void SetBounds(const SGuiRect& rBounds);
    void RegisterEventHandler(int nEvent, void* pTarget, void* pCallback);
    void BindControl(void* pControl, const CExoString& sControlName, int bRequired);
    void UpdateLayout();
    void SetFocusControl(void* pControl, int bFlag);
};

class CGuiCharSelectPanel : public CGuiPanel {
public:
    int m_nState;
    int m_nSelectedCharacter;
    CExoString m_sCurrentTag;
    CGuiCharacterModel m_modelPreview;
    CGuiLabel m_lblLegend;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblName;
    CGuiButton m_btnNameStr;
    CGuiLabel m_lblDescStr;
    CGuiLabel m_lblStyleStr;
    CGuiLabel m_lblStyle1;
    CGuiLabel m_lblStyle2;
    CGuiLabel m_lblMind;
    CGuiLabel m_lblSpirit;
    CGuiLabel m_lblBody;
    CGuiLabel m_lblArrowLeft;
    CGuiLabel m_lblArrowRight;
    CGuiProgressBar m_progMind;
    CGuiProgressBar m_progBody;
    CGuiProgressBar m_progSpirit;
    CGuiListBox m_lstDescStr;
    CGuiButton m_btnAccept;
    CGuiButton m_btnTechnique;
    CGuiButton m_btnBack;
    CGuiButton m_btnHelp;
    CGuiButton m_btnMaster;
    CGuiLabel m_lblStatDesc;
    CGuiLabel m_lblStatDescTitle;
    CGuiLabel m_lblModelBorder;
    CGuiLabel m_lblBodyStat;
    CGuiLabel m_lblMindStat;
    CGuiLabel m_lblSpiritStat;
    int m_nDisplayFlags;
    int* m_pTempBuffer;
    int m_nReservedA;
    int m_bIsActive;
    int m_nReservedB;
    int m_nAnimationMode;
    CAuroraArray<CCharSelectEntry*> m_aCharacters;
    CAuroraArray<void*> m_aSecondaryList;

    CGuiCharSelectPanel(CGuiScreen* pScreen);
    virtual ~CGuiCharSelectPanel();

    void SetupButtonNavigation();
    void LoadCharacterDefinitions();
    void LoadCharacterModels();
    void SelectCharacter(int bNotify);

    static void OnPanelNavPrev();
    static void OnPanelNavNext();
    static void OnPanelPagePrev();
    static void OnPanelPageNext();
    static void OnCancel();
    static void OnModelRotateLeft();
    static void OnModelRotateRight();
    static void OnButtonFocus();
    static void OnAccept();
    static void OnTechnique();
    static void OnHelp();
    static void OnMaster();
    static void OnNameNavPrev();
    static void OnNameCycle();
    static void OnNameConfirm();
    static void OnNameFocusLost();
};

CGuiCharSelectPanel::CGuiCharSelectPanel(CGuiScreen* pScreen) : CGuiPanel(pScreen) {
    m_nState = 0;
    m_nSelectedCharacter = -1;
    m_nDisplayFlags = 0;
    m_nAnimationMode = 0;
    m_pTempBuffer = 0;

    LoadLayout("lti_char_select2");

    RegisterEventHandler(0x14, this, (void*)OnPanelNavPrev);
    RegisterEventHandler(0x18, this, (void*)OnPanelNavNext);
    RegisterEventHandler(0x1a, this, (void*)OnPanelPagePrev);
    RegisterEventHandler(0x0e, this, (void*)OnPanelPageNext);
    RegisterEventHandler(0x25, this, (void*)OnCancel);
    RegisterEventHandler(0x06, this, (void*)OnCancel);
    RegisterEventHandler(0x2e, this, (void*)OnModelRotateLeft);
    RegisterEventHandler(0x2f, this, (void*)OnModelRotateRight);

    BindControl(&m_btnBack, "ButtonBack", 1);
    BindControl(&m_btnAccept, "ButtonAccept", 1);
    BindControl(&m_btnTechnique, "ButtonTechnique", 1);
    BindControl(&m_btnHelp, "ButtonHelp", 1);
    BindControl(&m_btnNameStr, "bNameStr", 1);
    BindControl(&m_btnMaster, "ButtonMaster", 1);

    m_btnBack.RegisterEventHandler(0x05, this, (void*)OnCancel);
    m_btnBack.RegisterEventHandler(0x29, this, (void*)OnCancel);
    m_btnBack.RegisterEventHandler(0x1d, this, (void*)OnButtonFocus);

    m_btnAccept.RegisterEventHandler(0x05, this, (void*)OnAccept);
    m_btnAccept.RegisterEventHandler(0x29, this, (void*)OnAccept);
    m_btnAccept.RegisterEventHandler(0x1d, this, (void*)OnButtonFocus);

    m_btnTechnique.RegisterEventHandler(0x05, this, (void*)OnTechnique);
    m_btnTechnique.RegisterEventHandler(0x29, this, (void*)OnTechnique);
    m_btnTechnique.RegisterEventHandler(0x1d, this, (void*)OnButtonFocus);

    m_btnHelp.RegisterEventHandler(0x05, this, (void*)OnHelp);
    m_btnHelp.RegisterEventHandler(0x29, this, (void*)OnHelp);
    m_btnHelp.RegisterEventHandler(0x1d, this, (void*)OnButtonFocus);
    m_btnHelp.ClearFlag(2);

    m_btnMaster.RegisterEventHandler(0x05, this, (void*)OnMaster);
    m_btnMaster.RegisterEventHandler(0x29, this, (void*)OnMaster);
    m_btnMaster.RegisterEventHandler(0x1d, this, (void*)OnButtonFocus);

    int bUnlocked = g_pApp->m_bMasterDifficultyUnlocked;
    if (!bUnlocked) {
        m_btnMaster.m_text.SetColor(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
    }

    m_btnNameStr.RegisterEventHandler(0x12, this, (void*)OnNameNavPrev);
    m_btnNameStr.RegisterEventHandler(0x16, this, (void*)OnPanelNavNext);
    m_btnNameStr.RegisterEventHandler(0x22, this, (void*)OnNameCycle);
    m_btnNameStr.RegisterEventHandler(0x29, this, (void*)OnNameConfirm);
    m_btnNameStr.RegisterEventHandler(0x1d, this, (void*)OnButtonFocus);
    m_btnNameStr.RegisterEventHandler(0x1e, this, (void*)OnNameFocusLost);

    CGuiScreenManager* pMgr = pScreen->GetManager();
    CGuiScreenButton* pCtrl = pMgr->GetControlById(0x6a);
    pCtrl->m_text.SetColor(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);

    BindControl(&m_lblLegend, "LabelLegend", 1);
    BindControl(&m_lblTitle, "TitleLabel", 1);
    BindControl(&m_lblArrowLeft, "LabelArrowLeft", 1);
    BindControl(&m_lblArrowRight, "LabelArrowRight", 1);
    BindControl(&m_lblName, "LabelName", 1);
    BindControl(&m_lblDescStr, "LabelDescStr", 1);
    BindControl(&m_lblStyleStr, "LabelStyleStr", 1);
    BindControl(&m_lblStyle1, "lStyle1", 1);
    BindControl(&m_lblStyle2, "lStyle2", 1);
    BindControl(&m_lblMind, "LabelMind", 1);
    BindControl(&m_lblSpirit, "LabelSpirit", 1);
    BindControl(&m_lblBody, "LabelBody", 1);
    BindControl(&m_progMind, "ProgressMind", 1);
    BindControl(&m_progBody, "ProgressBody", 1);
    BindControl(&m_progSpirit, "ProgressSpirit", 1);
    BindControl(&m_lstDescStr, "ListBoxDescStr", 1);
    BindControl(&m_lblStatDesc, "LabelStatDesc", 1);
    BindControl(&m_lblStatDescTitle, "LabelStatDescT", 1);
    BindControl(&m_lblModelBorder, "LabelModelBorder", 1);
    BindControl(&m_lblBodyStat, "LabelBodyStat", 1);
    BindControl(&m_lblMindStat, "LabelMindStat", 1);
    BindControl(&m_lblSpiritStat, "LabelSpiritStat", 1);

    UpdateLayout();
    SetFocusControl(&m_btnNameStr, 0);
    SetupButtonNavigation();

    SGuiRect rBounds = m_rRect;
    SetBounds(rBounds);

    LoadCharacterDefinitions();
    LoadCharacterModels();

    int nStartIdx = rand() % m_aCharacters.GetSize();
    m_nSelectedCharacter = nStartIdx;
    if (g_bDemoMode) {
        do {
            if (!m_aCharacters[m_nSelectedCharacter]->m_bLockedInDemo) {
                break;
            }
            m_nSelectedCharacter = (m_nSelectedCharacter + 1) % m_aCharacters.m_nNum;
        } while (m_nSelectedCharacter != nStartIdx);
    }

    m_bIsActive = 0;
    SelectCharacter(0);
    g_pApp->m_nCurrentCharIndex = 0;
    m_lblDescStr.ClearFlag(2);
    delete m_pTempBuffer;
    m_pTempBuffer = 0;
}
