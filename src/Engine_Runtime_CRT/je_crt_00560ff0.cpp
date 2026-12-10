// Function: je_crt_00560ff0
// Address:  0x00560ff0 (782 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:55:53.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560ff0
/*
 * Notes:
 * CGuiStyleTrainOptionsPanel::CGuiStyleTrainOptionsPanel(int nArg) (Engine_Runtime_CRT / style training options GUI panel) constructs the training options overlay, binds its return label and option list box from the "styletrainop" layout, dynamically creates three option buttons, and populates the list box.
 * 
 * Parameters & Key Struct Offsets:
 * - Implicit this pointer (ECX) points to CGuiStyleTrainOptionsPanel, derived from CGuiPanel (size 0xd4 with vptr).
 * - Stack arg [esp+0x44] (int nArg): forwarded to CGuiPanel::CGuiPanel(int).
 * - +0x00d4: CGuiControl m_LabelReturn (size 0x1f0; bound to "LabelReturn").
 * - +0x02c4: CGuiListBox m_ListBoxOptions (size 0x54c; bound to "ListBoxOptions"; +0x4e0 CGuiRect m_Rect at panel +0x7a4, +0x524 int m_nItemStyle at panel +0x7e8).
 * - Allocated CGuiButton items (0x2c4 bytes each): vtable +0x04 SetRect(const CGuiRect*), vtable +0x6c InitFromRect(const CGuiRect*, int), and embedded CGuiText at +0x28c.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes CGuiPanel(nArg), installs the CGuiStyleTrainOptionsPanel vtable, default-constructs m_LabelReturn and m_ListBoxOptions, and initializes a local CExoArrayList of CGuiButton* plus a zeroed CGuiRect.
 * 2. Loads the "styletrainop" GUI layout, binds "LabelReturn" and "ListBoxOptions" (bRequired = 1), and calls FinalizePanel().
 * 3. Copies m_ListBoxOptions.m_Rect, overrides rect height to 25 (0x19), reads m_ListBoxOptions.m_nItemStyle, allocates 3 slots in the local button array (setting m_nNum = 3), and creates three CGuiButton instances initialized with STRREFs 0x19dd, 0x19de, and 0x19df, assigning each through bounds-checked operator[] (asserting via "../commoninclude\\exobase.h" line 0x72b on out-of-range index).
 * 4. Passes the populated array to m_ListBoxOptions.SetItems(&aItems, 1, 0, 0, 1), resets selection to (0, 0), hides m_ListBoxOptions via SetControlVisible, and frees the temporary button pointer array on scope exit.
 * 
 * Compiler & Codegen Notes:
 * - Compiled under MSVC 7.1 /O2 /EHsc with a 0x34-byte stack frame and 9 C++ EH unwind states (base, two member controls, local CExoArrayList, two temporary CExoString bind arguments, and three operator new CGuiButton allocations).
 * - CGuiRect default constructor zeroing fields in reverse order (h, w, y, x) and inline CExoArrayList::SetSize/operator[] reproduce all 230 instructions exactly.
 */

struct CResRef {
    char m_szResRef[16];

    CResRef(const char* szName);
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* szText);
    ~CExoString();
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiRect {
    int m_nX;
    int m_nY;
    int m_nW;
    int m_nH;

    CGuiRect() {
        m_nH = 0;
        m_nW = 0;
        m_nY = 0;
        m_nX = 0;
    }
};

struct CGuiText {
    unsigned char m_pad00[0x38];

    void SetTextByStrRef(unsigned int nStrRef);
};

struct CGuiButton {
    unsigned char m_pad04[0x288];
    CGuiText m_Text; // +0x28c..+0x2c3 (total size 0x2c4 with vptr)

    CGuiButton();

    virtual void VFunc00();
    virtual void SetRect(const CGuiRect* pRect); // +0x04
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void InitFromRect(const CGuiRect* pRect, int nStyle); // +0x6c
};

struct CExoArrayListButtonPtr {
    int m_nNum;
    int m_nAlloc;
    CGuiButton** m_pElements;

    CExoArrayListButtonPtr() : m_nNum(0), m_nAlloc(0), m_pElements(0) {}
    ~CExoArrayListButtonPtr() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nCount);

    void SetSize(int nCount) {
        Allocate(nCount);
        m_nNum = nCount;
    }

    CGuiButton*& operator[](int nIdx) {
        if (nIdx >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIdx];
    }
};

struct CGuiControl {
    unsigned char m_pad00[0x1f0];

    CGuiControl();
    ~CGuiControl();
};

struct CGuiListBox {
    unsigned char m_pad00[0x4e0];
    CGuiRect m_Rect;                // +0x4e0 (0x2c4+0x4e0 = 0x7a4)
    unsigned char m_pad4F0[0x34];
    int m_nItemStyle;               // +0x524 (0x2c4+0x524 = 0x7e8)
    unsigned char m_pad528[0x24];   // total size 0x54c

    CGuiListBox();
    ~CGuiListBox();

    void SetItems(CExoArrayListButtonPtr* pItems, int nArg2, int nArg3, int nArg4, int nArg5);
    void SetSelection(int nIdx, int nFlag);
};

struct CGuiPanel {
    unsigned char m_pad00[0xd0];

    CGuiPanel(int nArg);
    virtual ~CGuiPanel();

    void StartLoadFromLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void FinalizePanel();
    void SetControlVisible(void* pControl, int bVisible);
};

struct CGuiStyleTrainOptionsPanel : public CGuiPanel {
    CGuiControl m_LabelReturn;      // +0x00d4
    CGuiListBox m_ListBoxOptions;   // +0x02c4

    CGuiStyleTrainOptionsPanel(int nArg);
    virtual ~CGuiStyleTrainOptionsPanel();
};

CGuiStyleTrainOptionsPanel::CGuiStyleTrainOptionsPanel(int nArg)
    : CGuiPanel(nArg)
{
    CExoArrayListButtonPtr aItems;
    CGuiRect rect;

    StartLoadFromLayout("styletrainop");
    BindControl(&m_LabelReturn, "LabelReturn", 1);
    BindControl(&m_ListBoxOptions, "ListBoxOptions", 1);
    FinalizePanel();

    rect = m_ListBoxOptions.m_Rect;
    rect.m_nH = 0x19;
    int nStyle = m_ListBoxOptions.m_nItemStyle;

    aItems.SetSize(3);

    CGuiButton* pBtn = new CGuiButton();
    pBtn->InitFromRect(&rect, nStyle);
    pBtn->m_Text.SetTextByStrRef(0x19dd);
    pBtn->SetRect(&rect);
    aItems[0] = pBtn;

    pBtn = new CGuiButton();
    pBtn->InitFromRect(&rect, nStyle);
    pBtn->m_Text.SetTextByStrRef(0x19de);
    pBtn->SetRect(&rect);
    aItems[1] = pBtn;

    pBtn = new CGuiButton();
    pBtn->InitFromRect(&rect, nStyle);
    pBtn->m_Text.SetTextByStrRef(0x19df);
    pBtn->SetRect(&rect);
    aItems[2] = pBtn;

    m_ListBoxOptions.SetItems(&aItems, 1, 0, 0, 1);
    m_ListBoxOptions.SetSelection(0, 0);
    SetControlVisible(&m_ListBoxOptions, 0);
}
