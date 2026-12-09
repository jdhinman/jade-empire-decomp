// Function: je_crt_00518380
// Address:  0x00518380 (712 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:35:29.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518380
/*
 * Notes:
 * CGuiChapterPanel::CGuiChapterPanel(int nGuiType, CChapterResRef* pLayoutResRef) constructs the Jade Empire chapter summary / chapter transition GUI panel derived from CGuiPanelBase (size 0xd4 bytes, vtable initialized to the chapter panel vtable).
 * 
 * Member subobject layout and initialization order (with C++ EH unwind states 0..6):
 * - Base CGuiPanelBase (offset +0x00, state 0): initialized with nGuiType.
 * - m_btnDone (CGuiDoneButton, offset +0xd4, size 0x2c4, state 1): chapter done/close button control.
 * - m_listBoxText (CGuiTextListBox, offset +0x398, size 0x54c, state 2): scrollable text list box control.
 * - m_controller (CChapterController, offset +0x8e4, size 0x4, state 3): small 4-byte controller/handle member.
 * - m_labelText (CGuiChapterLabel, offset +0x8e8, size 0x1f0, state 4): body text label control.
 * - m_titleLabel (CGuiChapterLabel, offset +0xad8, size 0x1f0, state 5): chapter title label control.
 * - m_resRef (CGuiChapterResRef / CResRef, offset +0xcc8, size 0x10, trivial destructor): default-constructed 16-byte resource reference.
 * - m_nState (int, offset +0xcf0): panel state field, zero-initialized at the end of the constructor body.
 * - m_entries (CChapterEntryList, offset +0xcf4, size 0xc, state 6): 12-byte linked/array list (m_pHead, m_pTail, m_nCount) whose inline constructor zeros m_pTail, m_pHead, and m_nCount before EH state 6 becomes active.
 * 
 * Algorithm and side effects:
 * 1. Checks whether pLayoutResRef->GetCStr() case-insensitively equals "chapnarrow". If so, constructs a temporary CChapterResRef("lti_chapnarrow") and calls LoadLayout on it; otherwise loads pLayoutResRef directly.
 * 2. Binds "ListBoxText" to m_listBoxText (required=1) and ORs flags 0x8010 into m_listBoxText.m_nFlags (+0x514).
 * 3. Binds "ButtonDone" to m_btnDone (required=1) and registers four button event callbacks (events 0x05 and 0x29 -> OnChapterDone; 0x1d -> OnChapterScrollUp; 0x1e -> OnChapterScrollDown).
 * 4. Registers ten panel-level input callbacks via RegisterPanelCallback (0x25, 0x06, 0x05 -> OnChapterDone; 0x19, 0x1a -> OnChapterMoveUp; 0x0d, 0x0e -> OnChapterMoveDown; 0x2e -> OnChapterPageUp; 0x2f -> OnChapterPageDown; 0x21 -> OnChapterCancel).
 * 5. Binds "TitleLabel" to m_titleLabel and "LabelText" to m_labelText (both required=1), calls FinalizeLayout(), clears bit 0x2 in m_labelText.m_nFlags (+0x38), sets m_nState = 0, and notifies g_guiPanelManager.NotifyPanelCreated().
 * 
 * Compiler codegen details (MSVC 7.1 /O2 /EHsc):
 * Each BindControl call constructs a temporary CChapterExoString from a string literal in a shared stack slot (EH states 7..10). Because CResRef has a trivial destructor while CChapterEntryList has a non-trivial destructor, MSVC emits the three zero-stores for m_entries before transitioning the EH state byte to 6 and starting the layout string check. Keeping CChapterResRef as int[4] avoids triggering /GS stack-cookie instrumentation.
 */

struct CChapterExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CChapterExoString(const char* szText);
    ~CChapterExoString();
};

struct CChapterResRef {
    int m_nData[4];

    CChapterResRef(const char* szResRef);
    const char* GetCStr();
};

extern int __cdecl CompareResRefNoCase(const char* a, const char* b);

struct CGuiControlBase {
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags; // 0x38

    void RegisterCallback(int nEvent, void* pTarget, void (*pfnCallback)());
    void ClearFlag(unsigned int nFlag) { m_nFlags &= ~nFlag; }
};

struct CGuiDoneButton : public CGuiControlBase {
    unsigned char m_pad3C[0x288]; // total 0x2c4

    CGuiDoneButton();
    ~CGuiDoneButton();
};

struct CGuiTextListBox {
    unsigned char m_pad00[0x514];
    unsigned int m_nFlags; // 0x514
    unsigned char m_pad518[0x34]; // total 0x54c

