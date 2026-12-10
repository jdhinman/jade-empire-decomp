// Function: je_ui_00585e00
// Address:  0x00585e00 (2351 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:50:29.835Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00585e00
/*
 * Notes:
 * CPanelStore::CPanelStore(CGuiParent* pParent) constructs the Merchant Store GUI panel ("lti_store") in Jade Empire's Aurora UI subsystem.
 * 
 * Object layout and embedded controls (total size >= 0x400c):
 * - Base CGuiPanelBase (0xd4 bytes, with m_pParent at +0x28), followed by int m_bCreatedOverlay at +0xd4.
 * - Four CGuiButton controls (0x2c4 bytes each): m_btnPurchase (+0xd8), m_btnD (+0x39c), m_btnInv (+0x660), and m_btnExit (+0x924), followed by int m_bShowingStore at +0xbe8.
 * - Three CGuiListBox controls (0x54c bytes each): m_lbPlayerInv (+0xbec), m_lbStoreItems (+0x1138), and m_lbDesc (+0x1684, with float scroll rates at +0x538 and +0x53c).
 * - Ten CGuiLabel controls (+0x1bd0..+0x2d40, 0x1f0 each), an embedded CGuiWeaponItem preview widget at +0x2f30 (0x514 bytes), and six additional CGuiLabel controls (+0x3444..+0x3df4) for item cost/availability/inventory counts.
 * - An embedded CAuroraArray<void*> at +0x3fe4 (EH state 0x18), a 4-byte CGuiOptionObserver at +0x3ff4 (EH state 0x19), state integers at +0x3ff0, +0x3ff8, +0x3ffc, +0x4000, +0x4004, and C2DA* m_pChapterPrice2DA at +0x4008.
 * 
 * Algorithm and side effects:
 * 1. Initializes all 25 embedded controls with full SEH unwind coverage (states 0..0x1a), clears state fields (+0x3ff0, +0x3ff8, +0x3ffc), loads layout ResRef "lti_store", and binds the title, inventory, and player silver labels.
 * 2. Configures both inventory listboxes with SetListMode(1), binds Purchase/D/Inv/Exit buttons, hooks click/focus/unfocus callbacks on all four buttons, registers panel navigation callbacks (0x19, 0xd, 0x2e, 0x2f), and hooks event 0x5 on m_lbStoreItems (purchase) and m_lbPlayerInv (sell).
 * 3. Ensures overlay panel 0x6a exists and is visible: if already present sets visible and clears m_bCreatedOverlay; otherwise creates it, sets visible and alpha 1.0f (+0x50), and sets m_bCreatedOverlay = 1. Clears tooltip text via m_pParent->GetGuiManager()->SetTooltipText("").
 * 4. Binds the three listboxes and six item-stat labels, sets m_lbDesc's two scroll rate fields (+0x53c, +0x538) to 0.24f, focuses m_btnPurchase, registers cancel/tab callbacks (0x6, 0x25, 0xe, 0x1a), calls InitStorePanel() and FinalizeLayout(), sets m_bShowingStore = 1, and refreshes the store list.
 * 5. Loads chapterprice.2da into m_pChapterPrice2DA (deleting and nulling if Load2DArray() fails), zeroes m_nField4004, and initializes m_nField4000 to -1.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - Scoped CResRef and all 19 implicit CExoString temporaries share stack slot [esp+0x18] (0x18-byte local frame, EH states 0..0x2f).
 * - Inline CGuiParent::GetOverlayPanel prevents push 0x6a from pre-pushing before GetGuiManager()'s virtual call, and inline CGuiListBox scroll-rate setters hoist &m_lbDesc into ebp across insns 461..555, matching all 632 instructions with zero stack delta.
 */

#include <stddef.h>

typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* pszSource);
    ~CExoString();
};

class CResRef {
public:
    int m_nData0;
    int m_nData1;
    int m_nData2;
    int m_nData3;

