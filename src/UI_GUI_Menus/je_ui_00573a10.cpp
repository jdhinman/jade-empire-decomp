// Function: je_ui_00573a10
// Address:  0x00573a10 (2524 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:04:12.689Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573a10
/*
 * Notes:
 * CGuiPanelOptionsController::CGuiPanelOptionsController(CGuiManager* pGuiMgr) (VA 0x00573a10, 2,524 bytes) constructs and initializes the Controller Options UI panel, loading its layout ("lti_opt_cont"), binding all child controls and event handlers, populating the five controller-option label and toggle-value rows from the talk table, and triggering the background panel fade-in.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiPanelOptionsController*, derived from CGuiPanel 0xd4 B): m_TitleLabel (+0x0d4, 0x1f0 B), m_ListBoxToggle (+0x2c4, 0x54c B; m_Rect/+0x4e0, m_nMargin/+0x518, m_nProtoId/+0x524), m_ListBoxLabels (+0x810, 0x54c B), m_LabelDesc (+0xd5c), m_LabelUnused (+0xf4c), m_ArrowRight (+0x113c), m_ArrowLeft (+0x132c), m_ButtonCancel/Accept/Default/KBMS/Cont (+0x151c..+0x202c, 0x2c4 B each), m_InputListener (+0x22f0, 4 B), and m_SavedOptions (+0x22f4, 0x32a0 B copied from g_pClientApp->m_Options at +0x604).
 * - pGuiMgr: GUI manager forwarded to CGuiPanel base constructor and queried for panel 0x6a fade controller (+0x80).
 * 
 * Algorithm & Codegen:
 * Constructs all 14 member subobjects, snapshots current game options into m_SavedOptions, loads layout "lti_opt_cont", registers 7 panel-level callbacks and binds 11 named controls (TitleLabel, ListBoxToggle, ListBoxLabels, LabelDesc, ArrowLeft/Right with flag bits updated at +0x38, and Cancel/Accept/Default/Cont/KBMS buttons). Allocates two 5-element CExoArrayList buffers and loops over the 5-entry g_aControllerOptions table (0x703448, stride 0x10), creating CGuiListButton (0x2b4 B) label entries populated via CTlkTable::GetString into 16-byte CTlkString and CGuiControl (0x1f0 B) value entries formatted via FormatOptionValue into a 128-byte stack buffer. Attaches both arrays via SetItems, selects row 0, focuses ListBoxLabels, and starts panel 0x6a fade (0.0f -> 1.0f, step 0.05f, duration 0.5f). MSVC 7.1 (/O2 /GS /EHsc) emits an 8-byte aligned 0x108-byte frame with /GS cookie, 34 SEH unwind states (0x00..0x21), and exact CGuiRect::GetBottom() arithmetic across all 650 instructions.
 */

#include <string.h>

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    ~CExoString();
    char* CStr() const;
};

struct CTlkString : public CExoString
{
    int m_nExtra;
};

struct CResRef
{
    union
    {
        char m_sResRef[16];
        __int64 m_nAlign[2];
    };

    CResRef(const char* pStr);
};

struct CExoDebug
{
    void LogError(int nLine, const char* pFile, const char* pMessage);
};

struct CTlkTable
{
    int m_pad00[3];
    unsigned char m_bUseAlt; // +0x0c
    unsigned char m_pad0d[3];

    void GetStringInternal(unsigned int nStrRef, CExoString* pOutStr, int nArg2, int nArg3);
    void GetString(unsigned int nStrRef, CExoString* pOutStr, int nArg2, int nArg3)
    {
        m_bUseAlt = 0;
        GetStringInternal(nStrRef, pOutStr, nArg2, nArg3);
    }
};

struct CExoBase
{
    int m_pad00[2];
    CExoDebug* m_pDebug;     // +0x08
    int m_pad0c;
    CTlkTable* m_pTlkTable;  // +0x10
};

extern CExoBase* g_pExoBase;

struct CGameOptions
{
    int m_nData[0xca8]; // 0x32a0 bytes

    CGameOptions();
    ~CGameOptions();
};

struct CClientApp
{
    int m_pad00[385];        // 0x604 / 4 = 385
    CGameOptions m_Options;  // +0x604
};

