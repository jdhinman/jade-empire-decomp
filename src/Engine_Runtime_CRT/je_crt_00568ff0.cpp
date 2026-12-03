// Function: je_crt_00568ff0
// Address:  0x00568ff0 (1775 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T18:42:49.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00568ff0
/*
 * Notes:
 * Constructor for a Jade Empire GUI menu panel (0x2d74 bytes, derived from the 0xd4-byte GuiPanelBase) managing a selectable list box, three interactive buttons, and sixteen text labels. Constructs 20 embedded child controls: two header labels (+0x00d4, +0x02c4), one 0x54c-byte list box (+0x04b4), three 0x2c4-byte buttons (+0x0a00, +0x0cc4, +0x0f88), and fourteen 0x1f0-byte labels (+0x124c..+0x2b7c). Loads the panel GUI layout via CResRef, binds all 20 child controls by name with BindControl(..., 1), and registers 13 event callbacks: four panel-level handlers (events 0x19, 0x0d, 0x06, 0x26) and three handlers (events 0x05, 0x29, 0x1d) on each of the three buttons. Clears bit 1 of the third button flags (+0x38 of m_0f88), runs panel initialization, configures the list box mode to 1 and sets list flag bit 1 (+0x516 of m_04b4), queries subsystem 5 from GuiManager for the active player object (storing it at +0x2d70 and caching its +0xd8 identifier at +0x2d6c, or -1 if null), refreshes the panel display, and sets initial focus to the first button (+0x0a00). Modders editing this menu layout must preserve the 20 bound control names.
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

struct GuiListBox : GuiControl {
    uint8_t m_padA[0x516 - sizeof(GuiControl)];
    uint8_t m_listFlags;
    uint8_t m_padB[0x54c - 0x517];
    GuiListBox();
    ~GuiListBox();
    void SetMode(int32_t nMode);
};

struct GuiButton : GuiControl {
    uint8_t m_btnPad[0x2c4 - sizeof(GuiControl)];
    GuiButton();
    ~GuiButton();
};

struct CPlayer {
    uint8_t m_pad[0xd8];
    int32_t m_d8;
};

struct CSubsystem {
    CPlayer* GetActivePlayer();
};

struct GuiManager {
    virtual CSubsystem* GetSubsystem(int32_t nId);
};

struct GuiPanelBase {
    uint8_t m_basePad[0xd4 - 4];
    GuiPanelBase(GuiManager* pMgr);
    virtual ~GuiPanelBase();

    void LoadLayout(const CResRef* pResRef);
    void BindControl(void* pCtrl, const CExoString* pName, int32_t bFlag);
    void RegisterCallback(int32_t nEvent, void* pTarget, void* pFn);
    void SetFocus(void* pCtrl, int32_t bFlag);
};

extern void CallbackA();
extern void CallbackB();
extern void CallbackC();
extern void CallbackD();
extern void CallbackE();
extern void CallbackF();
extern void CallbackG();
extern void CallbackH();
extern void CallbackI();
extern void CallbackJ();
extern void CallbackK();
extern void CallbackL();
extern void CallbackM();

struct GuiStylePanel : GuiPanelBase {
    GuiLabel m_00d4;
    GuiLabel m_02c4;
    GuiListBox m_04b4;
    GuiButton m_0a00;
    GuiButton m_0cc4;
    GuiButton m_0f88;
    GuiLabel m_124c;
    GuiLabel m_143c;
    GuiLabel m_162c;
    GuiLabel m_181c;
    GuiLabel m_1a0c;
    GuiLabel m_1bfc;
    GuiLabel m_1dec;
    GuiLabel m_1fdc;
    GuiLabel m_21cc;
    GuiLabel m_23bc;
    GuiLabel m_25ac;
    GuiLabel m_279c;
    GuiLabel m_298c;
    GuiLabel m_2b7c;
    int32_t m_2d6c;
    CPlayer* m_2d70;

    GuiStylePanel(GuiManager* pMgr);
    virtual ~GuiStylePanel();
    void InitPanel();
    void Refresh();
};

GuiStylePanel::GuiStylePanel(GuiManager* pMgr) : GuiPanelBase(pMgr) {
    {
        CResRef resRef("panel");
        LoadLayout(&resRef);
    }

    { CExoString s("c00"); BindControl(&m_00d4, &s, 1); }
    { CExoString s("c01"); BindControl(&m_02c4, &s, 1); }
    { CExoString s("c02"); BindControl(&m_04b4, &s, 1); }
    { CExoString s("c03"); BindControl(&m_0a00, &s, 1); }
    { CExoString s("c04"); BindControl(&m_0cc4, &s, 1); }
    { CExoString s("c05"); BindControl(&m_0f88, &s, 1); }
    { CExoString s("c06"); BindControl(&m_124c, &s, 1); }
    { CExoString s("c07"); BindControl(&m_143c, &s, 1); }
    { CExoString s("c08"); BindControl(&m_162c, &s, 1); }
    { CExoString s("c09"); BindControl(&m_181c, &s, 1); }
    { CExoString s("c10"); BindControl(&m_1a0c, &s, 1); }
    { CExoString s("c11"); BindControl(&m_1bfc, &s, 1); }
    { CExoString s("c12"); BindControl(&m_1dec, &s, 1); }
    { CExoString s("c13"); BindControl(&m_1fdc, &s, 1); }
    { CExoString s("c14"); BindControl(&m_21cc, &s, 1); }
    { CExoString s("c15"); BindControl(&m_23bc, &s, 1); }
    { CExoString s("c16"); BindControl(&m_25ac, &s, 1); }
    { CExoString s("c17"); BindControl(&m_279c, &s, 1); }
    { CExoString s("c18"); BindControl(&m_298c, &s, 1); }
    { CExoString s("c19"); BindControl(&m_2b7c, &s, 1); }

    RegisterCallback(0x19, this, (void*)&CallbackA);
    RegisterCallback(0x0d, this, (void*)&CallbackB);
    RegisterCallback(0x06, this, (void*)&CallbackC);
    RegisterCallback(0x26, this, (void*)&CallbackD);

    m_0a00.RegisterCallback(0x05, this, (void*)&CallbackE);
    m_0a00.RegisterCallback(0x29, this, (void*)&CallbackF);
    m_0a00.RegisterCallback(0x1d, this, (void*)&CallbackG);

    m_0cc4.RegisterCallback(0x05, this, (void*)&CallbackH);
    m_0cc4.RegisterCallback(0x29, this, (void*)&CallbackI);
    m_0cc4.RegisterCallback(0x1d, this, (void*)&CallbackJ);

    m_0f88.RegisterCallback(0x05, this, (void*)&CallbackK);
    m_0f88.RegisterCallback(0x29, this, (void*)&CallbackL);
    m_0f88.RegisterCallback(0x1d, this, (void*)&CallbackM);

    GuiControl* pBtn2 = &m_0f88;
    pBtn2->m_flags &= ~2u;
    InitPanel();
    GuiListBox* pList = &m_04b4;
    pList->SetMode(1);
    pList->m_listFlags |= 2;

    CPlayer* pPlayer = pMgr->GetSubsystem(5)->GetActivePlayer();
    m_2d70 = pPlayer;
    m_2d6c = (pPlayer != 0) ? pPlayer->m_d8 : -1;

    Refresh();
    SetFocus(&m_0a00, 0);
}