    CResRef(const char* pszSource);
};

class C2DA {
public:
    virtual ~C2DA();

    int m_nPad04[32];

    C2DA(CResRef resRef, int bFlag);
    int Load2DArray();
};

template <typename T>
class CAuroraArray {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    CAuroraArray() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pElements = 0;
    }

    ~CAuroraArray() {
        if (m_pElements != 0) {
            operator delete(m_pElements);
        }
    }
};

typedef void (__cdecl *GuiCallbackFn)(void*, void*);

class CGuiControlBase {
public:
    virtual ~CGuiControlBase();

    int m_nPad04[19];

    void RegisterEventCallback(int nEvent, void* pTarget, GuiCallbackFn pFn);
};

class CGuiLabel : public CGuiControlBase {
public:
    int m_nPad50[104];

    CGuiLabel();
};

class CGuiWeaponItem : public CGuiControlBase {
public:
    int m_nPad50[305];

    CGuiWeaponItem();
    ~CGuiWeaponItem();
};

class CGuiButton : public CGuiControlBase {
public:
    int m_nPad50[157];

    CGuiButton();
    ~CGuiButton();
};

class CGuiListBox : public CGuiControlBase {
public:
    int m_nPad50[314];
    float m_fScrollRate1;
    float m_fScrollRate2;
    int m_nPad540[3];

    CGuiListBox();
    ~CGuiListBox();

    void SetListMode(int nMode);
    void SetScrollRates(float fRate) { m_fScrollRate2 = fRate; m_fScrollRate1 = fRate; }
};

class CGuiOptionObserver {
public:
    CGuiOptionObserver();
    virtual ~CGuiOptionObserver();
};

class CGuiOverlayPanel {
public:
    virtual ~CGuiOverlayPanel();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void SetVisible(int bVisible);

    int m_nPad04[19];
    float m_fAlpha;
};

class CGuiManager {
public:
    CGuiOverlayPanel* GetPanel(int nPanelId);
    void CreatePanel(int nPanelId, int nFlag);
    void SetTooltipText(const CExoString& sText);
};

class CGuiParent {
public:
    virtual CGuiManager* GetGuiManager();
    CGuiOverlayPanel* GetOverlayPanel(int nId) {
        CGuiManager* pMgr = GetGuiManager();
        return pMgr->GetPanel(nId);
    }
};

class CGuiPanelBase {
public:
    int m_nPad04[9];
    CGuiParent* m_pParent;
    int m_nPad2C[42];

    CGuiPanelBase(CGuiParent* pParent);
    virtual ~CGuiPanelBase();

    void RegisterPanelCallback(int nEvent, void* pTarget, GuiCallbackFn pFn);
    void LoadLayout(const CResRef* pResRef);
    void BindControl(CGuiControlBase* pControl, const CExoString& sName, int nFlag);
    void FinalizeLayout();
    void SetFocusControl(CGuiControlBase* pControl, int nFlag);
};

extern void __cdecl OnStorePurchase(void* pPanel, void* pData);
extern void __cdecl OnStoreFocus(void* pPanel, void* pData);
extern void __cdecl OnStoreUnfocus(void* pPanel, void* pData);
extern void __cdecl OnStoreButtonD(void* pPanel, void* pData);
extern void __cdecl OnStoreButtonInv(void* pPanel, void* pData);
extern void __cdecl OnStoreButtonExit(void* pPanel, void* pData);
extern void __cdecl OnStoreEvent19(void* pPanel, void* pData);
extern void __cdecl OnStoreEvent0D(void* pPanel, void* pData);
extern void __cdecl OnStoreEvent2E(void* pPanel, void* pData);
extern void __cdecl OnStoreEvent2F(void* pPanel, void* pData);
extern void __cdecl OnStoreSell(void* pPanel, void* pData);
extern void __cdecl OnStoreEvent0E(void* pPanel, void* pData);

