// Function: je_ui_00546c80
// Address:  0x00546c80 (3317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:49:31.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00546c80
/*
 * Notes:
 * CGuiControllerConfigPanel::CGuiControllerConfigPanel(CGuiManager* pGuiMan) constructs the gamepad / controller button-binding configuration UI panel (layout "lti_cont_cfg").
 * 
 * Class layout and key offsets:
 * - Inherits from CGuiPanel (0xd4 bytes), followed by two CGuiListBox controls: m_ListBoxAction (+0x00d4, 0x54c B) and m_ListBoxBound (+0x0620, 0x54c B).
 * - Embeds 8 CGuiLabel controls (+0x0b6c..+0x18fc, 0x1f0 B each), 6 CGuiButton controls (+0x1aec..+0x28c0, 0x2c4 B each), m_LabelDirections (+0x2b84), m_nNumActions (+0x2d74 = 16 / 0x10), m_nState2d78 (+0x2d78), a working copy of CKeyMappingTable m_KeyMap (+0x2d80, 0x32a0 bytes copied via rep movsd from g_pAppManager->m_KeyMap at +0x604, including m_bHasController at +0x2f4c = m_KeyMap + 0x1cc), cached m_bHasController (+0x6028), m_bFlag602c (+0x602c = 1), m_Timer6030 (+0x6030), m_Sound6034 (+0x6034), and m_nState6038 (+0x6038).
 * 
 * Algorithm and behavior:
 * 1. Loads "lti_cont_cfg" via LoadLayout and binds ListBoxAction, ListBoxBound, LabelBG/Action/Bound/Title/Directions, and ButtonAccept/Cancel/Default with event callbacks (events 5, 6, 0x21, 0x29).
 * 2. Captures item CGuiRect prototypes and style IDs from both list boxes, wires cross-list callbacks (events 6, 0x21, 0x22, 0x2b, 0x2c, 0x19, 0x0d, 0x2e, 0x2f), computes scaled padding via unsigned int nPadding = (int)((float)m_ListBoxBound.m_nItemPadding * g_fUiScale + 0.5f), and sizes arrAction and arrBound to 16 elements.
 * 3. Iterates i = 0..19 (0x13), skipping indices 6..9 (remapping indices 10..19 down by 4 into array slots 6..15). For each entry, allocates a CGuiActionLabel (0x2b4 B) and disabled CGuiButton (0x2c4 B), sets action text (StrRef 0x1fe86 for index 0x13, otherwise looked up via CKeyMappingTable), sets bound text (formatting composite button chord via _stricmp against "-" and sprintf with StrRef 0x1fe82 for index 0x12 when g_bGamepadAlternateFormat is clear, StrRef 0x1fe87 for index 0x13, or StrRef 0x1fe62 when no controller is attached), scales row height to (int)(g_fUiScale * 15.0f + 0.5f), and registers event 0x29 rebind callbacks when a controller is present and i != 0x13.
 * 4. Calls FinalizeLayout(), populates m_LabelDirections (StrRef 0x1fe5c with controller, StrRef 0x1fc48 without), attaches both CExoArray lists, clears highlight bit 0x4 via inline ClearHighlightFlag, selects row 0 of m_ListBoxBound, sets focus, and calls SelectListBox and RefreshPanel.
 * 
 * Compiler and modding notes:
 * - Built with /GS (128-byte szBuf for sprintf) and 42-state C++ EH unwind table. Modders exposing the skipped action slots 6..9 (e.g., extra gamepad bindings) must remove the i in [6..9] skip/shift logic and increase m_nNumActions from 0x10 to 0x14.
 */

#include <stdio.h>
#include <string.h>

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
extern unsigned char g_bGamepadAlternateFormat;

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
    void SetStrRef(unsigned int nStrRef);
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
    int m_aDataHead[0x73];     // 0x000..0x1cb
    int m_bHasController;      // 0x1cc
    int m_aDataTail[0xc34];    // 0x1d0..0x329f (total 0xca8 ints = 0x32a0 bytes)

    CKeyMappingTable();
    ~CKeyMappingTable();
    const char* GetControllerButtonName(int nAction);
    const char* GetControllerActionName(int nAction);
    unsigned int GetControllerStrRef(const char* szName);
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
    void SetFocusControl(void* pControl, int bArg);
};

extern void OnContCfgCancel();   // 0x544060
extern void OnContCfgAccept();   // 0x5457d0
extern void OnContCfgSelect();   // 0x5455b0
extern void OnContCfgDefault();  // 0x545930
extern void OnContCfgEvent2E();  // 0x544d10
extern void OnContCfgEvent2F();  // 0x544e20
extern void OnContCfgBind();     // 0x546300
extern void OnContCfgBack();     // 0x5462b0
extern void OnContCfgEvent19();  // 0x545180
extern void OnContCfgEvent0D();  // 0x5453a0
extern void OnContCfgEvent12();  // 0x543de0
extern void OnContCfgEvent16();  // 0x543f10

