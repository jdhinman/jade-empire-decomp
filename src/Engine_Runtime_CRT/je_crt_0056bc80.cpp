// Function: je_crt_0056bc80
// Address:  0x0056bc80 (1237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:52:48.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056bc80
/*
 * Notes:
 * Constructor `CGuiLogPanel::CGuiLogPanel(OwnerArg *owner)` (`__thiscall`, 1 stack arg, 1,237 bytes) for the dialogue/message history GUI panel (`"lti_message"`). Initializes `GuiPanelBase(owner)` and child controls (`m_ctrl1`, `m_ctrl2`, `m_ctrl3`, `m_listBox`, `m_ctrl5..m_ctrl8`, `m_audio`, `m_vec`) with EH unwind tracking (states 0..0xe, 0x48-byte stack frame). Loads GUI layout `"lti_message"`, binds `"ButtonHear"` (`m_ctrl1`) and `"ButtonBack"` (`m_ctrl2`), widens `m_ctrl1` if `CalcWidth(1) + 14 > rect.w`, and registers 4 event callbacks on each button and 6 on the panel. Enables sub-object `0x6a` via `owner->GetManager()->GetSubObj(0x6a)->vfn_3c(1)`, binds `"LabelTitle"` (`m_ctrl3`) and `"lsChoices"` (`m_listBox`), initializes layout and focus, then populates `m_listBox` from the 100-entry circular message buffer at `g_pGlobalApp->m_pData` (`m_nCount` at +0x2e4, `m_nStart` at +0x2f0), creating a `ListItem` for each `(startIdx + i) % 100` entry with 4 callbacks and selecting the last entry. Codegen notes: using `uint32_t m_resRef[4]` (no `/GS` cookie), 12-byte `GuiString`, non-`extern "C"` `FreeArrayMem` (restoring EH state 9 transition in `~GuiArray`), local `count`, `UIListBox::GetTarget()`, and local `pMgr` produces a 100% 351/351 instruction match.
 */

#include "je_common.h"

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    GuiRect() {
        x = y = w = h = 0;
    }
};

struct IntVec3 {
    int32_t x, y, z;
    IntVec3() : x(0), y(0), z(0) {}
};

struct GuiResRef {
    uint32_t m_resRef[4];
    GuiResRef(const char *name);
};

struct GuiString {
    char *m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStringLength;
    GuiString(const char *text);
    ~GuiString();
};

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
void FreeArrayMem(void *ptr);

template <typename T>
struct GuiArray {
    int32_t m_nCount;
    int32_t m_nAlloc;
    T *m_pData;

    GuiArray() : m_nCount(0), m_nAlloc(0), m_pData(0) {}
    ~GuiArray() {
        if (m_pData != 0) {
            FreeArrayMem(m_pData);
        }
    }
    void SetSize(int32_t count);
    T &operator[](int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pData[index];
    }
};

struct ListItem {
    uint8_t pad00[0x4c];
    int32_t m_nIndex;
    void RegisterCallback(int32_t eventId, void *target, void (*cb)());
};

struct SubControl230 {
    int32_t CalcWidth(int32_t arg);
};

struct UIControlA {
    GuiRect m_rect;
    uint8_t pad14[0x21c];
    SubControl230 m_sub230;
    uint8_t pad231[0x93];

    UIControlA();
    virtual ~UIControlA();
    virtual void SetRect(const GuiRect &rect);
    void RegisterCallback(int32_t eventId, void *target, void (*cb)());
};

struct UIControlB {
    uint8_t pad00[0x1f0];
    UIControlB();
    ~UIControlB();
};

struct ListBoxTarget {
    uint8_t pad00[0x2ac];
    IntVec3 m_vec;
};

struct UIListBox {
    uint8_t pad00[0x4e0];
    GuiRect m_rect;
    uint8_t pad4f0[0x26];
    uint8_t m_flags;
    uint8_t pad517[0xd];
    ListBoxTarget *m_pTarget;
    uint8_t pad528[0x24];

    UIListBox();
    ~UIListBox();
    void SetEnabled(int32_t flag);
    void SetFlag2() { m_flags |= 2; }
    ListBoxTarget *GetTarget() { return m_pTarget; }
    void SetItems(GuiArray<ListItem *> *items, int32_t a, int32_t b, int32_t c, int32_t d);
    void SelectItem(int32_t index, int32_t flag);
};

struct AudioMember {
    uint8_t pad00[0x5c];
    AudioMember();
    ~AudioMember();
};

struct TargetSubObj {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c(int32_t flag);
};

struct ManagerObj {
    TargetSubObj *GetSubObj(int32_t id);
};

struct OwnerArg {
    virtual ManagerObj *GetManager();
};

struct GlobalData {
    uint8_t pad00[0x2e4];
    int32_t m_nCount;
    uint8_t pad2e8[0x8];
    int32_t m_nStart;
};

struct GlobalApp {
    uint8_t pad00[0xa0];
    GlobalData *m_pData;
};

