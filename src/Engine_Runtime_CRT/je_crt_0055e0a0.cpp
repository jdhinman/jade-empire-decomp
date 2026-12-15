// Function: je_crt_0055e0a0
// Address:  0x0055e0a0 (322 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:12:41.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e0a0
/*
 * Notes:
 * CGuiConvoEntryPanel::CGuiConvoEntryPanel(CGuiManager* pManager) is a GUI panel constructor in Engine_Runtime_CRT.cpp that initializes the conversation entry dialogue box from the "lti_convoent" layout resource and binds its primary list box control ("lbMain").
 * 
 * Key structures and offsets:
 * - CGuiPanel base (+0x00..+0xD3, EH state 0): +0x00 vtable, +0x04 CGuiRect m_rect (left, top, width, height; 16 bytes, with m_nHeight at +0x10).
 * - CGuiListBox m_lbMain (+0xD4..+0x61F, EH state 1): derived from CGuiControl, with its 16-byte CGuiRect at +0xD8 (+0x04 relative to m_lbMain).
 * - Panel layout fields: +0x620 int m_nTopOffset, +0x624 int m_nBottomMargin, +0x628 int m_nField628 (zero-initialized in constructor initializer list).
 * 
 * Algorithm and side effects:
 * 1. Constructs CGuiPanel(pManager) and CGuiListBox m_lbMain under MSVC SEH states 0 and 1, sets the derived vtable, and initializes m_nField628 = 0.
 * 2. Loads GUI definition "lti_convoent" via LoadGui(const CResRef&) and binds m_lbMain to control name "lbMain" via BindControl(CGuiControl*, const CExoString&, 1) (temporary CExoString guarded by EH state 2).
 * 3. Registers two panel event callbacks (event IDs 0x1A and 0x0E), initializes controls (InitControls), and assigns focus to m_lbMain (SetFocusControl(&m_lbMain, 0)).
 * 4. Copies m_lbMain.GetRect() to record m_nTopOffset = lbRect.m_nTop and m_nBottomMargin = m_rect.m_nHeight - lbRect.m_nHeight - lbRect.m_nTop, then copies the panel rect, sets panelRect.m_nHeight = 0, and applies it via SetRect(panelRect).
 * 
 * Codegen notes:
 * - Passing string literals implicitly to LoadGui("lti_convoent") and BindControl(&m_lbMain, "lbMain", 1) causes MSVC 7.1 (/O2 /EHsc) to reload the temporary stack addresses via lea+push rather than reusing constructor return register eax. Returning const CGuiRect& from CGuiControl::GetRect() produces the exact lea eax, [esi+0xD8]; mov ecx, eax copy sequence.
 */

#include <stddef.h>

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CResRef {
public:
    char m_szResRef[16];

    CResRef(const char* sName);
};

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString(const char* sText);
    ~CExoString();
};

class CGuiManager;

class CGuiControl {
public:
    unsigned char m_pad00[0x4];
    CGuiRect m_rect;

    const CGuiRect& GetRect() const { return m_rect; }
};

class CGuiListBox : public CGuiControl {
public:
    unsigned char m_pad14[0x538];

    CGuiListBox();
    ~CGuiListBox();
};

class CGuiPanel {
public:
    CGuiRect m_rect;
    unsigned char m_pad14[0xc0];

    CGuiPanel(CGuiManager* pManager);
    virtual ~CGuiPanel();

    void LoadGui(const CResRef& resRef);
    void BindControl(CGuiControl* pControl, const CExoString& sName, int nFlag);
    void RegisterCallback(int nEventId, void* pTarget, void (*pCallback)());
    void InitControls();
    void SetFocusControl(CGuiControl* pControl, int nFlag);
    void SetRect(const CGuiRect& rect);
    CGuiRect GetRect() const { return m_rect; }
};

class CGuiConvoEntryPanel : public CGuiPanel {
public:
    CGuiListBox m_lbMain;
    int m_nTopOffset;
    int m_nBottomMargin;
    int m_nField628;

    CGuiConvoEntryPanel(CGuiManager* pManager);
    virtual ~CGuiConvoEntryPanel();

    static void OnEvent1A();
    static void OnEvent0E();
};

CGuiConvoEntryPanel::CGuiConvoEntryPanel(CGuiManager* pManager)
    : CGuiPanel(pManager), m_nField628(0)
{
    LoadGui("lti_convoent");
    BindControl(&m_lbMain, "lbMain", 1);
    RegisterCallback(0x1a, this, &OnEvent1A);
    RegisterCallback(0xe, this, &OnEvent0E);
    InitControls();
    SetFocusControl(&m_lbMain, 0);

    CGuiRect lbRect = m_lbMain.GetRect();
    m_nTopOffset = lbRect.m_nTop;
    m_nBottomMargin = m_rect.m_nHeight - lbRect.m_nHeight - lbRect.m_nTop;

    CGuiRect panelRect = GetRect();
    panelRect.m_nHeight = 0;
    SetRect(panelRect);
}
