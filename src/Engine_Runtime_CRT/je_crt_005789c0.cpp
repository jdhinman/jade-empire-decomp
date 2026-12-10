// Function: je_crt_005789c0
// Address:  0x005789c0 (2457 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:33:18.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005789c0
/*
 * Notes:
 * CGuiOptionsControllerPanel::CGuiOptionsControllerPanel(CGuiPanel* pParent) constructs the Jade Empire controller/gamepad options menu panel loaded from the GUI layout resource "opt_controller".
 * 
 * Class layout and subsystem interactions:
 * - Inherits from CGuiPanel (size 0xd4, GUI manager pointer at +0x28).
 * - Embeds CGuiListBox m_listBoxModes (+0x00d4, size 0x54c, prototype item at panel +0x5f8), five header/status CGuiLabel widgets (+0x0620..+0x0fcf, size 0x1f0 each; mode label text subobject at +0xf98), ten CGuiActionButton controls (+0x0fd0, size 0x2c4 each) and ten matching button image CGuiLabel controls (+0x2b78), CControllerState (+0x3ed8, size 0x54), two button-mapping tables (10 entries at +0x3f2c and 8 entries at +0x3fa4, each 12 bytes initialized to {-1, 0xc1, -1}), eight diagram labels (+0x4004..+0x4f83), CControllerManager* (+0x4f84), selected mode group (+0x4f88), active action index (+0x4f8c), CControllerInputHelper (+0x4f90), and a dynamically allocated CGuiControllerWidget* (+0x4f94, size 0x2c4).
 * 
 * Algorithm and side effects:
 * 1. Queries g_pClientApp->GetControllerMgr() and updates the controller manager's device type from the active input port via m_inputMgr.GetDeviceType(m_nActivePort).
 * 2. Loads "opt_controller", registers five panel-level event callbacks (events 0xb, 6, 7, 0x14, 0x18), and binds all 14 static labels/listboxes plus the 10 indexed "ActionButton%d" and "ButtonImage%d" controls (registering focus/activation events 5 and 9 on each action button).
 * 3. Finalizes bound controls, creates CGuiControllerWidget with m_pGuiManager, and registers eight distinct input/navigation callbacks (events 5, 6, 0xb, 0xc, 0x14, 0x18, 0xa, 8).
 * 4. Builds up to two CGuiModeButton entries from g_anModeStrRefs (skipping entries whose string ref != 0xb4 when m_nModeType == 2), initializes each from m_listBoxModes.m_pPrototype's bounding rect, assigns button text and events (5, 9, 0x1d), and appends them to a local CExoArrayList<CGuiModeButton*>.
 * 5. Resets active action and mode group indices to 0, sets mode label text to StrRef 0x3aff, refreshes the panel display, populates and focuses m_listBoxModes, and selects the active preset via m_pControllerMgr->GetMode(m_nSelectedModeGroup).
 * 
 * Codegen notes:
 * - Uses MSVC 7.1 eh_vector_constructor_iterator for both 10-element widget arrays and unrolls the 18 SButtonMapping default initializations.
 * - Inline getters GetControllerMgr() and GetMode() align scratch-register phase across all 107 calls and hoist the controller manager load across the mode-group ternary; reverse-order SGuiRect zero-initialization matches the [esp+0x4c..0x40] stores.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    void Format(const char* szFmt, ...);
};

class CResRef {
public:
    int m_nData[4];
    CResRef(const char* szName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_nReserved[2];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;

    SGuiRect() { m_nBottom = 0; m_nRight = 0; m_nTop = 0; m_nLeft = 0; }
};

class CGuiProtoControl {
public:
    int m_nReserved;
    SGuiRect m_rcBounds; // +0x04..+0x13
};

class CGuiTextSub {
public:
    int m_nReserved[14];
    void SetStrRef(int nStrRef);
};

class CGuiTextPart {
public:
    int m_nReserved[49]; // 0xc4 bytes (0x98..0x15b)
    CGuiTextPart();
    ~CGuiTextPart();
};

class CGuiLabelSub {
public:
    int m_nReserved[23];    // +0x00..+0x5b (0x5c bytes)
    CGuiTextSub m_text;  // +0x5c (+0x15c + 0x5c = +0x1b8!)
    CGuiLabelSub();
    ~CGuiLabelSub();
};

class CGuiControlBase {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void InitFromPrototype(const SGuiRect* pRect, CGuiProtoControl* pProto); // +0x74

    int m_nHeaderPad[13];
    unsigned int m_nFlags; // +0x38
    int m_nControlPad[23];      // total 0x98 bytes

    CGuiControlBase();
    ~CGuiControlBase();
    void RegisterEvent(int nEventId, void* pTarget, void* pCallback);
};

class CGuiTextButton : public CGuiControlBase {
public:
    CGuiTextPart m_baseGraphic;   // +0x98..+0x15b
    CGuiLabelSub m_labelWidget; // +0x15c..+0x1ef (m_text at +0x1b8!)

    CGuiTextButton() {
        m_nFlags = (m_nFlags & ~0x38u) | 0x4u;
    }
};

class CGuiModeButton : public CGuiTextButton {
public:
    CGuiTextPart m_highlightGraphic;  // +0x1f0..+0x2b3 (total 0x2b4 bytes!)

    CGuiModeButton() {}
};

template <typename T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    CExoArrayList() : m_nNum(0), m_nAllocated(0), m_pElements(0) {}
    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nNewSize);

    void Add(T elem) {
        if (m_nNum > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAllocated) {
            int nNewSize = m_nAllocated ? (m_nAllocated * 2) : 16;
            Allocate(nNewSize);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }
};

class CGuiListBox {
public:
    int m_nReserved[329];                  // +0x00..+0x523 (+0xd4 + 0x524 = +0x5f8!)
    CGuiProtoControl* m_pPrototype;     // +0x524 (+0x5f8 in panel!)
    int m_nTailPad[9];                   // total 0x54c bytes (+0xd4..+0x61f)

    CGuiListBox();
    ~CGuiListBox();
    void SetItems(CExoArrayList<CGuiModeButton*>* pItems, int nA, int nB, int nC, int nD);
    void SelectItem(int nIndex, int bNotify);
};

class CGuiLabel {
public:
    int m_nReserved[110];     // +0x00..+0x1b7
    CGuiTextSub m_text;    // +0x1b8..+0x1ef (total 0x1f0 bytes)

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiActionButton {
public:
    int m_nReserved[177]; // 0x2c4 bytes

    CGuiActionButton();
    ~CGuiActionButton();
    void RegisterEvent(int nEventId, void* pTarget, void* pCallback);
};

class CGuiControllerWidget {
public:
    int m_nReserved[177]; // 0x2c4 bytes

    CGuiControllerWidget(void* pParent);
    void RegisterEvent(int nEventId, void* pTarget, void* pCallback);
};

class CControllerState {
public:
    int m_nReserved[21]; // 0x54 bytes (+0x3ed8..+0x3f2b)
    CControllerState();
    ~CControllerState();
};

struct SButtonMapping {
    int m_nActionCode;
    int m_nDefaultKey;
    int m_nMappedKey;

    SButtonMapping() : m_nActionCode(-1), m_nDefaultKey(0xc1), m_nMappedKey(-1) {}
};

class CControllerInputHelper {
public:
    int m_nData; // 4 bytes
    CControllerInputHelper(int nVal);
    ~CControllerInputHelper();
};

class CControllerManager {
public:
    int m_nReserved[7];
    int m_nModeType;  // +0x1c
    int m_nStatePad[88];
    int m_nModeA;     // +0x180
    int m_nModeB;     // +0x184

    void SetDeviceType(int nType);
    int GetMode(int nGroup) { return (nGroup == 1) ? m_nModeA : m_nModeB; }
};

class CInputDeviceManager {
public:
    unsigned char GetDeviceType(int nPort);
};

struct CClientExoAppInternal {
    int m_nReserved[46];
    CControllerManager* m_pControllerMgr; // +0xb8
    int m_nDevicePad[8];                      // +0xbc..+0xdb
    CInputDeviceManager m_inputMgr;       // +0xdc
    unsigned char m_aAppStatePad[0xd563];        // +0xdd..+0xd63f
    int m_nActivePort;                    // +0xd640
    CControllerManager* GetControllerMgr() { return m_pControllerMgr; }
};

extern CClientExoAppInternal* g_pClientApp;
extern int g_anModeStrRefs[2];

extern "C" {
    void OnPanelEventA();
    void OnPanelEventB();
    void OnPanelEventC();
    void OnActionButtonEvent();
    void OnWidgetEvent1();
    void OnWidgetEvent2();
    void OnWidgetEvent3();
    void OnWidgetEvent4();
    void OnWidgetEvent5();
    void OnWidgetEvent6();
    void OnWidgetEvent7();
    void OnWidgetEvent8();
    void OnModeButtonEvent();
    void OnModeButtonFocus();
}

class CGuiPanel {
public:
    virtual void VFunc00();

    int m_nHeaderPad[9];
    void* m_pGuiManager; // +0x28
    int m_nBodyPad[42]; // total 0xd4 bytes

    CGuiPanel(CGuiPanel* pParent);
    ~CGuiPanel();
    void LoadFromResRef(const CResRef& resRef);
    void RegisterEvent(int nEventId, void* pTarget, void* pCallback);
    void BindControl(void* pControl, const CExoString& sName, int bFlag);
    void FinalizeControls();
    void SetFocusedControl(void* pControl, int bFlag);
};

class CGuiOptionsControllerPanel : public CGuiPanel {
public:
    virtual void VFunc00();

    CGuiListBox m_listBoxModes;                // +0x00d4
    CGuiLabel m_lblInfo;                       // +0x0620
    CGuiLabel m_lblTitle;                      // +0x0810
    CGuiLabel m_lblOptionsDesc;                // +0x0a00
    CGuiLabel m_lblImage;                      // +0x0bf0
    CGuiLabel m_lblMode;                       // +0x0de0
    CGuiActionButton m_actionButtons[10];      // +0x0fd0
    CGuiLabel m_buttonImages[10];              // +0x2b78
    CControllerState m_controllerState;        // +0x3ed8
    SButtonMapping m_mappingsA[10];            // +0x3f2c
    SButtonMapping m_mappingsB[8];             // +0x3fa4
    CGuiLabel m_lblButtonA;                    // +0x4004
    CGuiLabel m_lblButtonAText;                // +0x41f4
    CGuiLabel m_lblButtonB;                    // +0x43e4
    CGuiLabel m_lblButtonBText;                // +0x45d4
    CGuiLabel m_lblDPad;                       // +0x47c4
    CGuiLabel m_lblDPadText;                   // +0x49b4
    CGuiLabel m_lblTrig;                       // +0x4ba4
    CGuiLabel m_lblTrigText;                   // +0x4d94
    CControllerManager* m_pControllerMgr;      // +0x4f84
    int m_nSelectedModeGroup;                  // +0x4f88
    int m_nActiveActionIndex;                  // +0x4f8c
    CControllerInputHelper m_inputHelper;                     // +0x4f90
    CGuiControllerWidget* m_pControllerWidget; // +0x4f94

    void RefreshDisplay();
    CGuiOptionsControllerPanel(CGuiPanel* pParent);
};

CGuiOptionsControllerPanel::CGuiOptionsControllerPanel(CGuiPanel* pParent)
    : CGuiPanel(pParent), m_inputHelper(0)
{
    CExoString sControlName;

    m_pControllerMgr = g_pClientApp->GetControllerMgr();
    m_pControllerMgr->SetDeviceType(g_pClientApp->m_inputMgr.GetDeviceType(g_pClientApp->m_nActivePort));

    LoadFromResRef("opt_controller");

    RegisterEvent(0xb, this, (void*)OnPanelEventA);
    RegisterEvent(0x6, this, (void*)OnPanelEventB);
    RegisterEvent(0x7, this, (void*)OnPanelEventB);
    RegisterEvent(0x14, this, (void*)OnPanelEventC);
    RegisterEvent(0x18, this, (void*)OnPanelEventC);

    BindControl(&m_lblTitle, "TitleLabel", 1);
    BindControl(&m_lblOptionsDesc, "OptionsDescLabel", 1);
    BindControl(&m_lblImage, "LabelImage", 1);
    BindControl(&m_listBoxModes, "ListBoxModes", 1);
    BindControl(&m_lblInfo, "LabelInfo", 1);
    BindControl(&m_lblMode, "LabelMode", 1);
    BindControl(&m_lblButtonA, "LabelButtonA", 1);
    BindControl(&m_lblButtonAText, "LabelButtonAText", 1);
    BindControl(&m_lblButtonB, "LabelButtonB", 1);
    BindControl(&m_lblButtonBText, "LabelButtonBText", 1);
    BindControl(&m_lblDPad, "LabelDPad", 1);
    BindControl(&m_lblDPadText, "LabelDPadText", 1);
    BindControl(&m_lblTrig, "LabelTrig", 1);
    BindControl(&m_lblTrigText, "LabelTrigText", 1);

    for (int i = 0; i < 10; ++i) {
        sControlName.Format("ActionButton%d", i);
        BindControl(&m_actionButtons[i], sControlName, 1);
        sControlName.Format("ButtonImage%d", i);
        BindControl(&m_buttonImages[i], sControlName, 1);
        m_actionButtons[i].RegisterEvent(5, this, (void*)OnActionButtonEvent);
        m_actionButtons[i].RegisterEvent(9, this, (void*)OnActionButtonEvent);
    }

    FinalizeControls();

    m_pControllerWidget = new CGuiControllerWidget(m_pGuiManager);
    m_pControllerWidget->RegisterEvent(5, this, (void*)OnWidgetEvent1);
    m_pControllerWidget->RegisterEvent(6, this, (void*)OnWidgetEvent2);
    m_pControllerWidget->RegisterEvent(0xb, this, (void*)OnWidgetEvent3);
    m_pControllerWidget->RegisterEvent(0xc, this, (void*)OnWidgetEvent4);
    m_pControllerWidget->RegisterEvent(0x14, this, (void*)OnWidgetEvent5);
    m_pControllerWidget->RegisterEvent(0x18, this, (void*)OnWidgetEvent6);
    m_pControllerWidget->RegisterEvent(0xa, this, (void*)OnWidgetEvent7);
    m_pControllerWidget->RegisterEvent(0x8, this, (void*)OnWidgetEvent8);

    SGuiRect rcProto;
    CExoArrayList<CGuiModeButton*> aModeButtons;
    CGuiProtoControl* pProto = m_listBoxModes.m_pPrototype;
    rcProto = pProto->m_rcBounds;

    for (unsigned int nMode = 0; nMode < 2; ++nMode) {
        if (m_pControllerMgr->m_nModeType == 2 && g_anModeStrRefs[nMode] != 0xb4) {
            continue;
        }
        CGuiModeButton* pBtn = new CGuiModeButton();
        pBtn->InitFromPrototype(&rcProto, pProto);
        pBtn->m_labelWidget.m_text.SetStrRef(g_anModeStrRefs[nMode]);
        pBtn->RegisterEvent(5, this, (void*)OnModeButtonEvent);
        pBtn->RegisterEvent(9, this, (void*)OnModeButtonEvent);
        pBtn->RegisterEvent(0x1d, this, (void*)OnModeButtonFocus);
        aModeButtons.Add(pBtn);
    }

    m_nActiveActionIndex = 0;
    m_nSelectedModeGroup = 0;
    m_lblMode.m_text.SetStrRef(0x3aff);
    RefreshDisplay();
    m_listBoxModes.SetItems(&aModeButtons, 1, 0, 0, 1);
    SetFocusedControl(&m_listBoxModes, 0);

    m_listBoxModes.SelectItem(m_pControllerMgr->GetMode(m_nSelectedModeGroup), 0);
}