extern CClientApp* g_pClientApp;

struct CGuiRect
{
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;

    int GetBottom() const { return m_nY + m_nHeight; }
    CGuiRect()
    {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nY = 0;
        m_nX = 0;
    }
};

template <typename T>
struct CExoArrayList
{
    int m_nCount;
    int m_nAlloc;
    T* m_pData;

    CExoArrayList() : m_nCount(0), m_nAlloc(0), m_pData(0) {}

    ~CExoArrayList()
    {
        if (m_pData != 0)
        {
            delete[] m_pData;
        }
    }

    void SetSize(int nSize);

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nCount)
        {
            g_pExoBase->m_pDebug->LogError(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CGuiText
{
    int m_pad00[12];
    unsigned int m_nAlign; // +0x30

    void SetText(const CExoString& sText);
    void SetAlignment(unsigned int nAlign);
};

class CGuiPanelOptionsController;
typedef void (*GuiEventCallback)(void*, void*);

struct CGuiControl
{
    int m_pad04[13];           // vptr (+0x00) + 13 ints -> +0x38
    unsigned int m_nFlags;     // +0x38
    int m_pad3c[95];           // +0x3c..+0x1b8
    CGuiText m_Text;           // +0x1b8..+0x1ec
    int m_pad1ec;              // total 0x1f0 bytes

    virtual void VStub00();
    virtual void SetExtent(CGuiRect* pRect); // +0x04
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void InitFromProto(CGuiRect* pRect, int nProtoId); // +0x6c (27 * 4 = 0x6c)
    virtual void VStub28();
    virtual void InitListItem(CGuiRect* pRect, int nProtoId);  // +0x74 (29 * 4 = 0x74)

    CGuiControl();
    ~CGuiControl();
    void RegisterEvent(int nEvent, CGuiPanelOptionsController* pTarget, GuiEventCallback fnCallback);
    void SetText(const char* pStr) { m_Text.SetText(pStr); }
    void SetAlignLeft() { unsigned int nAlign = (m_Text.m_nAlign & 7) | 0x10; m_Text.SetAlignment(nAlign); }
};

struct CGuiHighlight
{
    int m_pad00[49]; // 0xc4 bytes

    CGuiHighlight();
    ~CGuiHighlight();
};

struct CGuiListButton : public CGuiControl
{
    CGuiHighlight m_Highlight; // +0x1f0 (total 0x2b4 bytes)

    CGuiListButton() {}
};

struct CGuiButton
{
    int m_pad00[177]; // 0x2c4 bytes

    CGuiButton();
    ~CGuiButton();
    void RegisterEvent(int nEvent, CGuiPanelOptionsController* pTarget, GuiEventCallback fnCallback);
};

struct CGuiListBox
{
    int m_pad00[312];         // 0x4e0 / 4 = 312
    CGuiRect m_Rect;          // +0x4e0
    int m_pad4f0[10];         // +0x4f0..+0x518
    unsigned char m_nMargin;  // +0x518
    unsigned char m_pad519[3];
    int m_pad51c[2];          // +0x51c..+0x524
    int m_nProtoId;           // +0x524
    int m_pad528[9];          // total 0x54c bytes

    CGuiListBox();
    ~CGuiListBox();
    void SetItems(void* pArray, int nArg1, int nArg2, int nArg3, int nArg4);
    void SelectItem(int nIndex, int nFlag);
};

struct CInputListener
{
    void* m_vptr; // 0x04 bytes

    CInputListener();
    ~CInputListener();
};

struct CGuiFade
{
    void Start(float fStart, float fEnd, float fStep, float fDuration, int nArg4, int nArg5);
};

struct CGuiPanelBase
{
    int m_pad00[32];  // 0x80 bytes
    CGuiFade m_Fade;  // +0x80
    void StartFade(float a, float b, float c, float d, int e, int f) { m_Fade.Start(a, b, c, d, e, f); }
};

struct CGuiManager
{
    CGuiPanelBase* GetPanel(int nPanelId);
};

struct CGuiPanel
{
    int m_pad04[52]; // vptr (+0x00) + 52 ints = 0xd4 bytes

    virtual ~CGuiPanel();
    CGuiPanel(CGuiManager* pGuiMgr);
    void LoadLayout(const CResRef& resRef);
    void RegisterEvent(int nEvent, CGuiPanelOptionsController* pTarget, GuiEventCallback fnCallback);
    void BindControl(void* pControl, const CExoString& sName, int bFlag);
    void SetFocusControl(void* pControl, int nFlag);
    void UpdateLayout();
};

struct ControllerOptionEntry
{
    unsigned int m_nStrRef;
    int m_nPad04;
    int m_nPad08;
    int m_nPad0c;
};

extern ControllerOptionEntry g_aControllerOptions[5];

extern void OnCancelEvent(void*, void*);
extern void OnEvent19(void*, void*);
extern void OnEvent0D(void*, void*);
extern void OnArrowLeftEvent(void*, void*);
extern void OnArrowRightEvent(void*, void*);
extern void OnControlHighlight(void*, void*);
extern void OnAcceptEvent(void*, void*);
extern void OnDefaultEvent(void*, void*);
extern void OnControllerEvent(void*, void*);
extern void OnKeyboardMouseEvent(void*, void*);

class CGuiPanelOptionsController : public CGuiPanel
{
public:
    CGuiControl m_TitleLabel;       // +0x0d4
    CGuiListBox m_ListBoxToggle;    // +0x2c4
    CGuiListBox m_ListBoxLabels;    // +0x810
    CGuiControl m_LabelDesc;        // +0xd5c
    CGuiControl m_LabelUnused;      // +0xf4c
    CGuiControl m_ArrowRight;       // +0x113c
    CGuiControl m_ArrowLeft;        // +0x132c
    CGuiButton m_ButtonCancel;      // +0x151c
    CGuiButton m_ButtonAccept;      // +0x17e0
    CGuiButton m_ButtonDefault;     // +0x1aa4
    CGuiButton m_ButtonKBMS;        // +0x1d68
    CGuiButton m_ButtonCont;        // +0x202c
    CInputListener m_InputListener; // +0x22f0
    CGameOptions m_SavedOptions;    // +0x22f4

    void FormatOptionValue(int nIndex, char* pOutBuf);
    CGuiPanelOptionsController(CGuiManager* pGuiMgr);
};

CGuiPanelOptionsController::CGuiPanelOptionsController(CGuiManager* pGuiMgr)
    : CGuiPanel(pGuiMgr)
{
    CGuiRect rectToggle;
    CGuiRect rectLabel;

    m_SavedOptions = g_pClientApp->m_Options;

    CExoArrayList<CGuiControl*> aToggleControls;
    CExoArrayList<CGuiListButton*> aLabelControls;

    LoadLayout("lti_opt_cont");

    RegisterEvent(6, this, &OnCancelEvent);
    RegisterEvent(7, this, &OnCancelEvent);
    RegisterEvent(0x25, this, &OnCancelEvent);
    RegisterEvent(0x19, this, &OnEvent19);
    RegisterEvent(0xd, this, &OnEvent0D);
    RegisterEvent(0x12, this, &OnArrowLeftEvent);
    RegisterEvent(0x16, this, &OnArrowRightEvent);

    BindControl(&m_TitleLabel, "TitleLabel", 1);
    BindControl(&m_ListBoxToggle, "ListBoxToggle", 1);
    BindControl(&m_ListBoxLabels, "ListBoxLabels", 1);
    BindControl(&m_LabelDesc, "LabelDesc", 1);
    CGuiControl* pArrowLeft = &m_ArrowLeft;
    BindControl(pArrowLeft, "ArrowLeft", 1);
    pArrowLeft->m_nFlags = (pArrowLeft->m_nFlags & ~4) | 8;
    pArrowLeft->RegisterEvent(0x29, this, &OnArrowLeftEvent);
    pArrowLeft->m_nFlags &= ~2;

    CGuiControl* pArrowRight = &m_ArrowRight;
    BindControl(pArrowRight, "ArrowRight", 1);
    pArrowRight->m_nFlags = (pArrowRight->m_nFlags & ~4) | 8;
    pArrowRight->RegisterEvent(0x29, this, &OnArrowRightEvent);
    pArrowRight->m_nFlags &= ~2;

    BindControl(&m_ButtonCancel, "ButtonCancel", 1);
    m_ButtonCancel.RegisterEvent(0x29, this, &OnCancelEvent);
    m_ButtonCancel.RegisterEvent(5, this, &OnCancelEvent);
    m_ButtonCancel.RegisterEvent(0x1d, this, &OnControlHighlight);

    BindControl(&m_ButtonAccept, "ButtonAccept", 1);
    m_ButtonAccept.RegisterEvent(0x29, this, &OnAcceptEvent);
    m_ButtonAccept.RegisterEvent(5, this, &OnAcceptEvent);
    m_ButtonAccept.RegisterEvent(0x1d, this, &OnControlHighlight);

    BindControl(&m_ButtonDefault, "ButtonDefault", 1);
    m_ButtonDefault.RegisterEvent(0x29, this, &OnDefaultEvent);
    m_ButtonDefault.RegisterEvent(5, this, &OnDefaultEvent);
    m_ButtonDefault.RegisterEvent(0x1d, this, &OnControlHighlight);

    BindControl(&m_ButtonCont, "ButtonCont", 1);
    m_ButtonCont.RegisterEvent(0x29, this, &OnControllerEvent);
    m_ButtonCont.RegisterEvent(5, this, &OnControllerEvent);
    m_ButtonCont.RegisterEvent(0x1d, this, &OnControlHighlight);

    BindControl(&m_ButtonKBMS, "ButtonKBMS", 1);
    m_ButtonKBMS.RegisterEvent(0x29, this, &OnKeyboardMouseEvent);
    m_ButtonKBMS.RegisterEvent(5, this, &OnKeyboardMouseEvent);
    m_ButtonKBMS.RegisterEvent(0x1d, this, &OnControlHighlight);

    SetFocusControl(&m_ListBoxLabels, 0);

    rectLabel = m_ListBoxLabels.m_Rect;
    int nLabelProto = m_ListBoxLabels.m_nProtoId;

    rectToggle = m_ListBoxToggle.m_Rect;
    int nToggleProto = m_ListBoxToggle.m_nProtoId;
    int nMargin = m_ListBoxToggle.m_nMargin;

    aLabelControls.SetSize(5);
    aToggleControls.SetSize(5);

    for (unsigned int i = 0; i < 5; ++i)
    {
        CGuiListButton* pLabelItem = new CGuiListButton();
        pLabelItem->InitListItem(&rectLabel, nLabelProto);

        CTlkString sTlkText;
        g_pExoBase->m_pTlkTable->GetString(g_aControllerOptions[i].m_nStrRef, &sTlkText, 0, 1);

        pLabelItem->SetText(sTlkText.CStr());
        rectLabel.m_nHeight = 25;
        pLabelItem->SetExtent(&rectLabel);
        pLabelItem->RegisterEvent(0x1d, this, &OnControlHighlight);
        pLabelItem->SetAlignLeft();
        aLabelControls[i] = pLabelItem;

        if (i < (unsigned int)aToggleControls.m_nCount)
        {
            CGuiControl* pToggleItem = new CGuiControl();
            pToggleItem->InitFromProto(&rectToggle, nToggleProto);

            char szBuf[128];
            memset(szBuf, 0, 128);
            FormatOptionValue(i, szBuf);

            pToggleItem->SetText(szBuf);
            rectToggle.m_nHeight = rectLabel.m_nHeight - nMargin;
            pToggleItem->SetExtent(&rectToggle);
            pToggleItem->m_nFlags = (pToggleItem->m_nFlags & ~0x24) | 0x10;
            pToggleItem->RegisterEvent(0x1d, this, &OnControlHighlight);
            aToggleControls[i] = pToggleItem;
        }
    }

    UpdateLayout();
    m_ListBoxLabels.SetItems(&aLabelControls, 1, 0, 0, 1);
    m_ListBoxToggle.SetItems(&aToggleControls, 1, 0, 0, 1);

    rectLabel.m_nX = rectToggle.m_nX;
    rectLabel.m_nY = rectToggle.GetBottom() + nMargin + 30;
    rectLabel.m_nWidth = rectToggle.m_nWidth;

    m_ListBoxLabels.SelectItem(0, 0);
    SetFocusControl(&m_ListBoxLabels, 0);

    pGuiMgr->GetPanel(0x6a)->StartFade(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);
}
