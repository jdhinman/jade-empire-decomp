// Function: je_crt_0054cf40
// Address:  0x0054cf40 (872 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:49:10.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054cf40
/*
 * Notes:
 * CPanelCharGenStyle::CPanelCharGenStyle(CGuiManager* pManager) constructs and initializes the character-creation martial-style selection GUI panel (loaded from the "lti_char_style" layout resource).
 * 
 * Class layout and subobject construction:
 * - Inherits from CGuiPanelBase (0xd4 bytes, vtable set to CPanelCharGenStyle after base construction, m_pGuiManager at +0x28).
 * - Constructs embedded UI widgets in member order with full C++ SEH unwind tracking (states 0 through 8):
 *   - +0x0d4 (0x1f0 bytes): CGuiLabel m_lblTitle (panel heading)
 *   - +0x2c4, +0x2d0, +0x2dc (3x 12-byte arrays): style button list, style ID list, and metadata list, zero-initialized inline (collapsing unwind states 1..3 directly to state 4)
 *   - +0x2e8 (0x54c bytes): CGuiListBox m_lbDesc (style description box)
 *   - +0x834, +0xaf8, +0xdbc (3x 0x2c4 bytes): CGuiButton m_btnDone, m_btnBack, and m_btnHelp
 *   - +0x1080: int m_nSelectedIndex = 0.
 * 
 * Initialization algorithm and side effects:
 * 1. Calls InitDefaults(), loads the "lti_char_style" GUI layout via CResRef, and binds "ButtonDone", "ButtonBack", "ButtonHelp", "lTitle", and "lbDesc" controls using scoped CExoString names (EH states 9..13).
 * 2. Registers click/activate (0x5, 0x29) and hover (0x1d) callbacks on Done, Back, and Help buttons, plus panel-level navigation/hotkey callbacks (0x1a, 0xe, 0x25, 0x6, 0x2e, 0x2f).
 * 3. Populates style controls via InitStyleControls(), refreshes UI state via UpdateStyleDisplay(), finalizes layout, asserts m_aStyleButtons.m_nCount > 0 (exobase.h line 0x72b), and focuses the first style button.
 * 4. Queries the panel manager via vtable slot 0 on m_pGuiManager for overlay panel 0x5f, creating it if absent, and attaches this panel as its owner.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - Storing GetPanelManager() in a local pointer before calling GetPanel(0x5f) orders the virtual call before pushing 0x5f, while chaining CreatePanel(0x5f, 0) directly pushes arguments before the virtual dispatch.
 * - Representing CResRef with int[4] avoids triggering /GS array protection, and scoping the CResRef and CExoString locals lets all six share the same 16-byte stack slot (sub esp, 0x14).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CResRefLocal {
public:
    int m_nData[4];
    CResRefLocal(const char* szName);
};

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal(const char* szText);
    ~CExoStringLocal();
};

class CGuiPanelBase;

class CPanelOverlay {
public:
    void SetOwnerPanel(CGuiPanelBase* pOwner);
};

class CGuiPanelManager {
public:
    CPanelOverlay* GetPanel(int nPanelId);
    void CreatePanel(int nPanelId, int nFlags);
};

class CGuiManager {
public:
    virtual CGuiPanelManager* GetPanelManager();
};

class CGuiControl {
public:
    typedef void (*EventCallback)(void*, void*);
    void RegisterEvent(int nEventId, void* pTarget, EventCallback pfnCallback);
};

class CGuiLabel : public CGuiControl {
public:
    int m_nPad00[124];
    CGuiLabel();
    ~CGuiLabel();
};

class CGuiListBox : public CGuiControl {
public:
    int m_nPad00[339];
    CGuiListBox();
    ~CGuiListBox();
};

class CGuiButton : public CGuiControl {
public:
    int m_nPad00[177];
    CGuiButton();
    ~CGuiButton();
};

template <typename T>
class CGuiControlArray {
public:
    int m_nCount;
    int m_nAllocated;
    T m_pFirst;

    CGuiControlArray() : m_nCount(0), m_nAllocated(0), m_pFirst(0) {}
    ~CGuiControlArray();

    T GetFirst() {
        if (m_nCount <= 0) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pFirst;
    }
};

class CGuiPanelBase {
public:
    int m_nPad04[9];
    CGuiManager* m_pGuiManager;
    int m_nPad2C[42];

    CGuiPanelBase(CGuiManager* pManager);
    virtual ~CGuiPanelBase();

    void LoadLayout(const CResRefLocal& resLayout);
    void BindControl(CGuiControl* pControl, const CExoStringLocal& sName, int bRequired);
    inline void BindControlByName(CGuiControl* pControl, const char* szName, int bRequired) {
        CExoStringLocal sName(szName);
        BindControl(pControl, sName, bRequired);
    }
    void RegisterPanelEvent(int nEventId, void* pTarget, CGuiControl::EventCallback pfnCallback);
    void FinalizeLayout();
    void SetFocusedControl(CGuiControl* pControl, int nFlags);
};

class CPanelCharGenStyle : public CGuiPanelBase {
public:
    CGuiLabel m_lblTitle;
    CGuiControlArray<CGuiControl*> m_aStyleButtons;
    CGuiControlArray<int> m_aStyleIds;
    CGuiControlArray<int> m_aStyleMeta;
    CGuiListBox m_lbDesc;
    CGuiButton m_btnDone;
    CGuiButton m_btnBack;
    CGuiButton m_btnHelp;
    int m_nSelectedIndex;

    CPanelCharGenStyle(CGuiManager* pManager);
    virtual ~CPanelCharGenStyle();

    void InitDefaults();
    void InitStyleControls();
    void UpdateStyleDisplay();

    static void OnButtonDone(void*, void*);
    static void OnButtonBack(void*, void*);
    static void OnButtonHelp(void*, void*);
    static void OnButtonHover(void*, void*);
    static void OnKeyDown(void*, void*);
    static void OnPanelEventE(void*, void*);
    static void OnPrevStyle(void*, void*);
    static void OnNextStyle(void*, void*);
};

CPanelCharGenStyle::CPanelCharGenStyle(CGuiManager* pManager)
    : CGuiPanelBase(pManager),
      m_lblTitle(),
      m_aStyleButtons(),
      m_aStyleIds(),
      m_aStyleMeta(),
      m_lbDesc(),
      m_btnDone(),
      m_btnBack(),
      m_btnHelp(),
      m_nSelectedIndex(0)
{
    InitDefaults();

    {
        CResRefLocal resLayout("lti_char_style");
        LoadLayout(resLayout);
    }

    {
        CExoStringLocal sName("ButtonDone");
        BindControl(&m_btnDone, sName, 1);
    }
    {
        CExoStringLocal sName("ButtonBack");
        BindControl(&m_btnBack, sName, 1);
    }
    {
        CExoStringLocal sName("ButtonHelp");
        BindControl(&m_btnHelp, sName, 1);
    }

    m_btnDone.RegisterEvent(0x5, this, OnButtonDone);
    m_btnDone.RegisterEvent(0x29, this, OnButtonDone);
    m_btnDone.RegisterEvent(0x1d, this, OnButtonHover);

    m_btnBack.RegisterEvent(0x5, this, OnButtonBack);
    m_btnBack.RegisterEvent(0x29, this, OnButtonBack);
    m_btnBack.RegisterEvent(0x1d, this, OnButtonHover);

    m_btnHelp.RegisterEvent(0x5, this, OnButtonHelp);
    m_btnHelp.RegisterEvent(0x29, this, OnButtonHelp);
    m_btnHelp.RegisterEvent(0x1d, this, OnButtonHover);

    {
        CExoStringLocal sName("lTitle");
        BindControl(&m_lblTitle, sName, 1);
    }
    {
        CExoStringLocal sName("lbDesc");
        BindControl(&m_lbDesc, sName, 1);
    }

    RegisterPanelEvent(0x1a, this, OnKeyDown);
    RegisterPanelEvent(0xe, this, OnPanelEventE);
    RegisterPanelEvent(0x25, this, OnButtonBack);
    RegisterPanelEvent(0x6, this, OnButtonBack);
    RegisterPanelEvent(0x2e, this, OnPrevStyle);
    RegisterPanelEvent(0x2f, this, OnNextStyle);

    InitStyleControls();
    UpdateStyleDisplay();
    FinalizeLayout();

    SetFocusedControl(m_aStyleButtons.GetFirst(), 0);

    CGuiPanelManager* pPanelMgr = m_pGuiManager->GetPanelManager();
    CPanelOverlay* pOverlay = pPanelMgr->GetPanel(0x5f);
    if (pOverlay == 0) {
        m_pGuiManager->GetPanelManager()->CreatePanel(0x5f, 0);
        pPanelMgr = m_pGuiManager->GetPanelManager();
        pOverlay = pPanelMgr->GetPanel(0x5f);
    }
    pOverlay->SetOwnerPanel(this);
}