extern GlobalApp *g_pGlobalApp;

extern const char g_szResRef[];
extern const char g_szCtrl1[];
extern const char g_szCtrl2[];
extern const char g_szCtrl3[];
extern const char g_szListBox[];

extern void cb_01();
extern void cb_02();
extern void cb_03();
extern void cb_04();
extern void cb_05();
extern void cb_06();
extern void cb_07();
extern void cb_08();
extern void cb_09();
extern void cb_10();
extern void cb_11();
extern void cb_12();
extern void cb_13();
extern void cb_14();
extern void cb_15();
extern void cb_16();
extern void cb_17();
extern void cb_18();

struct GuiPanelBase {
    GuiRect m_rect;
    uint8_t pad14[0xc0];

    GuiPanelBase(OwnerArg *owner);
    virtual ~GuiPanelBase();
    void LoadGui(GuiResRef *resRef);
    void BindControl(void *ctrl, GuiString *name, int32_t flag);
    void RegisterCallback(int32_t eventId, void *target, void (*cb)());
    void InitLayout();
    void SetFocusCtrl(void *ctrl, int32_t flag);
    ListItem *CreateItem(int32_t index);
    void SetPanelRect(const GuiRect &rect);
};

struct CGuiLogPanel : public GuiPanelBase {
    UIControlA m_ctrl1;
    UIControlA m_ctrl2;
    UIControlB m_ctrl3;
    UIListBox m_listBox;
    UIControlB m_ctrl5;
    UIControlB m_ctrl6;
    UIControlB m_ctrl7;
    UIControlB m_ctrl8;
    int32_t m_nField1558;
    AudioMember m_audio;
    IntVec3 m_vec;

    CGuiLogPanel(OwnerArg *owner);
    virtual ~CGuiLogPanel();
};

CGuiLogPanel::CGuiLogPanel(OwnerArg *owner)
    : GuiPanelBase(owner)
{
    GuiRect rect1;
    GuiArray<ListItem *> items;

    {
        GuiResRef resRef(g_szResRef);
        LoadGui(&resRef);
    }
    {
        GuiString name(g_szCtrl1);
        BindControl(&m_ctrl1, &name, 1);
    }
    {
        GuiString name(g_szCtrl2);
        BindControl(&m_ctrl2, &name, 1);
    }

    int32_t width = m_ctrl1.m_sub230.CalcWidth(1);
    GuiRect rect2 = m_ctrl1.m_rect;
    if (width + 0xe > rect2.w) {
        rect2.w = width + 0xe;
        m_ctrl1.SetRect(rect2);
    }

    m_ctrl1.RegisterCallback(0x5, this, cb_01);
    m_ctrl1.RegisterCallback(0x29, this, cb_02);
    m_ctrl1.RegisterCallback(0x1d, this, cb_03);
    m_ctrl1.RegisterCallback(0x1e, this, cb_04);

    m_ctrl2.RegisterCallback(0x5, this, cb_05);
    m_ctrl2.RegisterCallback(0x29, this, cb_06);
    m_ctrl2.RegisterCallback(0x1d, this, cb_07);
    m_ctrl2.RegisterCallback(0x1e, this, cb_08);

    m_listBox.SetEnabled(1);
    m_listBox.SetFlag2();

    RegisterCallback(0x19, this, cb_09);
    RegisterCallback(0xd, this, cb_10);
    RegisterCallback(0x2e, this, cb_11);
    RegisterCallback(0x2f, this, cb_12);
    RegisterCallback(0x6, this, cb_13);
    RegisterCallback(0x25, this, cb_14);

    ManagerObj *pMgr = owner->GetManager();
    pMgr->GetSubObj(0x6a)->vfn_3c(1);

    {
        GuiString name(g_szCtrl3);
        BindControl(&m_ctrl3, &name, 1);
    }
    {
        GuiString name(g_szListBox);
        BindControl(&m_listBox, &name, 1);
    }

    InitLayout();
    SetFocusCtrl(&m_ctrl1, 0);

    GlobalData *pData = g_pGlobalApp->m_pData;
    int32_t startIdx = pData->m_nStart;
    int32_t count = pData->m_nCount;
    items.SetSize(count);

    rect1 = m_listBox.m_rect;
    m_vec = m_listBox.GetTarget()->m_vec;

    for (int32_t i = 0; i < pData->m_nCount; ++i) {
        int32_t modVal = (startIdx + i) % 100;
        ListItem *item = CreateItem(modVal);
        item->RegisterCallback(0x2a, this, cb_15);
        item->RegisterCallback(0x5, this, cb_16);
        item->RegisterCallback(0x1d, this, cb_17);
        item->RegisterCallback(0x1e, this, cb_18);
        item->m_nIndex = modVal;
        items[i] = item;
    }

    m_listBox.SetItems(&items, 1, 0, 1, 1);
    m_listBox.SelectItem(items.m_nCount - 1, 0);

    rect1 = m_rect;
    SetPanelRect(rect1);
    m_nField1558 = 0;
}
