// Function: je_crt_00537d00
// Address:  0x00537d00 (587 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:11:13.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00537d00
/*
 * Notes:
 * CGuiInventorySubPanel::CGuiInventorySubPanel (VA 0x00537d00, Engine_Runtime_CRT.cpp) constructs a GUI menu panel derived from CGuiPanelBase (size 0xd4) with five CGuiLabel controls (0x1f0 bytes each at +0xd4, +0x810, +0xa00, +0xbf0, and +0xde0), one CGuiListBox control (0x54c bytes at +0x2c4), an integer CExoArrayList at +0xfd0, and a selected-index field at +0xfdc initialized to -1.
 * 
 * Initialization sequence: invokes the CGuiPanelBase(pParent) constructor, installs the derived vtable, default-constructs all six GUI child controls and the empty integer array list under SEH unwinding (states 0 through 7), and initializes m_nSelectedIndex to -1.
 * 
 * Layout and binding: loads the panel layout from a CResRef implicitly constructed from a resource name string, then binds all six child controls by name via BindControl with implicit CExoString temporaries and flag 1.
 * 
 * Events and focus: calls InitializeControls() to finalize widget geometry, registers two event callbacks (event IDs 5 and 6) targeting this panel instance, and assigns initial focus to the list box at +0x2c4 with flag 0. Modders customizing this menu layout must preserve the six bound control names in the corresponding GUI resource file so BindControl attaches every label and the list box cleanly.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const char* szResRef);
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    ~CExoString();
};

class CGuiLabel {
public:
    uint8_t m_data[0x1f0];
    CGuiLabel();
    ~CGuiLabel();
};

class CGuiListBox {
public:
    uint8_t m_data[0x54c];
    CGuiListBox();
    ~CGuiListBox();
};

class CExoArrayListInt {
public:
    int32_t* element;
    int32_t num;
    int32_t array_size;

    CExoArrayListInt() {
        element = 0;
        num = 0;
        array_size = 0;
    }
    ~CExoArrayListInt();
};

class CGuiPanelBase {
public:
    uint8_t m_baseData[0xd0];

    CGuiPanelBase(void* pParent);
    virtual ~CGuiPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int32_t bFlag);
    void InitializeControls();
    void RegisterCallback(int32_t nEventId, void* pTarget, void (*pfnCallback)());
    void SetFocusControl(void* pControl, int32_t bFlag);
};

extern void OnPanelEvent5();
extern void OnPanelEvent6();

class CGuiInventorySubPanel : public CGuiPanelBase {
public:
    CGuiLabel m_lblHeader;       // 0x00d4..0x02c3
    CGuiListBox m_lstItems;      // 0x02c4..0x080f
    CGuiLabel m_lblDetail1;      // 0x0810..0x09ff
    CGuiLabel m_lblDetail2;      // 0x0a00..0x0bef
    CGuiLabel m_lblDetail3;      // 0x0bf0..0x0ddf
    CGuiLabel m_lblDetail4;      // 0x0de0..0x0fcf
    CExoArrayListInt m_arrIds;   // 0x0fd0..0x0fdb
    int32_t m_nSelectedIndex;    // 0x0fdc

    CGuiInventorySubPanel(void* pParent);
    virtual ~CGuiInventorySubPanel();
};

CGuiInventorySubPanel::CGuiInventorySubPanel(void* pParent)
    : CGuiPanelBase(pParent)
    , m_lblHeader()
    , m_lstItems()
    , m_lblDetail1()
    , m_lblDetail2()
    , m_lblDetail3()
    , m_lblDetail4()
    , m_arrIds()
{
    m_nSelectedIndex = -1;
    LoadLayout("gui_panel");
    BindControl(&m_lblHeader, "lbl_header", 1);
    BindControl(&m_lstItems, "lst_items", 1);
    BindControl(&m_lblDetail1, "lbl_detail1", 1);
    BindControl(&m_lblDetail2, "lbl_detail2", 1);
    BindControl(&m_lblDetail3, "lbl_detail3", 1);
    BindControl(&m_lblDetail4, "lbl_detail4", 1);
    InitializeControls();
    RegisterCallback(5, this, OnPanelEvent5);
    RegisterCallback(6, this, OnPanelEvent6);
    SetFocusControl(&m_lstItems, 0);
}
