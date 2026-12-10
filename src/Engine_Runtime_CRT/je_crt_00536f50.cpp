// Function: je_crt_00536f50
// Address:  0x00536f50 (2750 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:20:56.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00536f50
/*
 * Notes:
 * Constructor for CGuiPanelAmuletInv (derived from CGuiPanelAmuletBase, total size 0x3d60 bytes), which builds the amulet and technique-gem inventory screen in the Jade Empire UI.
 * 
 * Parameters and key layout:
 * - pGuiMgr (CGuiManager*, passed to CGuiPanelAmuletBase::CGuiPanelAmuletBase): parent GUI manager providing FindOverlay(0x2c) for panel dismissal and GetParentManager()->FindOverlay(0x6a)->SetVisible(1) to reveal the background overlay.
 * - Derived button controls constructed at +0x3250 (m_btnSelect), +0x3514 (m_btnStats), +0x37d8 (m_btnOrganize), and +0x3a9c (m_btnBack), each 0x2c4 bytes.
 * - Base panel fields at +0x00d4 (m_lbGems), +0x0620 (m_lblAmulet), +0x0810 (m_ctrlScroll), +0x0a00 (m_lbDescription), +0x113c/+0x132c/+0x151c/+0x170c/+0x287c/+0x2e4c/+0x303c (labels), +0x3230 (m_pSlots array of 0x38c-byte CAmuletSlotControl), +0x3238 (m_nNumSlots), and +0x323c (m_pAmuletData with m_nAmuletType at +0x3c).
 * 
 * Algorithm and side effects:
 * 1. Loads layout resource "lti_amuletinv", binds controls (conditionally binding LabelAmulet when m_pAmuletData->GetAmuletType() != 0), overrides m_btnBack text with StrRef 0x1c236 when g_pClientApp->GetGuiSys()->m_nFlag88 is set, and registers hover/unhover/click/close events on buttons, m_lbGems, and the panel.
 * 2. Evaluates bNoAmulet (no amulet equipped and player m_nGemCount == 0), binds LabelNoAmulet when true, allocates m_nNumSlots CAmuletSlotControl instances via operator new[] + __ehvec_ctor, and loops to bind "LabelSlot_1".."LabelSlot_N", copy slot sub-data, apply "ui_impact" border texture, and set per-slot pulse speeds from g_afAmuletPulse[1..N].
 * 3. Sets amulet border pulse from g_afAmuletPulse[0], binds Select/Stats/Organize activation callbacks when !bNoAmulet and g_nGameMode != 1, switches on m_nAmuletType (1..4 via jump table) to set "ui_amulet_1".."ui_amulet_4", refreshes layout, configures m_ctrlScroll and m_lbDescription scroll parameters (0.01f / 0), calls InitAmuletSlots(0), applies fade states for mode/cutscene/empty-gem conditions, focuses m_btnBack or m_btnSelect, and refreshes gem list and amulet display.
 * 
 * Compiler details: MSVC 7.1 (/O2 /EHsc) uses 24 SEH unwind states, packs bNoAmulet into the dead pGuiMgr stack parameter slot, and emits a 4-entry switch jump table plus inline SetPulse/SetBorderTexture/SetScrollSpeed/SetScrollPos helpers.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(int nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
};

struct CResRef
{
    int m_nData[4];

    CResRef(const char* pStr);
};

struct CGuiOverlay
{
    virtual void VStub00();
    virtual void VStub04();
    virtual void VStub08();
    virtual void VStub0C();
    virtual void VStub10();
    virtual void VStub14();
    virtual void VStub18();
    virtual void VStub1C();
    virtual void VStub20();
    virtual void VStub24();
    virtual void VStub28();
    virtual void VStub2C();
    virtual void VStub30();
    virtual void VStub34();
    virtual void VStub38();
    virtual void SetVisible(int bVisible); // +0x3c
};

struct CGuiManager
{
    virtual CGuiManager* GetParentManager(); // +0x00

    CGuiOverlay* FindOverlay(int nId);
};

struct CGuiSystemInfo
{
    int m_pad00[34];
    int m_nFlag88; // +0x88
};

struct CPlayerObject
{
    int m_pad00[644];
    int m_nGemCount;    // +0xa10
    int m_padA14[519];
    int m_bInCutscene;  // +0x1230
};

struct CClientModule
{
    CPlayerObject* GetPlayer();
};

struct CClientApp
{
    int m_pad00[40];
    CClientModule* m_pModule;   // +0xa0
    int m_padA4[4];
    CGuiSystemInfo* m_pGuiSys;  // +0xb4
    CGuiSystemInfo* GetGuiSys() { return m_pGuiSys; }
};

extern CClientApp* g_pClientApp;
extern int g_nGameMode;
extern float g_afAmuletPulse[8];

struct CGuiFadeController
{
    void SetFade(float fStart, float fEnd, float fDuration, int nArg4, int nArg5, int bFlag);
};

struct CGuiText
{
    int m_pad00[4];
    void SetStrRef(unsigned int nStrRef);
};

struct CGuiTextOwner
{
    int m_pad00[163];
    CGuiText m_Text; // +0x28c
};

struct CGuiBorder
{
    int m_pad00[3];
    float m_fPulse; // +0x0c

    void SetTexture(const CResRef& resRef, int bFlag);
    void SetBorderTexture(const CResRef& resRef, int bFlag) { SetTexture(resRef, bFlag); }
    void SetPulse(float fPulse) { m_fPulse = fPulse; }
};

struct CGuiControlBase
{
    virtual void VStub00();
    virtual void VStub04();
    virtual void VStub08();
    virtual void VStub0C();
    virtual void VStub10();
    virtual void VStub14();
    virtual void VStub18();
    virtual void VStub1C();
    virtual void VStub20();
    virtual void VStub24();
    virtual void VStub28();
    virtual void VStub2C();
    virtual void VStub30();
    virtual void VStub34();
    virtual void VStub38();
    virtual void VStub3C();
    virtual void VStub40();
    virtual void VStub44();
    virtual CGuiTextOwner* GetTextOwner(); // +0x48

    int m_pad04[13];            // +0x04..+0x38
    unsigned int m_nFlags;      // +0x38
    int m_pad3c[6];             // +0x3c..+0x54
    CGuiFadeController m_Fade;  // +0x54 (size 1 byte -> padded to 4)

    void RegisterEvent(int nEvent, void* pTarget, void* pCallback);
    void SetFlags(unsigned int nClear, unsigned int nSet) { m_nFlags = (m_nFlags & ~nClear) | nSet; }
};

struct CGuiLabel : public CGuiControlBase
{
    int m_pad58[38];       // +0x58..+0xf0
    CGuiBorder m_Border;   // +0xf0..+0x100
    int m_pad100[60];      // +0x100..+0x1f0 (0x1f0 bytes)

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiScrollControl
{
    virtual void VStub00();
    virtual void VStub04();
    virtual void VStub08();
    virtual void VStub0C();
    virtual void VStub10();
    virtual void VStub14();
    virtual void VStub18();
    virtual void VStub1C();
    virtual void VStub20();
    virtual void VStub24();
    virtual void VStub28();
    virtual void VStub2C();
    virtual void VStub30();
    virtual void VStub34();
    virtual void VStub38();
    virtual void VStub3C();
    virtual void VStub40();
    virtual void VStub44();
    virtual void VStub48();
    virtual void VStub4C();
    virtual void VStub50();
    virtual void VStub54();
    virtual void VStub58();
    virtual void VStub5C();
    virtual void VStub60();
    virtual void VStub64();
    virtual void VStub68();
    virtual void SetRange(int nMax, int nCur); // +0x6c

    int m_pad04[123]; // +0x04..+0x1f0 (0x1f0 bytes)
};

struct CGuiListBox : public CGuiControlBase
{
    int m_pad58[303];            // +0x58..+0x514
    unsigned short m_nPad514;    // +0x514
    unsigned char m_nListFlags;  // +0x516
    unsigned char m_nPad517;     // +0x517
    int m_pad518[3];             // +0x518..+0x524
    int m_nScrollMax;            // +0x524
    int m_pad528[4];             // +0x528..+0x538
    float m_fScrollA;            // +0x538
    float m_fScrollB;            // +0x53c
    int m_nScrollC;              // +0x540
    int m_nScrollD;              // +0x544
    int m_nPad548;               // +0x548..+0x54c (0x54c bytes)

    CGuiListBox();
    ~CGuiListBox();
    void SetListMode(int nMode);
    void SetListFlag2() { m_nListFlags |= 2; }
    void SetScrollSpeed(float fVal) { m_fScrollA = m_fScrollB = fVal; }
    void SetScrollPos(int nVal) { m_nScrollC = m_nScrollD = nVal; }
};

struct CGuiButton : public CGuiControlBase
{
    int m_pad58[155]; // +0x58..+0x2c4 (0x2c4 bytes)

    CGuiButton();
    ~CGuiButton();
};

struct CSlotSub2C8
{
    virtual void VStub00();
    virtual void CopyFrom(void* pSrc); // +0x04
};

struct CAmuletSlotControl
{
    int m_pad00[43];             // +0x00..+0xac
    int m_SubAC[21];             // +0xac..+0x100
    CGuiBorder m_Border100;      // +0x100..+0x110
    int m_pad110[110];           // +0x110..+0x2c8
    CSlotSub2C8 m_Sub2C8;        // +0x2c8..+0x2cc
    int m_pad2cc[21];            // +0x2cc..+0x320
    CGuiBorder m_ImpactBorder;   // +0x320..+0x330
    int m_pad330[23];            // +0x330..+0x38c (0x38c bytes)

    CAmuletSlotControl();
    ~CAmuletSlotControl();
};

struct CAmuletData
{
    int m_pad00[15];
    unsigned char m_nAmuletType; // +0x3c

    int GetNumSlots();
    unsigned char GetAmuletType() const { return m_nAmuletType; }
};

class CGuiPanelAmuletBase
{
public:
    virtual void VStub00();

    int m_pad04[52];                     // +0x0004..+0x00d4
    CGuiListBox m_lbGems;                // +0x00d4..+0x0620
    CGuiLabel m_lblAmulet;               // +0x0620..+0x0810
    CGuiScrollControl m_ctrlScroll;      // +0x0810..+0x0a00
    CGuiListBox m_lbDescription;         // +0x0a00..+0x0f4c
    CGuiLabel m_lblPadF4C;               // +0x0f4c..+0x113c
    CGuiLabel m_lblLegend;               // +0x113c..+0x132c
    CGuiLabel m_lblAmu;                  // +0x132c..+0x151c
    CGuiLabel m_lblNoAmulet;             // +0x151c..+0x170c
    CGuiLabel m_lblGemList;              // +0x170c..+0x18fc
    CGuiLabel m_lblFade1;                // +0x18fc..+0x1aec (+0x54 = 0x1950)
    CGuiLabel m_lblFade2;                // +0x1aec..+0x1cdc (+0x54 = 0x1b40)
    CGuiLabel m_lblPad1CDC[4];           // +0x1cdc..+0x249c
    CGuiLabel m_lblFade3;                // +0x249c..+0x268c (+0x54 = 0x24f0)
    CGuiLabel m_lblFade4;                // +0x268c..+0x287c (+0x54 = 0x26e0)
    CGuiLabel m_lblGemDsc;               // +0x287c..+0x2a6c
    CGuiLabel m_lblPad2A6C[2];           // +0x2a6c..+0x2e4c
    CGuiLabel m_lblTotalText;            // +0x2e4c..+0x303c
    CGuiLabel m_lblUsedText;             // +0x303c..+0x322c
    int m_nField322c;                    // +0x322c
    CAmuletSlotControl* m_pSlots;        // +0x3230
    int m_nField3234;                    // +0x3234
    int m_nNumSlots;                     // +0x3238
    CAmuletData* m_pAmuletData;          // +0x323c
    int m_pad3240[4];                    // +0x3240..+0x3250

    CGuiPanelAmuletBase(CGuiManager* pGuiMgr);
    ~CGuiPanelAmuletBase();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void RegisterPanelEvent(int nEvent, void* pTarget, void* pCallback);
    void RefreshLayout();
    void SetFocusedControl(void* pControl, int bFlag);
    void InitAmuletSlots(int nMode);
    void UpdateGemList();
    void UpdateAmuletDisplay();
};

extern void OnAmuletControlHover();
extern void OnAmuletControlUnhover();
extern void OnAmuletCloseOverlay();
extern void OnAmuletSelectGem();
extern void OnAmuletGemListEvent2A();
extern void OnAmuletPanelEvent19();
extern void OnAmuletPanelEvent0D();
extern void OnAmuletPanelEvent2E();
extern void OnAmuletPanelEvent2F();
extern void OnAmuletPanelEvent12();
extern void OnAmuletPanelEvent16();
extern void OnAmuletStatsButton();
extern void OnAmuletOrganizeButton();

class CGuiPanelAmuletInv : public CGuiPanelAmuletBase
{
public:
    CGuiButton m_btnSelect;    // +0x3250
    CGuiButton m_btnStats;     // +0x3514
    CGuiButton m_btnOrganize;  // +0x37d8
    CGuiButton m_btnBack;      // +0x3a9c

    CGuiPanelAmuletInv(CGuiManager* pGuiMgr);
};

CGuiPanelAmuletInv::CGuiPanelAmuletInv(CGuiManager* pGuiMgr)
    : CGuiPanelAmuletBase(pGuiMgr)
{
    LoadLayout("lti_amuletinv");
    BindControl(&m_lbGems, "ListBoxGems", 1);

    if (m_pAmuletData->GetAmuletType())
    {
        BindControl(&m_lblAmulet, "LabelAmulet", 1);
    }

    BindControl(&m_lbDescription, "LBDescription", 1);
    BindControl(&m_lblLegend, "LLegend", 1);
    BindControl(&m_lblAmu, "Lamu", 1);
    BindControl(&m_btnSelect, "ButtonSelect", 1);
    BindControl(&m_btnStats, "ButtonStats", 1);
    BindControl(&m_btnOrganize, "ButtonOrganize", 1);
    BindControl(&m_btnBack, "ButtonBack", 1);

    if (g_pClientApp->GetGuiSys()->m_nFlag88 != 0)
    {
        CGuiTextOwner* pOwner = m_btnBack.GetTextOwner();
        pOwner->m_Text.SetStrRef(0x1c236);
    }

    m_btnSelect.RegisterEvent(0x1d, this, (void*)&OnAmuletControlHover);
    m_btnSelect.RegisterEvent(0x1e, this, (void*)&OnAmuletControlUnhover);
    m_btnStats.RegisterEvent(0x1d, this, (void*)&OnAmuletControlHover);
    m_btnStats.RegisterEvent(0x1e, this, (void*)&OnAmuletControlUnhover);
    m_btnOrganize.RegisterEvent(0x1d, this, (void*)&OnAmuletControlHover);
    m_btnOrganize.RegisterEvent(0x1e, this, (void*)&OnAmuletControlUnhover);

    m_btnBack.RegisterEvent(5, pGuiMgr->FindOverlay(0x2c), (void*)&OnAmuletCloseOverlay);
    m_btnBack.RegisterEvent(0x29, pGuiMgr->FindOverlay(0x2c), (void*)&OnAmuletCloseOverlay);
    m_btnBack.RegisterEvent(0x1d, this, (void*)&OnAmuletControlHover);
    m_btnBack.RegisterEvent(0x1e, this, (void*)&OnAmuletControlUnhover);

    m_lbGems.SetListMode(1);
    m_lbGems.SetListFlag2();
    m_lbGems.RegisterEvent(0x1d, this, (void*)&OnAmuletControlHover);
    m_lbGems.RegisterEvent(5, this, (void*)&OnAmuletSelectGem);
    m_lbGems.RegisterEvent(0x2a, this, (void*)&OnAmuletGemListEvent2A);

    RegisterPanelEvent(0x19, this, (void*)&OnAmuletPanelEvent19);
    RegisterPanelEvent(0x0d, this, (void*)&OnAmuletPanelEvent0D);
    RegisterPanelEvent(0x2e, this, (void*)&OnAmuletPanelEvent2E);
    RegisterPanelEvent(0x2f, this, (void*)&OnAmuletPanelEvent2F);
    RegisterPanelEvent(6, pGuiMgr->FindOverlay(0x2c), (void*)&OnAmuletCloseOverlay);
    RegisterPanelEvent(0x25, pGuiMgr->FindOverlay(0x2c), (void*)&OnAmuletCloseOverlay);
    RegisterPanelEvent(0x12, this, (void*)&OnAmuletPanelEvent12);
    RegisterPanelEvent(0x16, this, (void*)&OnAmuletPanelEvent16);

    CGuiManager* pParent = pGuiMgr->GetParentManager();
    CGuiOverlay* pOverlay = pParent->FindOverlay(0x6a);
    pOverlay->SetVisible(1);

    BindControl(&m_lblGemList, "LabelGemList", 1);
    BindControl(&m_lblGemDsc, "LabelGemDsc", 1);
    BindControl(&m_lblTotalText, "lTotalText", 1);
    BindControl(&m_lblUsedText, "lUsedText", 1);

    int bNoAmulet = (m_pAmuletData->m_nAmuletType == 0 && g_pClientApp->m_pModule->GetPlayer()->m_nGemCount == 0);
    if (bNoAmulet)
    {
        BindControl(&m_lblNoAmulet, "LabelNoAmulet", 1);
    }

    int nSlots = m_pAmuletData->GetNumSlots();
    m_nNumSlots = nSlots;
    m_pSlots = new CAmuletSlotControl[nSlots];

    CExoString sPrefix("LabelSlot_");
    CExoString sSlotName;
    for (int i = 0; i < m_nNumSlots; ++i)
    {
        sSlotName = sPrefix;
        sSlotName = sSlotName + CExoString(i + 1);
        BindControl(&m_pSlots[i], sSlotName, 1);
        m_pSlots[i].m_Sub2C8.CopyFrom(&m_pSlots[i].m_SubAC);
        m_pSlots[i].m_ImpactBorder.SetBorderTexture("ui_impact", 0);
        m_pSlots[i].m_Border100.SetPulse(g_afAmuletPulse[i + 1]);
    }

    m_lblAmulet.m_Border.m_fPulse = g_afAmuletPulse[0];

    if (!bNoAmulet && g_nGameMode != 1)
    {
        m_btnSelect.RegisterEvent(5, this, (void*)&OnAmuletSelectGem);
        m_btnSelect.RegisterEvent(0x29, this, (void*)&OnAmuletSelectGem);
        m_btnStats.RegisterEvent(5, this, (void*)&OnAmuletStatsButton);
        m_btnStats.RegisterEvent(0x29, this, (void*)&OnAmuletStatsButton);
        m_btnOrganize.RegisterEvent(5, this, (void*)&OnAmuletOrganizeButton);
        m_btnOrganize.RegisterEvent(0x29, this, (void*)&OnAmuletOrganizeButton);
    }

    switch (m_pAmuletData->m_nAmuletType)
    {
    case 1:
        m_lblAmulet.m_Border.SetTexture("ui_amulet_1", 0);
        break;
    case 2:
        m_lblAmulet.m_Border.SetTexture("ui_amulet_2", 0);
        break;
    case 3:
        m_lblAmulet.m_Border.SetTexture("ui_amulet_3", 0);
        break;
    case 4:
        m_lblAmulet.m_Border.SetTexture("ui_amulet_4", 0);
        break;
    }

    RefreshLayout();
    m_ctrlScroll.SetRange(m_lbDescription.m_nScrollMax + 4, m_lbDescription.m_nScrollMax);
    m_lbDescription.SetScrollSpeed(0.01f);
    m_lbDescription.SetScrollPos(0);
    InitAmuletSlots(0);

    if (g_nGameMode == 1)
    {
        m_lblFade2.m_Fade.SetFade(1.0f, 0.5f, 0.5f, 0, 0, 1);
        m_lblFade4.m_Fade.SetFade(1.0f, 0.5f, 0.5f, 0, 0, 1);
    }

    if (!m_pAmuletData->GetAmuletType() || g_pClientApp->m_pModule->GetPlayer()->m_bInCutscene != 0)
    {
        m_lblFade3.m_Fade.SetFade(1.0f, 0.3f, 0.5f, 0, 0, 1);
        m_lblFade4.m_Fade.SetFade(1.0f, 0.3f, 0.5f, 0, 0, 1);
        m_lblFade1.m_Fade.SetFade(1.0f, 0.3f, 0.5f, 0, 0, 1);
        m_lblFade2.m_Fade.SetFade(1.0f, 0.3f, 0.5f, 0, 0, 1);
    }

    int nGems = g_pClientApp->m_pModule->GetPlayer()->m_nGemCount;
    if (m_pAmuletData->GetNumSlots() + nGems <= 0)
    {
        m_btnSelect.SetFlags(0x38, 4);
        m_btnSelect.m_Fade.SetFade(1.0f, 0.3f, 1.0f, 0, 0, 1);
        m_btnStats.SetFlags(0x38, 4);
        m_btnStats.m_Fade.SetFade(1.0f, 0.3f, 1.0f, 0, 0, 1);
        m_btnOrganize.SetFlags(0x38, 4);
        m_btnOrganize.m_Fade.SetFade(1.0f, 0.3f, 1.0f, 0, 0, 1);
        SetFocusedControl(&m_btnBack, 0);
    }
    else
    {
        SetFocusedControl(&m_btnSelect, 0);
    }

    UpdateGemList();
    UpdateAmuletDisplay();
}
