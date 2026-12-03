// Function: je_crt_0056adc0
// Address:  0x0056adc0 (1512 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T19:30:08.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056adc0
/*
 * Notes:
 * GuiOptionsSubPanel derives from GuiPanelBase (0xd4 bytes) and embeds six 0x1f0-byte GuiCtrl controls (+0xd4, +0x810, +0xa00, +0xbf0, +0xde0, +0xfd0), a 0x54c-byte GuiListBox (+0x2c4), a 0x9c-byte GuiBgCtrl (+0x11c0), and a 0x10-byte CListHelper (+0x126c). It loads its layout ResRef, configures parent panel 0x6a (clearing its flag, setting visibility to 1, and zeroing field +0x50), registers two panel-level callbacks (events 5 and 9), binds seven named controls, sizes the background control to 640x480 (0x280 x 0x1e0), and shifts the +0xbf0 button downward by 2 pixels. It then iterates over g_entries, allocating a 0x2c4-byte GuiItem per entry, assigning its localized StrRef from EntryRec::m_strRef, fixing each row height to 25 (0x19) pixels, setting flags (+0x48 = 0, +0x49 = 4), registering four item callbacks (events 5, 0x29, 6, 0x1d), preserving the low 3 alignment bits while setting bit 0x10, and accumulating total list height (nCount * 25). After populating the list box and resizing its height, it selects g_pState->m_selectedIdx when g_nMode == 0 and the index is non-negative (defaulting to 0), sets the global active flag (+0x34 = 1), activates the panel, and stores nArg at +0x127c. Modders changing row height must adjust both the 25-pixel item height and the height accumulation; adding list entries automatically scales the list box height.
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
    uint32_t m_resRef[4];
    CResRef(const char* sz);
};

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    GuiRect() : x(0), y(0), w(0), h(0) {}
    GuiRect(int32_t a, int32_t b, int32_t c, int32_t d) : x(a), y(b), w(c), h(d) {}
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, int32_t bFatal);
};

struct CLogHolder {
    uint8_t m_pad[0x08];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;
extern void __cdecl MemFree(void* p);

struct GuiTextSub {
    uint8_t m_pad[0x30];
    int32_t m_align;
    void SetStrRef(uint32_t nStrRef);
    void SetAlign(int32_t nAlign);
};

struct GuiItem {
    virtual void Slot00();
    virtual void SetRect(const GuiRect* pRect);
    virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68();
    virtual void Init(const GuiRect* pRect, uint32_t nProto);

    uint8_t m_pad0[0x44];
    uint8_t m_48;
    uint8_t m_49;
    uint8_t m_pad1[2];
    uint32_t m_4c;
    uint8_t m_pad2[0x28c - 0x50];
    GuiTextSub m_28c;
    uint8_t m_pad3[0x2c4 - 0x2c0];

    GuiItem();
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pFn);
};

template <typename T>
struct CExoArrayList {
    int32_t m_num;
    int32_t m_alloc;
    T* m_data;

    CExoArrayList() : m_num(0), m_alloc(0), m_data(0) {}
    ~CExoArrayList() {
        if (m_data) {
            MemFree(m_data);
        }
    }
    void Allocate(int32_t nSize);
    __forceinline void Add(T elem) {
        if (m_num > m_alloc) {
            g_pLogHolder->m_pLog->Assert(0x77c, "ExoArrayList.h", 0);
        }
        if (m_num == m_alloc) {
            Allocate(m_alloc != 0 ? m_alloc * 2 : 16);
        }
        m_data[m_num] = elem;
        m_num++;
    }
    __forceinline T& operator[](int32_t idx) {
        if (idx < 0 || idx >= m_num) {
            g_pLogHolder->m_pLog->Assert(0x731, "ExoArrayList.h", 0);
        }
        return m_data[idx];
    }
};

struct GuiCtrl {
    virtual void Slot00();
    virtual void SetRect(const GuiRect* pRect);
    GuiRect m_rect;
    uint8_t m_pad[0x1f0 - 0x14];
    GuiCtrl();
    ~GuiCtrl();
};

struct GuiBgCtrl {
    virtual void Slot00();
    virtual void SetRect(const GuiRect* pRect);
    uint8_t m_pad[0x9c - 0x04];
    GuiBgCtrl();
    ~GuiBgCtrl();
};

struct GuiListBox {
    virtual void Slot00();
    virtual void SetRect(const GuiRect* pRect);
    GuiRect m_rect;
    uint8_t m_pad0[0x148 - 0x14];
    uint32_t m_148;
    uint8_t m_pad1[0x4e0 - 0x14c];
    GuiRect m_itemRect;
    uint8_t m_pad2[0x524 - 0x4f0];
    uint32_t m_itemProto;
    uint8_t m_pad3[0x54c - 0x528];

    GuiListBox();
    ~GuiListBox();
    void SetItems(CExoArrayList<GuiItem*>* pItems, int32_t a, int32_t b, int32_t c, int32_t d);
    void SetSelected(int32_t nIdx, int32_t bFlag);
};

struct AttachResult {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct CListHelper {
    uint8_t m_data[0x10];
    CListHelper();
    AttachResult Attach(uint32_t* pVal);
};

struct GuiSubPanel {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38();
    virtual void SetVisible(int32_t bVis);
    uint8_t m_pad[0x50 - 0x04];
    uint32_t m_50;
};

struct GuiManager {
    void SetPanelFlag(int32_t nPanelId, int32_t nFlag);
    GuiSubPanel* GetPanel(int32_t nPanelId);
};

struct GuiPanelBase {
    uint8_t m_data[0xd0];
    GuiPanelBase(GuiManager* pMgr);
    virtual ~GuiPanelBase();
    void LoadLayout(const CResRef& res);
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pFn);
    void BindControl(void* pCtrl, const CExoString& name, int32_t bFlag);
    void SetActive(int32_t bActive, int32_t bFlag);
};

struct EntryRec {
    uint32_t m_strRef;
    uint32_t m_extra;
};

struct GlobalState {
    uint8_t m_pad[0xed44];
    int32_t m_selectedIdx;
};

struct GlobalFlagObj {
    uint8_t m_pad[0x34];
    int32_t m_flag;
};

extern CExoArrayList<EntryRec> g_entries;
extern int32_t g_nMode;
extern GlobalState* g_pState;
extern GlobalFlagObj* g_pGlobalFlag;

extern void __cdecl cb5();
extern void __cdecl cb9();
extern void __cdecl cbItem5();
extern void __cdecl cbItem29();
extern void __cdecl cbItem6();
extern void __cdecl cbItem1d();

struct GuiOptionsSubPanel : public GuiPanelBase {
    GuiCtrl m_00d4;
    GuiListBox m_02c4;
    GuiCtrl m_0810;
    GuiCtrl m_0a00;
    GuiCtrl m_0bf0;
    GuiCtrl m_0de0;
    GuiCtrl m_0fd0;
    GuiBgCtrl m_11c0;
    uint32_t m_125c;
    uint32_t m_1260;
    uint32_t m_1264;
    uint32_t m_1268;
    CListHelper m_126c;
    uint32_t m_127c;

    void InitStep1();
    void InitStep2();
    void InitStep3();

    GuiOptionsSubPanel(GuiManager* pMgr, uint32_t nArg);
};

GuiOptionsSubPanel::GuiOptionsSubPanel(GuiManager* pMgr, uint32_t nArg)
    : GuiPanelBase(pMgr)
{
    m_1268 = 0;

    GuiRect rcProto;
    rcProto.h = 0;
    rcProto.w = 0;
    rcProto.y = 0;
    rcProto.x = 0;

    CExoArrayList<GuiItem*> items;

    LoadLayout("layout");

    pMgr->SetPanelFlag(0x6a, 0);
    pMgr->GetPanel(0x6a)->SetVisible(1);
    pMgr->GetPanel(0x6a)->m_50 = 0;

    RegisterCallback(5, this, (void*)cb5);
    RegisterCallback(9, this, (void*)cb9);

    BindControl(&m_02c4, "ctrl1", 1);
    m_126c.Attach(&m_02c4.m_148);

    BindControl(&m_00d4, "ctrl2", 1);
    BindControl(&m_0810, "ctrl3", 1);
    BindControl(&m_0a00, "ctrl4", 1);
    BindControl(&m_0bf0, "ctrl5", 1);
    BindControl(&m_11c0, "ctrl6", 1);
    BindControl(&m_0de0, "ctrl7", 1);

    m_11c0.SetRect(&GuiRect(0, 0, 0x280, 0x1e0));
    GuiRect rcBtn = m_0bf0.m_rect;
    rcBtn.y += 2;
    m_0bf0.SetRect(&rcBtn);

    InitStep1();
    m_125c = 0;
    InitStep2();
    InitStep3();

    uint32_t nTotalH = 0;
    rcProto = m_02c4.m_itemRect;
    uint32_t nItemProto = m_02c4.m_itemProto;
    uint32_t nCount = (uint32_t)g_entries.m_num;

    for (int32_t i = 0; (uint32_t)i < nCount; ++i) {
        GuiItem* pItem = new GuiItem();
        pItem->Init(&rcProto, nItemProto);
        uint32_t nStrRef = g_entries[i].m_strRef;
        pItem->m_28c.SetStrRef(nStrRef);
        rcProto.h = 25;
        pItem->SetRect(&rcProto);
        pItem->m_48 = 0;
        pItem->m_49 = 4;
        pItem->RegisterCallback(5, this, (void*)cbItem5);
        pItem->RegisterCallback(0x29, this, (void*)cbItem29);
        pItem->RegisterCallback(6, this, (void*)cbItem6);
        pItem->RegisterCallback(0x1d, this, (void*)cbItem1d);
        int32_t nAlign = (pItem->m_28c.m_align & 7) | 0x10;
        pItem->m_28c.SetAlign(nAlign);
        items.Add(pItem);
        pItem->m_4c = i;
        nTotalH += 25;
    }

    m_02c4.SetItems(&items, 1, 0, 0, 1);
    GuiRect rcList = m_02c4.m_rect;
    rcList.h = nTotalH;
    m_02c4.SetRect(&rcList);

    if (g_nMode == 0) {
        int32_t nIdx = g_pState->m_selectedIdx;
        if (nIdx >= 0) {
            m_02c4.SetSelected(nIdx, 0);
        } else {
            m_02c4.SetSelected(0, 0);
        }
    } else {
        m_02c4.SetSelected(0, 0);
    }

    g_pGlobalFlag->m_flag = 1;
    m_1260 = 0;
    SetActive(1, 0);
    m_127c = nArg;
    m_1264 = 0;
}