    CGuiTextListBox();
    ~CGuiTextListBox();
    void SetFlags(unsigned int nFlags) { m_nFlags |= nFlags; }
};

struct CChapterController {
    int m_nHandle; // total 0x4

    CChapterController();
    ~CChapterController();
};

struct CGuiChapterLabel : public CGuiControlBase {
    unsigned char m_pad3C[0x1b4]; // total 0x1f0

    CGuiChapterLabel();
    ~CGuiChapterLabel();
};

struct CGuiChapterResRef {
    int m_nData[4]; // total 0x10

    CGuiChapterResRef();
};

struct CChapterEntryList {
    void* m_pHead;
    void* m_pTail;
    int m_nCount;

    CChapterEntryList() {
        m_pTail = 0;
        m_pHead = 0;
        m_nCount = 0;
    }
    ~CChapterEntryList();
};

struct CGuiPanelManager {
    int m_nDummy;
    void NotifyPanelCreated();
};

extern CGuiPanelManager g_guiPanelManager;

extern void OnChapterDone();
extern void OnChapterScrollUp();
extern void OnChapterScrollDown();
extern void OnChapterMoveUp();
extern void OnChapterMoveDown();
extern void OnChapterPageUp();
extern void OnChapterPageDown();
extern void OnChapterCancel();

struct CGuiPanelBase {
    unsigned char m_pad04[0xd0]; // vptr + 0xd0 = 0xd4

    CGuiPanelBase(int nGuiType);
    virtual ~CGuiPanelBase();

    void LoadLayout(const CChapterResRef* pResRef);
    void BindControl(void* pControl, const CChapterExoString& sName, int bRequired);
    void RegisterPanelCallback(int nEvent, void* pTarget, void (*pfnCallback)());
    void FinalizeLayout();
};

struct CGuiChapterPanel : public CGuiPanelBase {
    CGuiDoneButton m_btnDone;           // 0x0d4
    CGuiTextListBox m_listBoxText;      // 0x398
    CChapterController m_controller;    // 0x8e4
    CGuiChapterLabel m_labelText;       // 0x8e8
    CGuiChapterLabel m_titleLabel;      // 0xad8
    CGuiChapterResRef m_resRef;         // 0xcc8
    unsigned char m_padCD8[0x18];       // 0xcd8
    int m_nState;                       // 0xcf0
    CChapterEntryList m_entries;        // 0xcf4

    CGuiChapterPanel(int nGuiType, CChapterResRef* pLayoutResRef);
};

CGuiChapterPanel::CGuiChapterPanel(int nGuiType, CChapterResRef* pLayoutResRef)
    : CGuiPanelBase(nGuiType)
{
    if (CompareResRefNoCase(pLayoutResRef->GetCStr(), "chapnarrow") == 0) {
        CChapterResRef resNarrow("lti_chapnarrow");
        LoadLayout(&resNarrow);
    } else {
        LoadLayout(pLayoutResRef);
    }

    BindControl(&m_listBoxText, "ListBoxText", 1);
    m_listBoxText.SetFlags(0x8010);

    BindControl(&m_btnDone, "ButtonDone", 1);

    m_btnDone.RegisterCallback(0x05, this, OnChapterDone);
    m_btnDone.RegisterCallback(0x29, this, OnChapterDone);
    m_btnDone.RegisterCallback(0x1d, this, OnChapterScrollUp);
    m_btnDone.RegisterCallback(0x1e, this, OnChapterScrollDown);

    RegisterPanelCallback(0x25, this, OnChapterDone);
    RegisterPanelCallback(0x06, this, OnChapterDone);
    RegisterPanelCallback(0x05, this, OnChapterDone);
    RegisterPanelCallback(0x19, this, OnChapterMoveUp);
    RegisterPanelCallback(0x0d, this, OnChapterMoveDown);
    RegisterPanelCallback(0x1a, this, OnChapterMoveUp);
    RegisterPanelCallback(0x0e, this, OnChapterMoveDown);
    RegisterPanelCallback(0x2e, this, OnChapterPageUp);
    RegisterPanelCallback(0x2f, this, OnChapterPageDown);
    RegisterPanelCallback(0x21, this, OnChapterCancel);

    BindControl(&m_titleLabel, "TitleLabel", 1);
    BindControl(&m_labelText, "LabelText", 1);

    FinalizeLayout();
    m_labelText.ClearFlag(0x2);
    m_nState = 0;
    g_guiPanelManager.NotifyPanelCreated();
}
