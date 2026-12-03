// Function: je_ai_00567a30
// Address:  0x00567a30 (1302 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T19:57:15.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00567a30
/*
 * Notes:
 * GuiLegendPanel derives from GuiPanelBase (0xd4 bytes) and embeds a 0x1f0-byte background GuiCtrl (+0xd4), two 7-element arrays of 0x1f0-byte GuiCtrl objects for legend icons (+0x2c4..+0x1054) and legend labels (+0x1054..+0x1de4), and a 0x2c4-byte close GuiButton (+0x1de4). After loading its layout ResRef, binding the background and close button, registering close-button callbacks (events 5 and 0x29) and panel callbacks (events 6 and 0x25), and setting the close button as the default control, it binds all 7 icon controls and all 7 label controls in order and calls InitPanel(). It then fetches 2DA table 0xa9 (169) from the global 2DA manager and loops over rows 0..6: reading column 1 into a CExoString (falling back to an empty string on failure) to assign the icon texture ResRef at GuiCtrl+0xf0, and reading integer column 2 to assign the localized TLK StrRef at GuiCtrl+0x1b8. Modders customizing the map legend can edit rows 0..6 of 2DA table 169 (column 1 = icon ResRef, column 2 = TLK StrRef); adding more than 7 entries requires expanding both control arrays and the loop bound.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const char* sz);
};

struct CResRef {
    uint32_t m_resRef[4];
    CResRef(const char* sz);
    CResRef(const CExoString& s);
};

struct C2DATable {
    virtual void Slot00();
    virtual void Slot04();
    virtual uint32_t GetNumRows();
    virtual int32_t GetCExoStringEntry(int32_t nRow, int32_t nCol, CExoString* pOut);
};

struct C2DA {
    uint8_t m_pad[0x1c];
    C2DATable m_table;
    void GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOut);
};

struct C2DAManager {
    C2DA* Get2DA(int32_t nId);
};

struct C2DAHolder {
    C2DAManager* m_pMgr;
};

extern C2DAHolder* g_p2DAHolder;

struct GuiSubRes {
    void SetResRef(const CResRef& res, int32_t bFlag);
};

struct GuiTextSub {
    void SetStrRef(int32_t nStrRef);
};

struct GuiCtrl {
    uint8_t m_pad0[0xf0];
    GuiSubRes m_sub;
    uint8_t m_pad1[0x1b8 - 0xf1];
    GuiTextSub m_text;
    uint8_t m_pad2[0x1f0 - 0x1b9];
    GuiCtrl();
    ~GuiCtrl();
};

struct GuiButton {
    uint8_t m_data[0x2c4];
    GuiButton();
    ~GuiButton();
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pFn);
};

struct GuiManager {};

struct GuiPanelBase {
    uint8_t m_data[0xd0];
    GuiPanelBase(GuiManager* pMgr);
    virtual ~GuiPanelBase();
    void LoadLayout(const CResRef& res);
    void BindControl(void* pCtrl, const CExoString& name, int32_t bFlag);
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pFn);
    void SetDefaultControl(void* pCtrl, int32_t bFlag);
};

extern void __cdecl cbClose5();
extern void __cdecl cbClose29();
extern void __cdecl cbPanel6();
extern void __cdecl cbPanel25();

struct GuiLegendPanel : public GuiPanelBase {
    GuiCtrl m_bg;
    GuiCtrl m_icons[7];
    GuiCtrl m_labels[7];
    GuiButton m_btnClose;

    void InitPanel();
    GuiLegendPanel(GuiManager* pMgr);
};

GuiLegendPanel::GuiLegendPanel(GuiManager* pMgr)
    : GuiPanelBase(pMgr)
{
    LoadLayout("layout");
    BindControl(&m_bg, "bg", 1);
    BindControl(&m_btnClose, "close", 1);

    m_btnClose.RegisterCallback(0x5, this, (void*)cbClose5);
    m_btnClose.RegisterCallback(0x29, this, (void*)cbClose29);
    RegisterCallback(0x6, this, (void*)cbPanel6);
    RegisterCallback(0x25, this, (void*)cbPanel25);
    SetDefaultControl(&m_btnClose, 0);

    BindControl(&m_icons[0], "i0", 1);
    BindControl(&m_icons[1], "i1", 1);
    BindControl(&m_icons[2], "i2", 1);
    BindControl(&m_icons[3], "i3", 1);
    BindControl(&m_icons[4], "i4", 1);
    BindControl(&m_icons[5], "i5", 1);
    BindControl(&m_icons[6], "i6", 1);

    BindControl(&m_labels[0], "l0", 1);
    BindControl(&m_labels[1], "l1", 1);
    BindControl(&m_labels[2], "l2", 1);
    BindControl(&m_labels[3], "l3", 1);
    BindControl(&m_labels[4], "l4", 1);
    BindControl(&m_labels[5], "l5", 1);
    BindControl(&m_labels[6], "l6", 1);

    InitPanel();

    C2DA* p2DA = g_p2DAHolder->m_pMgr->Get2DA(0xa9);
    CExoString sIcon;
    for (int32_t i = 0; i < 7; ++i) {
        if (!p2DA->m_table.GetCExoStringEntry(i, 1, &sIcon)) {
            sIcon = "";
        }
        m_icons[i].m_sub.SetResRef(sIcon, 0);
        int32_t nStrRef;
        p2DA->GetINTEntry(i, 2, &nStrRef);
        m_labels[i].m_text.SetStrRef(nStrRef);
    }
}