class CPanelStore : public CGuiPanelBase {
public:
    int m_bCreatedOverlay;
    CGuiButton m_btnPurchase;
    CGuiButton m_btnD;
    CGuiButton m_btnInv;
    CGuiButton m_btnExit;
    int m_bShowingStore;
    CGuiListBox m_lbPlayerInv;
    CGuiListBox m_lbStoreItems;
    CGuiListBox m_lbDesc;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblPlayerInv;
    CGuiLabel m_lblStoreInv;
    CGuiLabel m_lblUnused1;
    CGuiLabel m_lblYourGoldTitle;
    CGuiLabel m_lblUnused2;
    CGuiLabel m_lblPlayerSilverIcon;
    CGuiLabel m_lblUnused3;
    CGuiLabel m_lblPlayerSilver;
    CGuiLabel m_lblUnused4;
    CGuiWeaponItem m_itemPreview;
    CGuiLabel m_lblItemCost;
    CGuiLabel m_lblItemAvail;
    CGuiLabel m_lblItemInInv;
    CGuiLabel m_lblCostVal;
    CGuiLabel m_lblAvailVal;
    CGuiLabel m_lblInInvVal;
    CAuroraArray<void*> m_arrStoreItems;
    int m_nField3FF0;
    CGuiOptionObserver m_observer;
    int m_nField3FF8;
    int m_nField3FFC;
    int m_nField4000;
    int m_nField4004;
    C2DA* m_pChapterPrice2DA;

    CPanelStore(CGuiParent* pParent);
    virtual ~CPanelStore();

    void InitStorePanel();
    void RefreshStoreList(int bShowStore, int nFlag);
};

