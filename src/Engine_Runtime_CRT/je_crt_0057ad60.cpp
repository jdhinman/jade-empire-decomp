// Function: je_crt_0057ad60
// Address:  0x0057ad60 (1024 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:52:53.330Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057ad60
/*
 * Notes:
 * CGuiPanelStyleMap::CGuiPanelStyleMap(void* pParent) constructs the Jade Empire combat-style quick-mapping GUI panel (1,024 bytes, 20 SEH unwind states).
 * 
 * Object Layout & Subsystem:
 * - Inherits from CGuiPanel (0xD4 bytes with vtable at +0x00), followed by a 4-byte state field m_nFieldD4 (+0xD4, initialized to 0).
 * - Embeds three CGuiLabel controls (0x1F0 bytes each: m_lblTitle at +0xD8, m_lblAvailable at +0x2C8, m_lblMapped at +0x4B8), five CGuiListBox controls (0x54C bytes each: m_lstStyleIcons at +0x6A8, m_lstStyleNames at +0xBF4, m_lstQuickIcons at +0x1140, m_lstQuickNames at +0x168C, m_lstQuickMaps at +0x1BD8; flags dword at +0x514 within each list box), one CGuiButton (m_btnDone at +0x2124, 0x2C4 bytes), two int selection indices (m_nSelectedStyle at +0x23E8 and m_nSelectedSlot at +0x23EC, both initialized to -1), and a 12-byte CIntArray (m_aStyleList at +0x23F0: m_pData, m_nCount, m_nAllocated zero-initialized).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs the base CGuiPanel and all 10 member subobjects in declaration order under SEH states 0..10.
 * 2. Loads the "lti_stylemap2" layout resource via LoadLayout(const CResRef&) and binds each label, list box, and button control to its named template element ("LabelTitle", "LabelAvailable", "LabelMapped", "ListStyleIcons", "ListStyleNames", "ListQuickMaps", "ListQuickIcons", "ListQuickNames", "ButtonDone").
 * 3. Registers panel-level input callbacks (events 0x07, 0x19, 0x0D, 0x12, 0x16, 0x06, 0x25) and per-control callbacks on m_btnDone (0x05, 0x29, 0x1D) and on m_lstStyleIcons / m_lstQuickMaps (0x2D).
 * 4. Sets flag bit 0x20000 on all five list boxes via CGuiListBox::EnableFlag, calls FinalizeLayout(), initializes selection indices to -1, populates available styles and quick-map slots, and focuses m_lstStyleNames.
 * 
 * Compiler Codegen Details:
 * - Implicit CResRef and CExoString converting constructors reuse a single 16-byte temporary stack slot ([esp+0x14]) across all LoadLayout/BindControl calls under SEH states 11..19.
 * - Inline CGuiListBox::EnableFlag(0x20000) causes MSVC 7.1 to cache &m_lstStyleIcons (edi), &m_lstStyleNames (ebp), and &m_lstQuickMaps (ebx) across construction, binding, callback registration, flag updates, and focus setup.
 */

struct CResRef {
    unsigned int m_nData[4];
    CResRef(const char* pName);
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pText);
    ~CExoString();
};

typedef void (*GuiCallbackFn)(void*, void*);

extern void OnCloseStyleMap(void*, void*);
extern void OnNavigateUp(void*, void*);
extern void OnNavigateDown(void*, void*);
extern void OnSelectStyle(void*, void*);
extern void OnAssignQuickSlot(void*, void*);
extern void OnDoneFocus(void*, void*);
extern void OnListSelectionChange(void*, void*);

struct CGuiLabel {
    int m_pad00[124]; // 0x000..0x1EF (0x1F0 bytes)
    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiListBox {
    int m_pad00[325];         // 0x000..0x513
    unsigned int m_nFlags;    // 0x514
    int m_pad518[13];         // 0x518..0x54B (total 0x54C bytes)

    CGuiListBox();
    ~CGuiListBox();

    void BindCallback(int nEvent, void* pReceiver, GuiCallbackFn pFn);
    void EnableFlag(unsigned int nFlag) { m_nFlags |= nFlag; }
};

struct CGuiButton {
    int m_pad00[177]; // 0x000..0x2C3 (0x2C4 bytes)
    CGuiButton();
    ~CGuiButton();