struct CGuiControllerConfigPanel : public CGuiPanel {
    CGuiListBox m_ListBoxAction;   // 0x00d4
    CGuiListBox m_ListBoxBound;    // 0x0620
    CGuiLabel m_LabelUnk1;         // 0x0b6c
    CGuiLabel m_LabelUnk2;         // 0x0d5c
    CGuiLabel m_LabelUnk3;         // 0x0f4c
    CGuiLabel m_LabelUnk4;         // 0x113c
    CGuiLabel m_LabelTitle;        // 0x132c
    CGuiLabel m_LabelBG;           // 0x151c
    CGuiLabel m_LabelAction;       // 0x170c
    CGuiLabel m_LabelBound;        // 0x18fc
    CGuiButton m_ButtonAccept;     // 0x1aec
    CGuiButton m_ButtonCancel;     // 0x1db0
    CGuiButton m_ButtonDefault;    // 0x2074
    CGuiButton m_ButtonUnk1;       // 0x2338
    CGuiButton m_ButtonUnk2;       // 0x25fc
    CGuiButton m_ButtonUnk3;       // 0x28c0
    CGuiLabel m_LabelDirections;   // 0x2b84
    int m_nNumActions;             // 0x2d74
    int m_nState2d78;              // 0x2d78
    int m_nPad2d7c;                // 0x2d7c
    CKeyMappingTable m_KeyMap;     // 0x2d80 (0x32a0 bytes -> 0x6020)
    int m_pad6020[2];              // 0x6020..0x6027
    int m_bHasController;          // 0x6028
    int m_bFlag602c;               // 0x602c
    CTimerMember m_Timer6030;      // 0x6030
    CSoundRef m_Sound6034;         // 0x6034
    int m_nState6038;              // 0x6038

    void SelectListBox(CGuiListBox* pList, int bFocus); // 0x5455b0
    void RefreshPanel();                                // 0x5436c0

    CGuiControllerConfigPanel(CGuiManager* pGuiMan);
};