CPanelStore::CPanelStore(CGuiParent* pParent)
    : CGuiPanelBase(pParent)
    , m_btnPurchase()
    , m_btnD()
    , m_btnInv()
    , m_btnExit()
    , m_lbPlayerInv()
    , m_lbStoreItems()
    , m_lbDesc()
    , m_lblTitle()
    , m_lblPlayerInv()
    , m_lblStoreInv()
    , m_lblUnused1()
    , m_lblYourGoldTitle()
    , m_lblUnused2()
    , m_lblPlayerSilverIcon()
    , m_lblUnused3()
    , m_lblPlayerSilver()
    , m_lblUnused4()
    , m_itemPreview()
    , m_lblItemCost()
    , m_lblItemAvail()
    , m_lblItemInInv()
    , m_lblCostVal()
    , m_lblAvailVal()
    , m_lblInInvVal()
    , m_arrStoreItems()
    , m_observer()
{
    m_nField3FF0 = 0;
    m_nField3FF8 = 0;
    m_nField3FFC = 0;

    {
        CResRef resLayout("lti_store");
        LoadLayout(&resLayout);
    }

    BindControl(&m_lblTitle, "LabelTitle", 1);
    BindControl(&m_lblPlayerInv, "LabelPlayerInv", 1);
    BindControl(&m_lblStoreInv, "LabelStoreInv", 1);
    BindControl(&m_lblYourGoldTitle, "YourGoldTitle", 1);
    BindControl(&m_lblPlayerSilverIcon, "PlayerSilverIcon", 1);
    BindControl(&m_lblPlayerSilver, "PlayerSilver", 1);

    m_lbStoreItems.SetListMode(1);
    m_lbPlayerInv.SetListMode(1);

    BindControl(&m_btnPurchase, "ButtonPurchase", 1);
    BindControl(&m_btnD, "ButtonD", 1);
    BindControl(&m_btnInv, "ButtonInv", 1);
    BindControl(&m_btnExit, "ButtonExit", 1);

    m_btnPurchase.RegisterEventCallback(0x5, this, OnStorePurchase);
    m_btnPurchase.RegisterEventCallback(0x29, this, OnStorePurchase);
    m_btnPurchase.RegisterEventCallback(0x1d, this, OnStoreFocus);
    m_btnPurchase.RegisterEventCallback(0x1e, this, OnStoreUnfocus);

    m_btnD.RegisterEventCallback(0x5, this, OnStoreButtonD);
    m_btnD.RegisterEventCallback(0x29, this, OnStoreButtonD);
    m_btnD.RegisterEventCallback(0x1d, this, OnStoreFocus);
    m_btnD.RegisterEventCallback(0x1e, this, OnStoreUnfocus);

    m_btnInv.RegisterEventCallback(0x5, this, OnStoreButtonInv);
    m_btnInv.RegisterEventCallback(0x29, this, OnStoreButtonInv);
    m_btnInv.RegisterEventCallback(0x1d, this, OnStoreFocus);
    m_btnInv.RegisterEventCallback(0x1e, this, OnStoreUnfocus);

    m_btnExit.RegisterEventCallback(0x5, this, OnStoreButtonExit);
    m_btnExit.RegisterEventCallback(0x29, this, OnStoreButtonExit);
    m_btnExit.RegisterEventCallback(0x1d, this, OnStoreFocus);
    m_btnExit.RegisterEventCallback(0x1e, this, OnStoreUnfocus);

    RegisterPanelCallback(0x19, this, OnStoreEvent19);
    RegisterPanelCallback(0xd, this, OnStoreEvent0D);
    RegisterPanelCallback(0x2e, this, OnStoreEvent2E);
    RegisterPanelCallback(0x2f, this, OnStoreEvent2F);

    m_lbStoreItems.RegisterEventCallback(0x5, this, OnStorePurchase);
    m_lbPlayerInv.RegisterEventCallback(0x5, this, OnStoreSell);

    if (pParent->GetOverlayPanel(0x6a) != 0) {
        pParent->GetOverlayPanel(0x6a)->SetVisible(1);
        m_bCreatedOverlay = 0;
    } else {
        pParent->GetGuiManager()->CreatePanel(0x6a, 0);
        pParent->GetOverlayPanel(0x6a)->SetVisible(1);
        pParent->GetOverlayPanel(0x6a)->m_fAlpha = 1.0f;
        m_bCreatedOverlay = 1;
    }

    m_pParent->GetGuiManager()->SetTooltipText("");

    BindControl(&m_lbPlayerInv, "ListBoxPlayerInventory", 1);
    BindControl(&m_lbStoreItems, "ListBoxStoreItems", 1);
    BindControl(&m_lbDesc, "ListBoxDesc", 1);
    BindControl(&m_lblItemCost, "LabelItemCost", 1);
    BindControl(&m_lblItemAvail, "LabelItemAvail", 1);
    BindControl(&m_lblItemInInv, "LabelItemInInv", 1);
    BindControl(&m_lblCostVal, "ItemCost", 1);
    BindControl(&m_lblAvailVal, "ItemAvail", 1);
    BindControl(&m_lblInInvVal, "ItemInInv", 1);

    m_lbDesc.SetScrollRates(0.24f);

    SetFocusControl(&m_btnPurchase, 0);

    RegisterPanelCallback(0x6, this, OnStoreButtonD);
    RegisterPanelCallback(0x25, this, OnStoreButtonD);
    RegisterPanelCallback(0xe, this, OnStoreEvent0E);
    RegisterPanelCallback(0x1a, this, OnStoreEvent0E);

    InitStorePanel();
    FinalizeLayout();

    m_bShowingStore = 1;
    RefreshStoreList(1, 0);

    m_pChapterPrice2DA = new C2DA("chapterprice", 0);
    if (m_pChapterPrice2DA != 0 && !m_pChapterPrice2DA->Load2DArray()) {
        delete m_pChapterPrice2DA;
        m_pChapterPrice2DA = 0;
    }

    m_nField4004 = 0;
    m_nField4000 = -1;
}