    void BindCallback(int nEvent, void* pReceiver, GuiCallbackFn pFn);
};

struct CIntArray {
    int* m_pData;
    int m_nCount;
    int m_nAllocated;

    CIntArray() : m_pData(0), m_nCount(0), m_nAllocated(0) {}
    ~CIntArray();
};

struct CGuiPanel {
    int m_pad04[52]; // 0x004..0x0D3 (0xD4 with vptr)

    CGuiPanel(void* pParent);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pCtrl, const CExoString& sName, int nP3);
    void BindPanelCallback(int nEvent, void* pReceiver, GuiCallbackFn pFn);
    void FinalizeLayout();
    void SetFocusedControl(void* pCtrl, int nP2);
};

struct CGuiPanelStyleMap : public CGuiPanel {
    int m_nFieldD4;               // 0x00D4
    CGuiLabel m_lblTitle;         // 0x00D8
    CGuiLabel m_lblAvailable;     // 0x02C8
    CGuiLabel m_lblMapped;        // 0x04B8
    CGuiListBox m_lstStyleIcons;  // 0x06A8
    CGuiListBox m_lstStyleNames;  // 0x0BF4
    CGuiListBox m_lstQuickIcons;  // 0x1140
    CGuiListBox m_lstQuickNames;  // 0x168C
    CGuiListBox m_lstQuickMaps;   // 0x1BD8
    CGuiButton m_btnDone;         // 0x2124
    int m_nSelectedStyle;         // 0x23E8
    int m_nSelectedSlot;          // 0x23EC
    CIntArray m_aStyleList;       // 0x23F0

    CGuiPanelStyleMap(void* pParent);
    virtual ~CGuiPanelStyleMap();

    void PopulateAvailableStyles();
    void PopulateQuickMapSlots();
};

CGuiPanelStyleMap::CGuiPanelStyleMap(void* pParent)
    : CGuiPanel(pParent)
{
    m_nFieldD4 = 0;

    LoadLayout("lti_stylemap2");

    BindControl(&m_lblTitle, "LabelTitle", 1);
    BindControl(&m_lblAvailable, "LabelAvailable", 1);
    BindControl(&m_lblMapped, "LabelMapped", 1);
    BindControl(&m_lstStyleIcons, "ListStyleIcons", 1);
    BindControl(&m_lstStyleNames, "ListStyleNames", 1);
    BindControl(&m_lstQuickMaps, "ListQuickMaps", 1);
    BindControl(&m_lstQuickIcons, "ListQuickIcons", 1);
    BindControl(&m_lstQuickNames, "ListQuickNames", 1);

    BindPanelCallback(0x07, this, OnCloseStyleMap);
    BindPanelCallback(0x19, this, OnNavigateUp);
    BindPanelCallback(0x0D, this, OnNavigateDown);
    BindPanelCallback(0x12, this, OnSelectStyle);
    BindPanelCallback(0x16, this, OnAssignQuickSlot);
    BindPanelCallback(0x06, this, OnCloseStyleMap);
    BindPanelCallback(0x25, this, OnCloseStyleMap);

    BindControl(&m_btnDone, "ButtonDone", 1);

    m_btnDone.BindCallback(0x05, this, OnCloseStyleMap);
    m_btnDone.BindCallback(0x29, this, OnCloseStyleMap);
    m_btnDone.BindCallback(0x1D, this, OnDoneFocus);

    m_lstStyleIcons.BindCallback(0x2D, this, OnListSelectionChange);
    m_lstQuickMaps.BindCallback(0x2D, this, OnListSelectionChange);

    m_lstStyleIcons.EnableFlag(0x20000);
    m_lstStyleNames.EnableFlag(0x20000);
    m_lstQuickMaps.EnableFlag(0x20000);
    m_lstQuickIcons.EnableFlag(0x20000);
    m_lstQuickNames.EnableFlag(0x20000);

    FinalizeLayout();

    m_nSelectedStyle = -1;
    m_nSelectedSlot = -1;

    PopulateAvailableStyles();
    PopulateQuickMapSlots();
    SetFocusedControl(&m_lstStyleNames, 0);
}
