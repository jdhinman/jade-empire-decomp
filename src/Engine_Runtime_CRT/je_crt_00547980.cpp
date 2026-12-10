// Function: je_crt_00547980
// Address:  0x00547980 (3389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:47:55.837Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00547980
/*
 * Notes:
 * CGuiKeyConfigPanel::CGuiKeyConfigPanel(CGuiManager* pGuiMan) constructs the keyboard and mouse keybinding configuration UI panel (layout "lti_kbms_cfg").
 * 
 * Class layout and key offsets:
 * - Inherits from CGuiPanel (0xd4 bytes), followed by three CGuiListBox instances: m_ListBoxAction (+0x00d4, 0x54c B) and m_ListBoxKey[2] (+0x0620, 2 * 0x54c B), constructed via __ehvec_ctor.
 * - Embeds 9 CGuiLabel controls (+0x10b8..+0x2038, 0x1f0 B each), 6 CGuiButton controls (+0x2228..+0x2ffc, 0x2c4 B each), m_LabelDirections (+0x32c0), action count m_nNumActions (+0x34b0 = 35 / 0x23), active key column m_nActiveList (+0x34bc), a working copy of CKeyMappingTable m_KeyMap (+0x34c0, 0x32a0 bytes copied from g_pAppManager->m_KeyMap at +0x604 via rep movsd), m_bFlag676c (+0x676c = 1), m_Timer6770 (+0x6770), m_Sound6774 (+0x6774), and m_nState6778 (+0x6778).
 * 
 * Algorithm and behavior:
 * 1. Loads "lti_kbms_cfg" via LoadLayout and binds ListBoxAction, ListBoxKey1/2, LabelBG/Action/Key1/Key2/Title/Directions, and ButtonAccept/Cancel/Default with event callbacks (events 5, 6, 0x21, 0x29).
 * 2. Captures prototype item CGuiRect templates (+0x4e0) and item styles (+0x524) from the three list boxes, wires cross-list scroll/navigation callbacks (events 6, 0x21, 0x22, 0x2b, 0x2c, 0x19, 0x0d, 0x2e, 0x2f), and computes scaled vertical item padding as unsigned int nPadding = (int)((float)m_ListBoxKey[0].m_nItemPadding * g_fUiScale + 0.5f).
 * 3. Allocates 35 rows (indices 0..34): for each action, heap-allocates a CGuiActionLabel (0x2b4 B) and two disabled CGuiButton cells (0x2c4 B each), populates localized action/key strings from m_KeyMap, scales row height to (int)(g_fUiScale * 15.0f + 0.5f), and registers event 0x29 rebind callbacks.
 * 4. Calls FinalizeLayout(), fetches localized directions string (StrRef 0x1fe5c) into a 16-byte CTlkString via CTlkTable::GetSimpleString (which clears m_bFlag0c before querying), registers panel-level hotkeys, attaches the three CExoArray<CGuiControl*> lists to the list boxes, clears flag bit 0x4 on each list box, selects row 0 of ListBoxKey1, and calls SelectListBox and RefreshPanel.
 * 
 * Compiler and modding notes:
 * - Built with /GS (stack buffers szActionName[128] and szKeyName[80]) and 46-state C++ EH unwind table. Modders adding custom keybindable actions should adjust m_nNumActions (0x23) and the 0..0x22 loop bound in tandem with CKeyMappingTable capacity, or alter the 15.0f row height multiplier for high-DPI UI scaling.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    const char* CStr() const;
};

struct CResRef {
    int m_nData[4];
    CResRef(const char* szResRef);
};

struct CErrorAssert {
    void Assert(int nLine, const char* szFile, int nUnused);
};

struct CTlkString : public CExoString {
    int m_nExtra;
};

struct CTlkTable {
    unsigned char m_pad00[0xc];
    unsigned char m_bFlag0c; // 0x0c
    unsigned char m_pad0d[0x3];

    void GetSimpleStringImpl(unsigned int nStrRef, CTlkString* pOut, int nGender, int bFlag);
    inline void GetSimpleString(unsigned int nStrRef, CTlkString* pOut, int nGender, int bFlag) {
        m_bFlag0c = 0;
        GetSimpleStringImpl(nStrRef, pOut, nGender, bFlag);
    }
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CErrorAssert* m_pAssert; // 0x08
    unsigned char m_pad0c[0x4];
    CTlkTable* m_pTlkTable;  // 0x10
};

extern CExoBase* g_pExoBase;
extern float g_fUiScale;

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;

    inline CGuiRect() { h = 0; w = 0; y = 0; x = 0; }
};

struct CGuiText {
    int m_nDummy;
    void SetText(const CExoString& sText);
};

struct CGuiControl {
    virtual void V00();
    virtual void SetRect(CGuiRect* pRect); // +0x04
};

template <typename T>
struct CExoArray {
    int m_nNum;
    int m_nAllocatedSize;
    T* m_pElement;

    inline CExoArray() : m_nNum(0), m_nAllocatedSize(0), m_pElement(0) {}
    inline ~CExoArray() {
        if (m_pElement) {
            delete[] m_pElement;
        }
    }
    void SetSize(int nSize);
    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssert->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CGuiLabel : public CGuiControl {
    unsigned char m_pad04[0x1b4];
    CGuiText m_Text;               // 0x1b8
    unsigned char m_pad1bc[0x34];  // total 0x1f0

    CGuiLabel();
    ~CGuiLabel();

    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void InitStyle(CGuiRect* pRect, int nStyle); // +0x74
};

struct CGuiLabelExtra {
    unsigned char m_pad00[0xc4];
    CGuiLabelExtra();
    ~CGuiLabelExtra();
};

struct CGuiActionLabel : public CGuiLabel {
    CGuiLabelExtra m_Extra; // 0x1f0..0x2b3 (total 0x2b4)
};

struct CGuiButton : public CGuiControl {
    unsigned char m_pad04[0x288];
    CGuiText m_Text;               // 0x28c
    unsigned char m_pad290[0x34];  // total 0x2c4

    CGuiButton();
    ~CGuiButton();
    void RegisterCallback(int nEventId, void* pContext, void (*pfnCallback)());

    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void SetEnabled(int bEnabled); // +0x34
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void InitStyle(CGuiRect* pRect, int nStyle); // +0x6c
};

struct CGuiListBox {
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags;         // 0x038
    unsigned char m_pad3c[0x4a4];
    CGuiRect m_ItemRect;           // 0x4e0..0x4ef
    unsigned char m_pad4f0[0x28];
    unsigned char m_nItemPadding;  // 0x518
    unsigned char m_pad519[0xb];
    int m_nItemStyle;              // 0x524
    unsigned char m_pad528[0x24];  // total 0x54c

    CGuiListBox();
    ~CGuiListBox();
    void RegisterCallback(int nEventId, void* pContext, void (*pfnCallback)());
    void SetItems(CExoArray<CGuiControl*>* pItems, int bArg1, int bArg2, int bArg3, int bArg4);
    void SetSelectedIndex(int nIndex, int bNotify);
    inline void ClearHighlightFlag() {
        m_nFlags &= ~4u;
    }
};

struct CKeyMappingTable {
    int m_aData[0xca8]; // 0x32a0 bytes
    CKeyMappingTable();
    ~CKeyMappingTable();
    void GetActionName(int nAction, char* szOut);
    void GetKeyName(int nAction, int nColumn, char* szOut);
};

struct CAppManager {
    unsigned char m_pad00[0x604];
    CKeyMappingTable m_KeyMap; // 0x604
};

extern CAppManager* g_pAppManager;

struct CTimerMember {
    int m_nVal;
    CTimerMember(int nInit);
    ~CTimerMember();
};

struct CSoundRef {
    int m_nVal;
    CSoundRef();
    ~CSoundRef();
};

struct CGuiManager;

struct CGuiPanel {
    unsigned char m_pad04[0xd0]; // total 0xd4

    virtual void V00();

    CGuiPanel(CGuiManager* pGuiMan);
    ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void FinalizeLayout();
    void RegisterCallback(int nEventId, void* pContext, void (*pfnCallback)());
};

extern void OnKeyCfgCancel();      // 0x5435e0
extern void OnKeyCfgAccept();      // 0x544a00
extern void OnKeyCfgSelect();      // 0x5446c0
extern void OnKeyCfgDefault();     // 0x544b80
extern void OnKeyCfgEvent2E();     // 0x5441b0
extern void OnKeyCfgEvent2F();     // 0x544290
extern void OnKeyCfgBindKey();     // 0x546960
extern void OnKeyCfgBack();        // 0x545bd0
extern void OnKeyCfgEvent19();     // 0x544520
extern void OnKeyCfgEvent0D();     // 0x5445f0
extern void OnKeyCfgEvent12();     // 0x543500

struct CGuiKeyConfigPanel : public CGuiPanel {
    CGuiListBox m_ListBoxAction;   // 0x00d4
    CGuiListBox m_ListBoxKey[2];   // 0x0620 (2 * 0x54c = 0xa98)
    CGuiLabel m_LabelUnk1;         // 0x10b8
    CGuiLabel m_LabelUnk2;         // 0x12a8
    CGuiLabel m_LabelUnk3;         // 0x1498
    CGuiLabel m_LabelUnk4;         // 0x1688
    CGuiLabel m_LabelTitle;        // 0x1878
    CGuiLabel m_LabelBG;           // 0x1a68
    CGuiLabel m_LabelAction;       // 0x1c58
    CGuiLabel m_LabelKey1;         // 0x1e48
    CGuiLabel m_LabelKey2;         // 0x2038
    CGuiButton m_ButtonAccept;     // 0x2228
    CGuiButton m_ButtonCancel;     // 0x24ec
    CGuiButton m_ButtonDefault;    // 0x27b0
    CGuiButton m_ButtonUnk1;       // 0x2a74
    CGuiButton m_ButtonUnk2;       // 0x2d38
    CGuiButton m_ButtonUnk3;       // 0x2ffc
    CGuiLabel m_LabelDirections;   // 0x32c0
    int m_nNumActions;             // 0x34b0
    int m_nState34b4;              // 0x34b4
    int m_nPad34b8;                // 0x34b8
    int m_nActiveList;             // 0x34bc
    CKeyMappingTable m_KeyMap;     // 0x34c0 (0x32a0 bytes -> 0x6760)
    int m_pad6760[3];              // 0x6760..0x676b
    int m_bFlag676c;               // 0x676c
    CTimerMember m_Timer6770;      // 0x6770
    CSoundRef m_Sound6774;         // 0x6774
    int m_nState6778;              // 0x6778

    void SelectListBox(CGuiListBox* pList, int bFocus); // 0x5446c0
    void RefreshPanel();                                // 0x545c10

    CGuiKeyConfigPanel(CGuiManager* pGuiMan);
};

CGuiKeyConfigPanel::CGuiKeyConfigPanel(CGuiManager* pGuiMan)
    : CGuiPanel(pGuiMan),
      m_bFlag676c(1),
      m_Timer6770(0)
{
    m_KeyMap = g_pAppManager->m_KeyMap;

    CGuiRect actionRect;
    CGuiRect key1Rect;
    CGuiRect key2Rect;
    CExoArray<CGuiControl*> arrKey1;
    CExoArray<CGuiControl*> arrKey2;
    CExoArray<CGuiControl*> arrAction;

    LoadLayout("lti_kbms_cfg");

    BindControl(&m_ListBoxAction, "ListBoxAction", 1);
    BindControl(&m_ListBoxKey[0], "ListBoxKey1", 1);
    BindControl(&m_ListBoxKey[1], "ListBoxKey2", 1);
    BindControl(&m_LabelBG, "LabelBG", 1);
    BindControl(&m_LabelAction, "LabelAction", 1);
    BindControl(&m_LabelKey1, "LabelKey1", 1);
    BindControl(&m_LabelKey2, "LabelKey2", 1);
    BindControl(&m_LabelTitle, "LabelTitle", 1);
    BindControl(&m_LabelDirections, "LabelDirections", 1);

    BindControl(&m_ButtonAccept, "ButtonAccept", 1);
    m_ButtonAccept.RegisterCallback(6, this, OnKeyCfgCancel);
    m_ButtonAccept.RegisterCallback(5, this, OnKeyCfgAccept);
    m_ButtonAccept.RegisterCallback(0x21, this, OnKeyCfgSelect);
    m_ButtonAccept.RegisterCallback(0x29, this, OnKeyCfgAccept);

    BindControl(&m_ButtonCancel, "ButtonCancel", 1);
    m_ButtonCancel.RegisterCallback(6, this, OnKeyCfgCancel);
    m_ButtonCancel.RegisterCallback(5, this, OnKeyCfgCancel);
    m_ButtonCancel.RegisterCallback(0x21, this, OnKeyCfgSelect);
    m_ButtonCancel.RegisterCallback(0x29, this, OnKeyCfgCancel);

    BindControl(&m_ButtonDefault, "ButtonDefault", 1);
    m_ButtonDefault.RegisterCallback(6, this, OnKeyCfgCancel);
    m_ButtonDefault.RegisterCallback(5, this, OnKeyCfgDefault);
    m_ButtonDefault.RegisterCallback(0x21, this, OnKeyCfgSelect);
    m_ButtonDefault.RegisterCallback(0x29, this, OnKeyCfgDefault);

    actionRect = m_ListBoxAction.m_ItemRect;
    key1Rect = m_ListBoxKey[0].m_ItemRect;
    key2Rect = m_ListBoxKey[1].m_ItemRect;

    int nActionStyle = m_ListBoxAction.m_nItemStyle;
    int nKey1Style = m_ListBoxKey[0].m_nItemStyle;
    int nKey2Style = m_ListBoxKey[1].m_nItemStyle;

    m_ListBoxKey[0].RegisterCallback(6, this, OnKeyCfgCancel);
    m_ListBoxKey[0].RegisterCallback(0x21, this, OnKeyCfgSelect);
    m_ListBoxKey[1].RegisterCallback(6, this, OnKeyCfgCancel);
    m_ListBoxKey[1].RegisterCallback(0x21, this, OnKeyCfgSelect);
    m_ListBoxAction.RegisterCallback(6, this, OnKeyCfgCancel);
    m_ListBoxAction.RegisterCallback(0x21, this, OnKeyCfgSelect);
    m_ListBoxKey[0].RegisterCallback(0x22, this, OnKeyCfgSelect);
    m_ListBoxKey[1].RegisterCallback(0x22, this, OnKeyCfgSelect);
    m_ListBoxAction.RegisterCallback(0x22, this, OnKeyCfgSelect);
    m_ListBoxAction.RegisterCallback(0x2b, this, OnKeyCfgSelect);
    m_ListBoxAction.RegisterCallback(0x2c, this, OnKeyCfgSelect);
    m_ListBoxAction.RegisterCallback(0x19, this, OnKeyCfgSelect);
    m_ListBoxAction.RegisterCallback(0x0d, this, OnKeyCfgSelect);

    RegisterCallback(0x2e, this, OnKeyCfgEvent2E);
    RegisterCallback(0x2f, this, OnKeyCfgEvent2F);

    unsigned int nPadding = (int)((float)m_ListBoxKey[0].m_nItemPadding * g_fUiScale + 0.5f);
    m_nNumActions = 0x23;

    arrAction.SetSize(0x23);
    arrKey1.SetSize(0x23);
    arrKey2.SetSize(0x23);

    for (unsigned int i = 0; i <= 0x22; i++) {
        CGuiActionLabel* pActionLbl = new CGuiActionLabel();
        pActionLbl->InitStyle(&actionRect, nActionStyle);

        char szActionName[128];
        m_KeyMap.GetActionName(i, szActionName);
        pActionLbl->m_Text.SetText(szActionName);

        actionRect.h = (int)(g_fUiScale * 15.0f + 0.5f);
        pActionLbl->SetRect(&actionRect);
        arrAction[i] = pActionLbl;

        CGuiButton* pKey1Btn = new CGuiButton();
        pKey1Btn->InitStyle(&key1Rect, nKey1Style);
        pKey1Btn->SetEnabled(0);

        char szKeyName[80];
        m_KeyMap.GetKeyName(i, 1, szKeyName);
        pKey1Btn->m_Text.SetText(szKeyName);

        key1Rect.h = actionRect.h - nPadding;
        pKey1Btn->SetRect(&key1Rect);
        arrKey1[i] = pKey1Btn;

        CGuiButton* pKey2Btn = new CGuiButton();
        pKey2Btn->InitStyle(&key2Rect, nKey2Style);
        pKey2Btn->SetEnabled(0);

        m_KeyMap.GetKeyName(i, 2, szKeyName);
        pKey2Btn->m_Text.SetText(szKeyName);

        key2Rect.h = actionRect.h - nPadding;
        pKey2Btn->SetRect(&key2Rect);
        arrKey2[i] = pKey2Btn;

        pKey1Btn->RegisterCallback(0x29, this, OnKeyCfgBindKey);
        pKey2Btn->RegisterCallback(0x29, this, OnKeyCfgBindKey);
    }

    FinalizeLayout();

    CTlkString sDirections;
    g_pExoBase->m_pTlkTable->GetSimpleString(0x1fe5c, &sDirections, 0, 1);
    m_LabelDirections.m_Text.SetText(sDirections.CStr());

    RegisterCallback(5, this, OnKeyCfgBindKey);
    RegisterCallback(6, this, OnKeyCfgBack);
    RegisterCallback(0x19, this, OnKeyCfgEvent19);
    RegisterCallback(0x0d, this, OnKeyCfgEvent0D);
    RegisterCallback(0x12, this, OnKeyCfgEvent12);
    RegisterCallback(0x16, this, OnKeyCfgEvent12);

    m_ListBoxAction.SetItems(&arrAction, 1, 0, 0, 1);
    m_ListBoxKey[0].SetItems(&arrKey1, 1, 0, 0, 1);
    m_ListBoxKey[1].SetItems(&arrKey2, 1, 0, 0, 1);

    m_ListBoxAction.ClearHighlightFlag();
    m_ListBoxAction.SetSelectedIndex(-1, 0);
    m_ListBoxKey[0].ClearHighlightFlag();
    m_ListBoxKey[0].SetSelectedIndex(-1, 0);
    m_ListBoxKey[1].ClearHighlightFlag();
    m_ListBoxKey[1].SetSelectedIndex(-1, 0);

    m_nState34b4 = 0;
    m_bFlag676c = 1;
    m_nState6778 = 0;
    m_nActiveList = 0;
    m_ListBoxKey[0].SetSelectedIndex(0, 0);

    SelectListBox(&m_ListBoxKey[m_nActiveList], 1);
    RefreshPanel();
}