CGuiControllerConfigPanel::CGuiControllerConfigPanel(CGuiManager* pGuiMan)
    : CGuiPanel(pGuiMan),
      m_bFlag602c(1),
      m_Timer6030(0)
{
    m_KeyMap = g_pAppManager->m_KeyMap;
    m_bHasController = m_KeyMap.m_bHasController;

    CGuiRect actionRect;
    CGuiRect boundRect;
    CExoArray<CGuiControl*> arrBound;
    CExoArray<CGuiControl*> arrAction;

    LoadLayout("lti_cont_cfg");

    BindControl(&m_ListBoxAction, "ListBoxAction", 1);
    BindControl(&m_ListBoxBound, "ListBoxBound", 1);
    BindControl(&m_LabelBG, "LabelBG", 1);
    BindControl(&m_LabelAction, "LabelAction", 1);
    BindControl(&m_LabelBound, "LabelBound", 1);
    BindControl(&m_LabelTitle, "LabelTitle", 1);
    BindControl(&m_LabelDirections, "LabelDirections", 1);

    BindControl(&m_ButtonAccept, "ButtonAccept", 1);
    m_ButtonAccept.RegisterCallback(6, this, OnContCfgCancel);
    m_ButtonAccept.RegisterCallback(5, this, OnContCfgAccept);
    m_ButtonAccept.RegisterCallback(0x21, this, OnContCfgSelect);
    m_ButtonAccept.RegisterCallback(0x29, this, OnContCfgAccept);

    BindControl(&m_ButtonCancel, "ButtonCancel", 1);
    m_ButtonCancel.RegisterCallback(6, this, OnContCfgCancel);
    m_ButtonCancel.RegisterCallback(5, this, OnContCfgCancel);
    m_ButtonCancel.RegisterCallback(0x21, this, OnContCfgSelect);
    m_ButtonCancel.RegisterCallback(0x29, this, OnContCfgCancel);

    BindControl(&m_ButtonDefault, "ButtonDefault", 1);
    m_ButtonDefault.RegisterCallback(6, this, OnContCfgCancel);
    m_ButtonDefault.RegisterCallback(5, this, OnContCfgDefault);
    m_ButtonDefault.RegisterCallback(0x21, this, OnContCfgSelect);
    m_ButtonDefault.RegisterCallback(0x29, this, OnContCfgDefault);

    actionRect = m_ListBoxAction.m_ItemRect;
    boundRect = m_ListBoxBound.m_ItemRect;

    int nActionStyle = m_ListBoxAction.m_nItemStyle;
    int nBoundStyle = m_ListBoxBound.m_nItemStyle;

    m_ListBoxBound.RegisterCallback(6, this, OnContCfgCancel);
    m_ListBoxAction.RegisterCallback(6, this, OnContCfgCancel);
    m_ListBoxBound.RegisterCallback(0x21, this, OnContCfgSelect);
    m_ListBoxAction.RegisterCallback(0x21, this, OnContCfgSelect);
    m_ListBoxBound.RegisterCallback(0x22, this, OnContCfgSelect);
    m_ListBoxAction.RegisterCallback(0x22, this, OnContCfgSelect);
    m_ListBoxAction.RegisterCallback(0x2b, this, OnContCfgSelect);
    m_ListBoxAction.RegisterCallback(0x2c, this, OnContCfgSelect);
    m_ListBoxAction.RegisterCallback(0x19, this, OnContCfgSelect);
    m_ListBoxAction.RegisterCallback(0x0d, this, OnContCfgSelect);

    RegisterCallback(0x2e, this, OnContCfgEvent2E);
    RegisterCallback(0x2f, this, OnContCfgEvent2F);

    unsigned int nPadding = (int)((float)m_ListBoxBound.m_nItemPadding * g_fUiScale + 0.5f);
    m_nNumActions = 0x10;

    arrAction.SetSize(0x10);
    arrBound.SetSize(0x10);

    for (unsigned int i = 0; i <= 0x13; i++) {
        CGuiActionLabel* pActionLbl = new CGuiActionLabel();
        pActionLbl->InitStyle(&actionRect, nActionStyle);

        if (i == 0x13) {
            pActionLbl->m_Text.SetStrRef(0x1fe86);
        } else {
            pActionLbl->m_Text.SetStrRef(m_KeyMap.GetControllerStrRef(m_KeyMap.GetControllerActionName(i)));
        }

        actionRect.h = (int)(g_fUiScale * 15.0f + 0.5f);
        pActionLbl->SetRect(&actionRect);

        if (i >= 6 && i <= 9) {
            continue;
        }
        if (i > 9) {
            i -= 4;
        }
        arrAction[i] = pActionLbl;
        if (i >= 6) {
            i += 4;
        }

        CGuiButton* pBoundBtn = new CGuiButton();
        pBoundBtn->InitStyle(&boundRect, nBoundStyle);
        pBoundBtn->SetEnabled(0);

        if (m_KeyMap.m_bHasController) {
            if (i == 0x12) {
                char szBuf[128];
                memset(szBuf, 0, sizeof(szBuf));
                if (_stricmp(m_KeyMap.GetControllerButtonName(0x10), "-") != 0 &&
                    _stricmp(m_KeyMap.GetControllerButtonName(0x11), "-") != 0 &&
                    !g_bGamepadAlternateFormat) {
                    CTlkString sFmt;
                    g_pExoBase->m_pTlkTable->GetSimpleString(0x1fe82, &sFmt, 0, 1);
                    sprintf(szBuf, sFmt.CStr(),
                            m_KeyMap.GetControllerButtonName(0x12),
                            m_KeyMap.GetControllerButtonName(0x11),
                            m_KeyMap.GetControllerButtonName(0x10));
                } else {
                    strcpy(szBuf, m_KeyMap.GetControllerButtonName(0x12));
                }
                pBoundBtn->m_Text.SetText(szBuf);
            } else if (i == 0x13) {
                pBoundBtn->m_Text.SetStrRef(0x1fe87);
            } else {
                pBoundBtn->m_Text.SetStrRef(m_KeyMap.GetControllerStrRef(m_KeyMap.GetControllerButtonName(i)));
            }
        } else {
            CTlkString sUnbound;
            g_pExoBase->m_pTlkTable->GetSimpleString(0x1fe62, &sUnbound, 0, 1);
            pBoundBtn->m_Text.SetText(sUnbound.CStr());
        }

        boundRect.h = actionRect.h - nPadding;
        pBoundBtn->SetRect(&boundRect);

        if (i >= 6 && i <= 9) {
            continue;
        }
        if (i > 9) {
            i -= 4;
        }
        arrBound[i] = pBoundBtn;
        if (i >= 6) {
            i += 4;
        }

        if (i != 0x13 && m_bHasController) {
            pBoundBtn->RegisterCallback(0x29, this, OnContCfgBind);
        }
    }

    FinalizeLayout();

    if (m_bHasController) {
        CTlkString sDirections;
        g_pExoBase->m_pTlkTable->GetSimpleString(0x1fe5c, &sDirections, 0, 1);
        m_LabelDirections.m_Text.SetText(sDirections.CStr());
    } else {
        m_LabelDirections.m_Text.SetStrRef(0x1fc48);
    }

    RegisterCallback(5, this, OnContCfgBind);
    RegisterCallback(6, this, OnContCfgBack);
    RegisterCallback(0x19, this, OnContCfgEvent19);
    RegisterCallback(0x0d, this, OnContCfgEvent0D);
    RegisterCallback(0x12, this, OnContCfgEvent12);
    RegisterCallback(0x16, this, OnContCfgEvent16);

    m_ListBoxAction.SetItems(&arrAction, 1, 0, 0, 1);
    m_ListBoxBound.SetItems(&arrBound, 1, 0, 0, 1);

    m_ListBoxAction.ClearHighlightFlag();
    m_ListBoxAction.SetSelectedIndex(-1, 0);
    m_ListBoxBound.ClearHighlightFlag();
    m_ListBoxBound.SetSelectedIndex(-1, 0);

    m_nState2d78 = 0;
    m_bFlag602c = 1;
    m_nState6038 = 0;
    m_ListBoxBound.SetSelectedIndex(0, 0);

    SetFocusControl(&m_ListBoxBound, 0);
    SelectListBox(&m_ListBoxBound, 1);
    RefreshPanel();
}
