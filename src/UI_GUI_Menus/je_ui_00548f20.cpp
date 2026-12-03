// Function: je_ui_00548f20
// Address:  0x00548f20 (1649 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T18:55:13.655Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00548f20
/*
 * Notes:
 * Constructor for a Jade Empire GUI summary panel (0x2a5c bytes, derived from the 0xd4-byte GuiPanelBase) containing an auxiliary 4-byte sub-object (+0x00d4), twenty 0x1f0-byte label controls (+0x00d8..+0x25a8), and one 0x2c4-byte action button (+0x2798). Loads the GUI layout definition via CResRef, binds all 20 labels and the action button by name using BindControl(..., 1), and registers four event callbacks: events 0x05 and 0x29 on the action button (+0x2798) and panel-level events 0x06 and 0x25 on this. Sets initial input focus to the action button (+0x2798) with flag 0 and invokes two post-construction initialization routines to populate the 20 label fields. Modders customizing this UI screen must keep all 21 bound control names intact in the layout file.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString(const char* sz);
    ~CExoString();
};

struct CResRef {
    uint32_t m_data[4];
    CResRef(const char* sz);
};

struct GuiSmallObj {
    uint32_t m_val;
    GuiSmallObj();
    ~GuiSmallObj();
};

struct GuiControl {
    uint8_t m_pad[0x38];
    uint32_t m_flags;
    void RegisterCallback(int32_t nEvent, void* pTarget, void* pFn);
};

struct GuiLabel : GuiControl {
    uint8_t m_labelPad[0x1f0 - sizeof(GuiControl)];
    GuiLabel();
    ~GuiLabel();
};

struct GuiButton : GuiControl {
    uint8_t m_btnPad[0x2c4 - sizeof(GuiControl)];
    GuiButton();
    ~GuiButton();
};

struct GuiPanelBase {
    uint8_t m_basePad[0xd4 - 4];
    GuiPanelBase(void* pMgr);
    virtual ~GuiPanelBase();

    void LoadLayout(const CResRef* pResRef);
    void BindControl(void* pCtrl, const CExoString* pName, int32_t bFlag);
    void RegisterCallback(int32_t nEvent, void* pTarget, void* pFn);
    void SetFocus(void* pCtrl, int32_t bFlag);
};

extern void Cb0();
extern void Cb1();
extern void Cb2();
extern void Cb3();

struct GuiStatsSummaryPanel : GuiPanelBase {
    GuiSmallObj m_00d4;
    GuiLabel m_00d8;
    GuiLabel m_02c8;
    GuiLabel m_04b8;
    GuiLabel m_06a8;
    GuiLabel m_0898;
    GuiLabel m_0a88;
    GuiLabel m_0c78;
    GuiLabel m_0e68;
    GuiLabel m_1058;
    GuiLabel m_1248;
    GuiLabel m_1438;
    GuiLabel m_1628;
    GuiLabel m_1818;
    GuiLabel m_1a08;
    GuiLabel m_1bf8;
    GuiLabel m_1de8;
    GuiLabel m_1fd8;
    GuiLabel m_21c8;
    GuiLabel m_23b8;
    GuiLabel m_25a8;
    GuiButton m_2798;

    GuiStatsSummaryPanel(void* pMgr);
    virtual ~GuiStatsSummaryPanel();
    void Init1();
    void Init2();
};

GuiStatsSummaryPanel::GuiStatsSummaryPanel(void* pMgr) : GuiPanelBase(pMgr) {
    { CResRef ref("panel"); LoadLayout(&ref); }

    { CExoString s("l00"); BindControl(&m_00d8, &s, 1); }
    { CExoString s("l01"); BindControl(&m_02c8, &s, 1); }
    { CExoString s("l02"); BindControl(&m_04b8, &s, 1); }
    { CExoString s("l03"); BindControl(&m_06a8, &s, 1); }
    { CExoString s("l04"); BindControl(&m_0898, &s, 1); }
    { CExoString s("l05"); BindControl(&m_0a88, &s, 1); }
    { CExoString s("l06"); BindControl(&m_0c78, &s, 1); }
    { CExoString s("l07"); BindControl(&m_0e68, &s, 1); }
    { CExoString s("l08"); BindControl(&m_1058, &s, 1); }
    { CExoString s("l09"); BindControl(&m_1248, &s, 1); }
    { CExoString s("l10"); BindControl(&m_1438, &s, 1); }
    { CExoString s("l11"); BindControl(&m_1628, &s, 1); }
    { CExoString s("l12"); BindControl(&m_1818, &s, 1); }
    { CExoString s("l13"); BindControl(&m_1a08, &s, 1); }
    { CExoString s("l14"); BindControl(&m_1bf8, &s, 1); }
    { CExoString s("l15"); BindControl(&m_1de8, &s, 1); }
    { CExoString s("l16"); BindControl(&m_1fd8, &s, 1); }
    { CExoString s("l17"); BindControl(&m_21c8, &s, 1); }
    { CExoString s("l18"); BindControl(&m_23b8, &s, 1); }
    { CExoString s("l19"); BindControl(&m_25a8, &s, 1); }
    { CExoString s("btn"); BindControl(&m_2798, &s, 1); }

    m_2798.RegisterCallback(0x05, this, (void*)&Cb0);
    m_2798.RegisterCallback(0x29, this, (void*)&Cb1);
    RegisterCallback(0x06, this, (void*)&Cb2);
    RegisterCallback(0x25, this, (void*)&Cb3);

    SetFocus(&m_2798, 0);
    Init1();
    Init2();
}
