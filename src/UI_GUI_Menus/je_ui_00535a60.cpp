// Function: je_ui_00535a60
// Address:  0x00535a60 (3476 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:27:22.413Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00535a60
/*
 * Notes:
 * CGuiAmuletPanel::CGuiAmuletPanel(CGuiManager* pGuiMan) constructs the Dragon Amulet configuration UI screen ("lti_amulet3"), binding all amulet gem slot widgets, character attribute/skill labels, and button event callbacks.
 * 
 * Key subsystems & struct layout:
 * - Inherits from CGuiAmuletPanelBase (size 0x3250), which owns m_LabelAmulet (+0x620, texture subobject at +0x710), m_LBDescription (+0xa00), m_LabelTitle (+0xf4c), m_pSlotControls (+0x3230, array of CGuiAmuletSlot, 0x38c bytes each), m_nNumSlots (+0x3238), and m_pAmulet (+0x323c, level byte at +0x3c).
 * - Derived members: m_ButtonBack (CGuiButton, 0x2c4 bytes at +0x3250) followed by 34 CGuiLabel members (0x1f0 bytes each from +0x3514 to +0x7504) covering controller button prompts (LabelButtonB, LabelButtonBText), base attribute headings and displays (Body, Health, Spirit, Chi, Mind, Focus), and conversational skill labels/scores (Charm, Intuition, Intimidation).
 * 
 * Algorithm & side effects:
 * 1. Initializes the base panel and all 35 child UI controls with full SEH unwind coverage (states 0..0x23), then loads GUI layout "lti_amulet3".
 * 2. Binds ButtonBack, wires its activate/hover/unhover callbacks (events 5, 0x29, 0x1d, 0x1e), and enables GUI audio channel 0x6a.
 * 3. Queries m_pAmulet->GetNumSlots(), allocates m_pSlotControls via operator new[] (__ehvec_ctor, 0x38c stride), binds "LabelSlot_1".."LabelSlot_N", attaches each slot's +0x2c8 subobject to +0xac, and assigns texture "ui_impact".
 * 4. Switches on m_pAmulet->m_nLevel (cases 1..4) via a 4-entry jump table to set the amulet backdrop texture ("ui_amulet_1".."ui_amulet_4").
 * 5. Binds all 32 stat/skill labels, calls FinalizeLayout(), SetupSlotNavigation(), and RefreshDisplay(), registers panel-level back callbacks (events 6, 0x25), and focuses m_ButtonBack.
 * 
 * Modding hooks & compiler notes:
 * - Extending amulet tiers above level 4 or adding extra gem slots hooks directly into the level switch and LabelSlot_N binding loop.
 * - Inline CGuiTexture::SetTexture wrapper preserves the exact MSVC 7.1 scratch register round-robin phase (eax/edx/ecx) across all 32 trailing BindControl calls and keeps an exact 0x5c frame without /GS cookies.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    CExoString(int nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
};

struct CResRef {
    int m_nData[4];
    CResRef(const char* szResRef);
};

struct CSoundChannel {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void SetEnabled(int bEnabled); // +0x3c
};

struct CGuiAudioSystem {
    CSoundChannel* GetSound(int nSoundId);
};

struct CGuiManager {
    virtual CGuiAudioSystem* GetAudioSystem(); // +0x00
};

struct CGuiTexture {
    int m_nDummy;
    void SetTextureImpl(const CResRef& resRef, int nParam);
    inline void SetTexture(const CResRef& resRef, int nParam) {
        SetTextureImpl(resRef, nParam);
    }
};

struct CGuiSlotAttachable {
    virtual void V00();
    virtual void Attach(void* pTarget); // +0x04
};

struct CGuiButton {
    unsigned char m_pad00[0x2c4];
    CGuiButton();
    ~CGuiButton();
    void RegisterCallback(int nEventId, void* pContext, void (*pfnCallback)());
};

struct CGuiLabel {
    unsigned char m_pad00[0x1f0];
    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiAmuletSlot {
    unsigned char m_pad00[0xac];
    unsigned char m_SubAc[0x21c];      // 0x0ac..0x2c7
    CGuiSlotAttachable m_Sub2c8;       // 0x2c8 (4B vptr)
    unsigned char m_pad2cc[0x54];
    CGuiTexture m_Texture;             // 0x320
    unsigned char m_pad324[0x68];      // total size = 0x38c

    CGuiAmuletSlot();
    ~CGuiAmuletSlot();
};

struct CAmuletData {
    unsigned char m_pad00[0x3c];
    unsigned char m_nLevel; // 0x3c

    int GetNumSlots();
};

struct CGuiAmuletPanelBase {
    unsigned char m_pad04[0x61c];
    unsigned char m_LabelAmulet[0xf0]; // 0x620..0x70f
    CGuiTexture m_AmuletTexture;       // 0x710
    unsigned char m_pad714[0x2ec];
    unsigned char m_LBDescription[0x54c]; // 0xa00
    unsigned char m_LabelTitle[0x22e4];   // 0xf4c
    CGuiAmuletSlot* m_pSlotControls;   // 0x3230
    unsigned char m_pad3234[0x4];
    int m_nNumSlots;                   // 0x3238
    CAmuletData* m_pAmulet;            // 0x323c
    unsigned char m_pad3240[0x10];     // total size = 0x3250

    virtual void V00();

    CGuiAmuletPanelBase(CGuiManager* pGuiMan);
    ~CGuiAmuletPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void FinalizeLayout();
    void RegisterCallback(int nEventId, void* pContext, void (*pfnCallback)());
    void SetFocusControl(void* pControl, int nFlags);
};

extern void OnAmuletBackCallback();
extern void OnAmuletHoverCallback();
extern void OnAmuletUnhoverCallback();

struct CGuiAmuletPanel : public CGuiAmuletPanelBase {
    CGuiButton m_ButtonBack;          // 0x3250
    CGuiLabel m_LabelButtonB;         // 0x3514
    CGuiLabel m_LabelButtonBText;     // 0x3704
    CGuiLabel m_LabelBaseScores;      // 0x38f4
    CGuiLabel m_LabelBody;            // 0x3ae4
    CGuiLabel m_LabelHealth;          // 0x3cd4
    CGuiLabel m_LabelSpirit;          // 0x3ec4
    CGuiLabel m_LabelChi;             // 0x40b4
    CGuiLabel m_LabelMind;            // 0x42a4
    CGuiLabel m_LabelFocus;           // 0x4494
    CGuiLabel m_LabelTitleSub;        // 0x4684
    CGuiLabel m_LabelCharm1;          // 0x4874
    CGuiLabel m_LabelCharm2;          // 0x4a64
    CGuiLabel m_LabelIntui1;          // 0x4c54
    CGuiLabel m_LabelIntui2;          // 0x4e44
    CGuiLabel m_LabelIntimi1;         // 0x5034
    CGuiLabel m_LabelIntimi2;         // 0x5224
    CGuiLabel m_LabelCharm;           // 0x5414
    CGuiLabel m_LabelIntui;           // 0x5604
    CGuiLabel m_LabelIntimi;          // 0x57f4
    CGuiLabel m_LabelBodyDisplay;     // 0x59e4
    CGuiLabel m_LabelHealthDisp;      // 0x5bd4
    CGuiLabel m_LabelSpiritDisp;      // 0x5dc4
    CGuiLabel m_LabelChiDisplay;      // 0x5fb4
    CGuiLabel m_LabelMindDisplay;     // 0x61a4
    CGuiLabel m_LabelFocusDisp;       // 0x6394
    CGuiLabel m_LabelCharm1Score;     // 0x6584
    CGuiLabel m_LabelCharm2Score;     // 0x6774
    CGuiLabel m_LabelIntui1Score;     // 0x6964
    CGuiLabel m_LabelIntui2Score;     // 0x6b54
    CGuiLabel m_LabelIntimi1Score;    // 0x6d44
    CGuiLabel m_LabelIntimi2Score;    // 0x6f34
    CGuiLabel m_LabelNumCharm;        // 0x7124
    CGuiLabel m_LabelNumIntui;        // 0x7314
    CGuiLabel m_LabelNumIntimi;       // 0x7504

    void SetupSlotNavigation();
    void RefreshDisplay();

    CGuiAmuletPanel(CGuiManager* pGuiMan);
};

CGuiAmuletPanel::CGuiAmuletPanel(CGuiManager* pGuiMan)
    : CGuiAmuletPanelBase(pGuiMan)
{
    LoadLayout("lti_amulet3");
    BindControl(&m_ButtonBack, "ButtonBack", 1);
    m_ButtonBack.RegisterCallback(5, this, OnAmuletBackCallback);
    m_ButtonBack.RegisterCallback(0x29, this, OnAmuletBackCallback);
    m_ButtonBack.RegisterCallback(0x1d, this, OnAmuletHoverCallback);
    m_ButtonBack.RegisterCallback(0x1e, this, OnAmuletUnhoverCallback);

    CGuiAudioSystem* pAudio = pGuiMan->GetAudioSystem();
    pAudio->GetSound(0x6a)->SetEnabled(1);

    BindControl(m_LabelAmulet, "LabelAmulet", 1);
    BindControl(m_LBDescription, "LBDescription", 1);
    BindControl(&m_LabelButtonB, "LabelButtonB", 1);
    BindControl(&m_LabelButtonBText, "LabelButtonBText", 1);
    BindControl(m_LabelTitle, "LabelTitle", 1);

    m_nNumSlots = m_pAmulet->GetNumSlots();
    m_pSlotControls = new CGuiAmuletSlot[m_nNumSlots];

    CExoString sPrefix("LabelSlot_");
    CExoString sSlotName;
    for (int i = 0; i < m_nNumSlots; i++) {
        sSlotName = sPrefix;
        sSlotName = sSlotName + CExoString(i + 1);
        BindControl(&m_pSlotControls[i], sSlotName, 1);
        m_pSlotControls[i].m_Sub2c8.Attach(m_pSlotControls[i].m_SubAc);
        m_pSlotControls[i].m_Texture.SetTexture("ui_impact", 0);
    }

    switch (m_pAmulet->m_nLevel) {
    case 1:
        m_AmuletTexture.SetTexture("ui_amulet_1", 0);
        break;
    case 2:
        m_AmuletTexture.SetTexture("ui_amulet_2", 0);
        break;
    case 3:
        m_AmuletTexture.SetTexture("ui_amulet_3", 0);
        break;
    case 4:
        m_AmuletTexture.SetTexture("ui_amulet_4", 0);
        break;
    }

    BindControl(&m_LabelBaseScores, "LabelBaseScores", 1);
    BindControl(&m_LabelBody, "LabelBody", 1);
    BindControl(&m_LabelHealth, "LabelHealth", 1);
    BindControl(&m_LabelSpirit, "LabelSpirit", 1);
    BindControl(&m_LabelChi, "LabelChi", 1);
    BindControl(&m_LabelMind, "LabelMind", 1);
    BindControl(&m_LabelFocus, "LabelFocus", 1);
    BindControl(&m_LabelTitleSub, "lTitle", 1);
    BindControl(&m_LabelCharm1, "lCharm1", 1);
    BindControl(&m_LabelCharm2, "lCharm2", 1);
    BindControl(&m_LabelIntui1, "lIntui1", 1);
    BindControl(&m_LabelIntui2, "lIntui2", 1);
    BindControl(&m_LabelIntimi1, "lIntimi1", 1);
    BindControl(&m_LabelIntimi2, "lIntimi2", 1);
    BindControl(&m_LabelCharm, "lCharm", 1);
    BindControl(&m_LabelIntui, "lIntui", 1);
    BindControl(&m_LabelIntimi, "lIntimi", 1);
    BindControl(&m_LabelBodyDisplay, "LabelBodyDisplay", 1);
    BindControl(&m_LabelHealthDisp, "LabelHealthDisp", 1);
    BindControl(&m_LabelSpiritDisp, "LabelSpiritDisp", 1);
    BindControl(&m_LabelChiDisplay, "LabelChiDisplay", 1);
    BindControl(&m_LabelMindDisplay, "LabelMindDisplay", 1);
    BindControl(&m_LabelFocusDisp, "LabelFocusDisp", 1);
    BindControl(&m_LabelCharm1Score, "lCharm1Score", 1);
    BindControl(&m_LabelCharm2Score, "lCharm2Score", 1);
    BindControl(&m_LabelIntui1Score, "lIntui1Score", 1);
    BindControl(&m_LabelIntui2Score, "lIntui2Score", 1);
    BindControl(&m_LabelIntimi1Score, "lIntimi1Score", 1);
    BindControl(&m_LabelIntimi2Score, "lIntimi2Score", 1);
    BindControl(&m_LabelNumCharm, "lNumCharm", 1);
    BindControl(&m_LabelNumIntui, "lNumIntui", 1);
    BindControl(&m_LabelNumIntimi, "lNumIntimi", 1);

    FinalizeLayout();
    SetupSlotNavigation();
    RefreshDisplay();

    RegisterCallback(6, this, OnAmuletBackCallback);
    RegisterCallback(0x25, this, OnAmuletBackCallback);
    SetFocusControl(&m_ButtonBack, 0);
}
