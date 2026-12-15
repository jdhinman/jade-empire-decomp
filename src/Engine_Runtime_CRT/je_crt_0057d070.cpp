// Function: je_crt_0057d070
// Address:  0x0057d070 (1802 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:09:02.254Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057d070
/*
 * Notes:
 * CGuiStancePanel::CGuiStancePanel constructs the combat style/stance management GUI screen ("lti_stance") in the BioWare Aurora Engine UI subsystem.
 * 
 * Parameters & layout:
 * - pMgr (CGuiManager*): parent GUI manager passed to CGuiPanel base (+0x00, size 0xD4).
 * - nMode (int32_t): stored at +0x38EC (m_nMode).
 * - Child controls: 6 labels (m_lbl0..m_lbl5), 4 synchronized stance listboxes (m_lists[4] for "lsStanceIcons", "lsStanceNames", "lsStanceSchools", "lsStanceLevels", each 0x54C bytes with uint32_t m_nFlags at +0x514 and scroll rates at +0x538/+0x53C), 1 detail listbox (m_listMain), 3 labels (m_lbl6..m_lbl8), 3 buttons (m_btn0..m_btn2, each 0x2C4 bytes), 2 labels (m_lbl9..m_lbl10).
 * - Tail fields: m_vHighlightColor (+0x38F4, initialized to (0.91f, 0.91f, 0.91f)), m_vDefaultColor (+0x3900), and two CExoArrayList members (m_aStanceIds at +0x390C, m_aStanceEntries at +0x3918) with non-trivial destructors setting SEH unwind state to 0x12.
 * 
 * Algorithm & side effects:
 * 1. Retrieves the active CPlayer via g_pAppHolder->m_pApp->GetPlayer() and loads the "lti_stance" panel layout.
 * 2. Binds m_btn0 and m_btn1. If the player is unlocked (CPlayer::IsLocked() at +0x1230 == 0), registers activation/hover/cancel callbacks; otherwise tints both buttons to (1.0, 0.3, 0.05, 0.5) and marks them disabled (clearing bits 3..5 and setting bit 2 of m_nFlags at +0x38).
 * 3. Binds m_btn2; if alternate UI mode is active (g_pAppHolder->GetOptions()->m_bAltUI at +0x88), overrides its sub-control text to StrRef 0x1C236 via vtable +0x48. Registers callbacks for m_btn2 and the panel itself (routing several to panel 0x2C).
 * 4. Binds the remaining labels and m_listMain, then loops over the 4 stance listboxes: binds each, sets scroll rates to (0.3f, 0.3f), registers selection callback 0x2A on indices 1..3 when unlocked, calls SetOption(1), and sets flag bit 17 (m_nFlags |= 0x20000u).
 * 5. Calls InitPanel(), selects default focus (&m_btn2 if locked, else &m_btn0), and calls RefreshPanel().
 * 
 * Codegen notes: MSVC 7.1 /O2 /G7. Flat CGuiListBox fields at +0x514 bias the loop induction pointer ebp to esi+0x1188; CAppManager/CAppHolder inline GetOptions() aligns L214 scratch register phase to eax; separate if/else SetDefaultControl calls hoist push edi / mov ecx, esi; and placing the two CExoArrayList destructors at +0x390C/+0x3918 prevents m_nMode load hoisting.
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

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CExoArrayList {
    uint32_t m_pData;
    uint32_t m_nCount;
    uint32_t m_nAlloc;
    CExoArrayList() : m_pData(0), m_nCount(0), m_nAlloc(0) {}
    ~CExoArrayList();
};

struct CPlayer {
    uint32_t m_pad[0x1230 / 4];
    int32_t m_bLocked;
    int32_t IsLocked() const { return m_bLocked; }
};

struct CApp {
    CPlayer* GetPlayer();
};

struct COptions {
    uint32_t m_pad[0x88 / 4];
    int32_t m_bAltUI;
};

struct CAppHolder {
    uint32_t m_pad0[0xa0 / 4];
    CApp* m_pApp;
    uint32_t m_pad1[(0xb4 - 0xa4) / 4];
    COptions* m_pOptions;
    COptions* GetOptions() { return m_pOptions; }
};

extern CAppHolder* g_pAppHolder;

struct CGuiTextField {
    void SetStrRef(int32_t nStrRef);
};

struct CGuiSubCtrl {
    uint8_t m_pad[0x28c];
    CGuiTextField m_text;
    void SetStrRef(int32_t n) { m_text.SetStrRef(n); }
};

struct CGuiColorCtrl {
    void SetColor(float r, float g, float b, float a, int32_t x, int32_t y);
};

struct CGuiButton {
    uint32_t m_pad0[(0x38 - 4) / 4];
    uint32_t m_nFlags;
    uint32_t m_pad1[(0x54 - 0x3c) / 4];
    CGuiColorCtrl m_color;
    uint8_t m_pad2[0x2c4 - 0x54 - sizeof(CGuiColorCtrl)];

    CGuiButton();
    virtual ~CGuiButton();
    virtual void OnVSlot01();
    virtual void OnVSlot02();
    virtual void OnVSlot03();
    virtual void OnVSlot04();
    virtual void OnVSlot05();
    virtual void OnVSlot06();
    virtual void OnVSlot07();
    virtual void OnVSlot08();
    virtual void OnVSlot09();
    virtual void OnVSlot10();
    virtual void OnVSlot11();
    virtual void OnVSlot12();
    virtual void OnVSlot13();
    virtual void OnVSlot14();
    virtual void OnVSlot15();
    virtual void OnVSlot16();
    virtual void OnVSlot17();
    virtual CGuiSubCtrl* GetSub();

    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pfn);
    void SetDisabled() { m_nFlags = (m_nFlags & ~0x38u) | 4u; }
};

struct CGuiLabel {
    uint32_t m_pad[0x1f0 / 4];
    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiListBox {
    uint8_t m_pad0[0x514];
    uint32_t m_nFlags;
    uint8_t m_pad1[0x24 - 4];
    float m_fScrollRateY;
    float m_fScrollRateX;
    uint8_t m_pad2[0x38 - 0x2c];

    CGuiListBox();
    ~CGuiListBox();
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pfn);
    void SetOption(int32_t bVal);
    void SetRates(float a, float b) { m_fScrollRateX = a; m_fScrollRateY = b; }
    void EnableBit1() { m_nFlags |= 0x20000u; }
};

struct CGuiManager {
    void* GetPanel(int32_t nId);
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
extern void __cdecl OnListCb();

struct CGuiStancePanel : CGuiPanel {
    CGuiLabel m_lbl0;
    CGuiLabel m_lbl1;
    CGuiLabel m_lbl2;
    CGuiLabel m_lbl3;
    CGuiLabel m_lbl4;
    CGuiLabel m_lbl5;
    CGuiListBox m_lists[4];
    CGuiListBox m_listMain;
    CGuiLabel m_lbl6;
    CGuiLabel m_lbl7;
    CGuiLabel m_lbl8;
    CGuiButton m_btn0;
    CGuiButton m_btn1;
    CGuiButton m_btn2;
    CGuiLabel m_lbl9;
    CGuiLabel m_lbl10;
    int32_t m_nMode;
    uint32_t m_nSelectedIndex;
    CVector m_vHighlightColor;
    CVector m_vDefaultColor;
    CExoArrayList m_aStanceIds;
    CExoArrayList m_aStanceEntries;

    CGuiStancePanel(CGuiManager* pMgr, int32_t nMode);
    virtual ~CGuiStancePanel();
    void InitPanel();
    void RefreshPanel();
};

CGuiStancePanel::CGuiStancePanel(CGuiManager* pMgr, int32_t nMode)
    : CGuiPanel(pMgr)
{
    m_nMode = nMode;
    m_vHighlightColor = CVector(0.91f, 0.91f, 0.91f);

    CPlayer* pPlayer = g_pAppHolder->m_pApp->GetPlayer();
    LoadPanel("lti_stance");

    BindControl(&m_btn0, "btn0", 1);
    BindControl(&m_btn1, "btn1", 1);

    if (pPlayer->IsLocked() == 0) {
        m_btn0.RegisterCallback(0x5, this, (void*)OnCb0);
        m_btn0.RegisterCallback(0x29, this, (void*)OnCb1);
        m_btn0.RegisterCallback(0x1d, this, (void*)OnCb2);
        m_btn1.RegisterCallback(0x5, this, (void*)OnCb3);
        m_btn1.RegisterCallback(0x29, this, (void*)OnCb4);
        m_btn1.RegisterCallback(0x1d, this, (void*)OnCb5);
    } else {
        m_btn0.m_color.SetColor(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
        m_btn1.m_color.SetColor(1.0f, 0.3f, 0.05f, 0.5f, 0, 1);
        m_btn0.SetDisabled();
        m_btn1.SetDisabled();
    }

    BindControl(&m_btn2, "btn2", 1);
    if (g_pAppHolder->GetOptions()->m_bAltUI != 0) {
        m_btn2.GetSub()->SetStrRef(0x1c236);
    }

    m_btn2.RegisterCallback(0x5, pMgr->GetPanel(0x2c), (void*)OnCb6);
    m_btn2.RegisterCallback(0x29, pMgr->GetPanel(0x2c), (void*)OnCb7);
    m_btn2.RegisterCallback(0x1d, this, (void*)OnCb8);

    RegisterCallback(0x19, this, (void*)OnCb9);
    RegisterCallback(0xd, this, (void*)OnCb10);
    RegisterCallback(0x2f, this, (void*)OnCb11);
    RegisterCallback(0x2e, this, (void*)OnCb12);
    RegisterCallback(0x6, pMgr->GetPanel(0x2c), (void*)OnCb13);
    RegisterCallback(0x25, pMgr->GetPanel(0x2c), (void*)OnCb14);

    BindControl(&m_lbl1, "lbl1", 1);
    BindControl(&m_lbl2, "lbl2", 1);
    BindControl(&m_lbl3, "lbl3", 1);
    BindControl(&m_lbl4, "lbl4", 1);
    BindControl(&m_lbl7, "lbl7", 1);
    BindControl(&m_listMain, "listMain", 1);
    BindControl(&m_lbl9, "lbl9", 1);
    BindControl(&m_lbl10, "lbl10", 1);

    const char* aNames[4] = { "lsStanceIcons", "lsStanceNames", "lsStanceSchools", "lsStanceLevels" };
    for (int32_t i = 0; i < 4; ++i) {
        BindControl(&m_lists[i], aNames[i], 1);
        m_lists[i].SetRates(0.3f, 0.3f);
        if (i != 0 && pPlayer->m_bLocked == 0) {
            m_lists[i].RegisterCallback(0x2a, this, (void*)OnListCb);
        }
        m_lists[i].SetOption(1);
        m_lists[i].EnableBit1();
    }

    InitPanel();
    if (pPlayer->IsLocked() != 0) {
        SetDefaultControl(&m_btn2, 0);
    } else {
        SetDefaultControl(&m_btn0, 0);
    }
    RefreshPanel();
}
