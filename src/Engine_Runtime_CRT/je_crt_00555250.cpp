// Function: je_crt_00555250
// Address:  0x00555250 (1204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T00:39:08.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555250
/*
 * Notes:
 * Constructor for GuiQuestLogPanel (derived from CGuiPanel, 1,204 B, 331 instructions). Loads the panel GUI resource, binds two navigation buttons (m_btn0, m_btn1), two scrollable list boxes (m_list0, m_list1), and seven text labels (m_lbl0..m_lbl6), and initializes the entry array m_arrEntries. Registers button and panel event callbacks (events 0x5, 0x6, 0xd, 0xe, 0x19, 0x1a, 0x1d, 0x1e, 0x25, 0x29, 0x2e, 0x2f), enables list box option 1 and flag bit 1 (0x02 at offset +0x516), activates input binding 0x6a via pMgr->GetInput()->GetBinding(0x6a)->SetEnabled(1), then calls InitPanel(), SetMode(0), SetDefaultControl(&m_btn1, 0), and RefreshList(). Modders extending the quest log UI can adjust control bindings, default focus, or input binding 0x6a here.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CResRef {
    uint32_t m_resRef[4];
    CResRef(const char* sz);
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
};

struct CExoArrayListU32 {
    uint32_t* m_pData;
    uint32_t m_nCount;
    uint32_t m_nAlloc;
    CExoArrayListU32() : m_pData(0), m_nCount(0), m_nAlloc(0) {}
    ~CExoArrayListU32();
};

struct IBinding {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void SetEnabled(int32_t bEnabled);
};

struct CInputSystem {
    IBinding* GetBinding(int32_t nKey);
};

struct CGuiManager {
    virtual CInputSystem* GetInput();
};

struct CGuiButton {
    uint32_t m_pad[0x2c4 / 4];
    CGuiButton();
    ~CGuiButton();
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pfn);
};

struct CGuiLabel {
    uint32_t m_pad[0x1f0 / 4];
    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiListBox {
    uint8_t m_pad0[0x516];
    uint8_t m_nFlags;
    uint8_t m_pad1[0x54c - 0x517];
    CGuiListBox();
    ~CGuiListBox();
    void SetOption(int32_t bVal);
    void EnableFlagBit1() { m_nFlags |= 2; }
};

struct CGuiPanel {
    uint32_t m_pad[(0xd4 - 4) / 4];
    CGuiPanel(CGuiManager* pMgr);
    virtual ~CGuiPanel();
    void LoadPanel(const CResRef& resRef);
    void BindControl(void* pCtrl, const CExoString& sName, int32_t bFlag);
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pfn);
    void SetDefaultControl(void* pCtrl, int32_t bFlag);
};

extern void __cdecl OnCb0();
extern void __cdecl OnCb1();
extern void __cdecl OnCb2();
extern void __cdecl OnCb3();
extern void __cdecl OnCb4();
extern void __cdecl OnCb5();
extern void __cdecl OnCb6();
extern void __cdecl OnCb7();
extern void __cdecl OnCb8();
extern void __cdecl OnCb9();
extern void __cdecl OnCb10();
extern void __cdecl OnCb11();
extern void __cdecl OnCb12();
extern void __cdecl OnCb13();
extern void __cdecl OnCb14();
extern void __cdecl OnCb15();

struct GuiQuestLogPanel : CGuiPanel {
    uint32_t m_nState;
    CGuiButton m_btn0;
    CGuiButton m_btn1;
    CGuiLabel m_lbl0;
    CGuiListBox m_list0;
    CGuiListBox m_list1;
    CGuiLabel m_lbl1;
    CGuiLabel m_lbl2;
    CGuiLabel m_lbl3;
    CGuiLabel m_lbl4;
    CGuiLabel m_lbl5;
    CGuiLabel m_lbl6;
    CExoArrayListU32 m_arrEntries;

    GuiQuestLogPanel(CGuiManager* pMgr);
    virtual ~GuiQuestLogPanel();
    void InitPanel();
    void SetMode(int32_t nMode);
    void RefreshList();
};

GuiQuestLogPanel::GuiQuestLogPanel(CGuiManager* pMgr)
    : CGuiPanel(pMgr), m_nState(0)
{
    LoadPanel("panel");
    BindControl(&m_btn0, "btn0", 1);
    BindControl(&m_btn1, "btn1", 1);

    m_btn0.RegisterCallback(0x5, this, (void*)OnCb0);
    m_btn0.RegisterCallback(0x29, this, (void*)OnCb1);
    m_btn0.RegisterCallback(0x1d, this, (void*)OnCb2);
    m_btn0.RegisterCallback(0x1e, this, (void*)OnCb3);

    m_btn1.RegisterCallback(0x5, this, (void*)OnCb4);
    m_btn1.RegisterCallback(0x29, this, (void*)OnCb5);
    m_btn1.RegisterCallback(0x1d, this, (void*)OnCb6);
    m_btn1.RegisterCallback(0x1e, this, (void*)OnCb7);

    m_list0.SetOption(1);
    m_list0.EnableFlagBit1();

    RegisterCallback(0x19, this, (void*)OnCb8);
    RegisterCallback(0xd, this, (void*)OnCb9);

    CInputSystem* pInput = pMgr->GetInput();
    pInput->GetBinding(0x6a)->SetEnabled(1);

    RegisterCallback(0x6, this, (void*)OnCb10);
    RegisterCallback(0x25, this, (void*)OnCb11);
    RegisterCallback(0xe, this, (void*)OnCb12);
    RegisterCallback(0x1a, this, (void*)OnCb13);
    RegisterCallback(0x2e, this, (void*)OnCb14);
    RegisterCallback(0x2f, this, (void*)OnCb15);

    BindControl(&m_lbl0, "lbl0", 1);
    BindControl(&m_list1, "list1", 1);
    BindControl(&m_list0, "list0", 1);
    BindControl(&m_lbl2, "lbl2", 1);
    BindControl(&m_lbl3, "lbl3", 1);
    BindControl(&m_lbl4, "lbl4", 1);
    BindControl(&m_lbl5, "lbl5", 1);
    BindControl(&m_lbl1, "lbl1", 1);
    BindControl(&m_lbl6, "lbl6", 1);

    InitPanel();
    SetMode(0);
    SetDefaultControl(&m_btn1, 0);
    RefreshList();
}
