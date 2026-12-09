// Function: je_crt_00574530
// Address:  0x00574530 (1652 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:22:11.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00574530
/*
 * Notes:
 * Subsystem & Role:
 * `CPanelOptions::CPanelOptions` (`Engine_Runtime_CRT.cpp`) constructs Jade Empire's Options Menu GUI panel (`"lti_options"`), initializing all nine child controls, binding context-sensitive main-menu vs. in-game callbacks, dimming/opening background panel `0x6a`, and dynamically building the 6-button options list from `g_aOptionStrRefs`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CPanelOptions*`): derives from `CGUIPanel` (size `0xd4`, `m_pOwner` at `+0x28`, `m_pBackground` at `+0x60`) and embeds `CGUIButton m_cButtonUnused` (`+0xd4`), `CGUIButton m_cButtonBack` (`+0x398`), `CGUILabel m_cTitleLabel` (`+0x65c`), `CGUIListBox m_cOptionsListBox` (`+0x84c`, `m_cItemRect` at `+0xd2c`, `m_nListFlags` at `+0xd62`, `m_nItemStyle` at `+0xd70`), four `CGUILabel` controls (`+0xd98`, `+0xf88`, `+0x1178`, `+0x1368`), and `COptionsHelper` (`+0x1558`).
 * - `pOwner` (`CGUIPanelOwner*`): owner interface exposing `virtual CGUIManager* GetGUIManager()` at vtable `+0x00`.
 * 
 * Algorithm & Side Effects:
 * Loads `"lti_options"`, selects the back callback (`OnOptionsBackInGame` when `m_nInGame != 0`, else `OnOptionsBackMainMenu`), binds `"ButtonBack"` (updating its TLK StrRef to `0x1c236` when in-game) and its button/panel event handlers. Fades panel `0x6a` if in-game, or opens and hides panel `0x6a` if not yet created. When `g_nDemoMode != 1`, binds the description/list/legend/option labels, clears bit 1 of `m_cOptionsListBox.m_nListFlags`, and after `InitControls()`, allocates 6 `CGUIButton` entries from the 7-entry `g_aOptionStrRefs` table (skipping `0x67d4` or `0x3d5d` based on `m_nInGame` and `m_pGameWorld->m_nField120`), configuring height `0x19`, demo-lock fade/callbacks, text alignment `(align & 7) | 0x10`, and demo dim color `(0.5, 0.5, 0.5)`, then calls `SetItems` and `SelectIndex(g_nLastOptionIdx, 0)`. When `g_nDemoMode == 1`, swaps the background texture to `"ui_mm_optbke3"`. Finishes with `g_cMenuTracker.NotifyPanelOpen()`.
 * 
 * Codegen Notes:
 * Inline accessors (`GetInGame`, `GetText`, `GetAnimator`, `GetFill`, `GetBackground`, `SetWrapSelection`, `GetAlignment`, `GetGUIManager`, `GetGameWorld`, and `GetPanel` forwarding to `GetPanelImpl`) reproduce MSVC 7.1's exact `lea ecx,[reg+off]` addressing, `push 0x6a` placement after `GetGUIManager()`, and 18 SEH states (`0x0..0x11`) across all 457 instructions.
 */

// CPanelOptions::CPanelOptions - BioWare Aurora Engine Options Menu Panel Constructor

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
};

extern CExoBase* g_pExoBase;
extern unsigned long g_nDemoMode;
extern unsigned long g_bDemoLock;
extern unsigned long g_aOptionStrRefs[];
extern int g_nLastOptionIdx;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(const char* szStr);
    ~CExoString();
};

class CResRef {
public:
    char m_aResRef[16];

    CResRef(const char* szResRef);
};

struct CVector {
    float x;
    float y;
    float z;

    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CGUIRect {
    int m_nX;
    int m_nY;
    int m_nW;
    int m_nH;

    CGUIRect() {
        m_nX = m_nY = m_nW = m_nH = 0;
    }
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void SetSize(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGUIAnimator {
public:
    int m_nDummy;
    void StartFade(float fArg1, float fArg2, float fArg3, float fArg4, int nArg5, int nArg6);
};

class CGUIFill {
public:
    int m_nDummy;
    void SetTexture(const CResRef& rResRef, int nArg);
};

class CGUIBackground {
public:
    unsigned char m_nPad00[0x58];
    CGUIFill m_cFill; // +0x58

    CGUIFill* GetFill() { return &m_cFill; }
};

class CGUIText {
public:
    unsigned char m_nPad00[0x30];
    unsigned long m_nAlign; // +0x30 (button +0x2bc)

    void SetStrRef(unsigned long nStrRef);
    void SetAlignment(unsigned long nAlign);
    void SetColor(const CVector& vColor);
    unsigned long GetAlignment() const { return m_nAlign; }
};

typedef void (__cdecl *GUICallbackFn)(void*, int);

class CGUIControl {
public:
    virtual void VSlot00();
    virtual void SetRect(const CGUIRect* pRect); // +0x04
};

class CGUIButton : public CGUIControl {
public:
    unsigned char m_nPad04[0x50];
    CGUIAnimator m_cAnimator;       // +0x54
    unsigned char m_nPad58[0x234];
    CGUIText m_cText;               // +0x28c
    unsigned char m_nPad2c0[0x04];  // total size 0x2c4

    CGUIButton();
    ~CGUIButton();

    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual CGUIButton* GetTextHolder(); // +0x48
    virtual void VSlot4C();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5C();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void InitFromTemplate(const CGUIRect* pRect, int nStyle); // +0x6c

    CGUIText* GetText() { return &m_cText; }
    CGUIAnimator* GetAnimator() { return &m_cAnimator; }
    void SetCallback(int nEvent, void* pTarget, GUICallbackFn pFn);
};

class CGUILabel {
public:
    unsigned char m_nPad00[0x1f0]; // total size 0x1f0

    CGUILabel();
    ~CGUILabel();
};

class CGUIListBox {
public:
    unsigned char m_nPad00[0x4e0];
    CGUIRect m_cItemRect;           // +0x4e0 (panel +0xd2c)
    unsigned char m_nPad4f0[0x26];
    unsigned char m_nListFlags;     // +0x516
    unsigned char m_nPad517[0x0d];
    int m_nItemStyle;               // +0x524 (panel +0xd70)
    unsigned char m_nPad528[0x24];  // total size 0x54c

    CGUIListBox();
    ~CGUIListBox();

    void SetWrapSelection(int bWrap) {
        if (bWrap) {
            m_nListFlags |= 2;
        } else {
            m_nListFlags &= ~2;
        }
    }
    void SetItems(CExoArrayList<CGUIButton*>* pItems, int bArg2, int bArg3, int bArg4, int bArg5);
    void SelectIndex(int nIndex, int bArg);
};

class COptionsHelper {
public:
    int m_nDummy;
    COptionsHelper();
    ~COptionsHelper();
};

class CGUISubPanel {
public:
    unsigned char m_nPad00[0x80];
    CGUIAnimator m_cAnimator; // +0x80

    CGUIAnimator* GetAnimator() { return &m_cAnimator; }
    void SetVisible(int bVisible);
};

class CGUIManager {
public:
    unsigned char m_nPad00[0x88];
    int m_nInGame; // +0x88

    int GetInGame() const { return m_nInGame; }
    CGUISubPanel* GetPanelImpl(int nPanelID);
    CGUISubPanel* GetPanel(int nPanelID) { return GetPanelImpl(nPanelID); }
    void OpenPanel(int nPanelID, int bArg);
};

class CGUIPanelOwner {
public:
    virtual CGUIManager* GetGUIManager(); // +0x00
};

class CGameWorld {
public:
    unsigned char m_nPad00[0x120];
    int m_nField120; // +0x120
};

class CAppManager {
public:
    unsigned char m_nPad00[0xa0];
    CGameWorld* m_pGameWorld;   // +0xa0
    unsigned char m_nPadA4[0x10];
    CGUIManager* m_pGUIManager; // +0xb4

    CGameWorld* GetGameWorld() { return m_pGameWorld; }
    CGUIManager* GetGUIManager() { return m_pGUIManager; }
};

extern CAppManager* g_pAppManager;

class CMenuTracker {
public:
    int m_nDummy;
    void NotifyPanelOpen();
};

extern CMenuTracker g_cMenuTracker;

extern void __cdecl OnOptionsBackInGame(void*, int);
extern void __cdecl OnOptionsBackMainMenu(void*, int);
extern void __cdecl OnOptionsButtonHover(void*, int);
extern void __cdecl OnOptionsButtonUnhover(void*, int);
extern void __cdecl OnOptionsPanelEvent19(void*, int);
extern void __cdecl OnOptionsPanelEvent0D(void*, int);
extern void __cdecl OnOptionsItemClick(void*, int);

class CGUIPanel {
public:
    unsigned char m_nPad04[0x24];
    CGUIPanelOwner* m_pOwner;       // +0x28
    unsigned char m_nPad2c[0x34];
    CGUIBackground* m_pBackground;  // +0x60
    CGUIBackground* GetBackground() { return m_pBackground; }
    unsigned char m_nPad64[0x70];   // total size 0xd4 with vptr

    CGUIPanel(CGUIPanelOwner* pOwner);
    virtual ~CGUIPanel();

    void LoadLayout(const CResRef& rResRef);
    void AddControl(void* pControl, const CExoString& sName, int bArg);
    void SetPanelCallback(int nEvent, void* pTarget, GUICallbackFn pFn);
    void InitControls();
    void SetFocusControl(void* pControl, int nArg);
};

class CPanelOptions : public CGUIPanel {
public:
    CGUIButton m_cButtonUnused;     // +0xd4
    CGUIButton m_cButtonBack;       // +0x398
    CGUILabel m_cTitleLabel;        // +0x65c
    CGUIListBox m_cOptionsListBox;  // +0x84c
    CGUILabel m_cDescLabel;         // +0xd98
    CGUILabel m_cLabelUnused;       // +0xf88
    CGUILabel m_cLegendLabel;       // +0x1178
    CGUILabel m_cOptLabel;          // +0x1368
    COptionsHelper m_cHelper;       // +0x1558

    CPanelOptions(CGUIPanelOwner* pOwner);
};

CPanelOptions::CPanelOptions(CGUIPanelOwner* pOwner)
    : CGUIPanel(pOwner)
{
    CGUIRect cRect;
    CExoArrayList<CGUIButton*> aButtons;

    LoadLayout("lti_options");

    GUICallbackFn pBackFn = (m_pOwner->GetGUIManager()->GetInGame() != 0) ? OnOptionsBackInGame : OnOptionsBackMainMenu;

    AddControl(&m_cButtonBack, "ButtonBack", 1);
    if (g_pAppManager->GetGUIManager()->m_nInGame != 0) {
        m_cButtonBack.GetTextHolder()->GetText()->SetStrRef(0x1c236);
    }

    m_cButtonBack.SetCallback(0x5, this, pBackFn);
    m_cButtonBack.SetCallback(0x29, this, pBackFn);
    m_cButtonBack.SetCallback(0x1d, this, OnOptionsButtonHover);
    m_cButtonBack.SetCallback(0x1e, this, OnOptionsButtonUnhover);

    SetPanelCallback(0x19, this, OnOptionsPanelEvent19);
    SetPanelCallback(0x0d, this, OnOptionsPanelEvent0D);
    SetPanelCallback(0x25, this, pBackFn);

    if (pOwner->GetGUIManager()->GetInGame() != 0) {
        pOwner->GetGUIManager()->GetPanel(0x6a)->GetAnimator()->StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
    } else if (pOwner->GetGUIManager()->GetPanel(0x6a) == 0) {
        pOwner->GetGUIManager()->OpenPanel(0x6a, 0);
        pOwner->GetGUIManager()->GetPanel(0x6a)->SetVisible(0);
    }

    SetPanelCallback(0x6, this, OnOptionsBackMainMenu);
    SetPanelCallback(0x7, this, OnOptionsBackMainMenu);
    if (g_pAppManager->GetGUIManager()->GetInGame() == 0) {
        SetPanelCallback(0x9, this, OnOptionsBackMainMenu);
        AddControl(&m_cTitleLabel, "TitleLabel", 1);
    }

    if (g_nDemoMode != 1) {
        AddControl(&m_cDescLabel, "OptionsDescLabel", 1);
        AddControl(&m_cOptionsListBox, "OptionsListBox", 1);
        m_cOptionsListBox.SetWrapSelection(0);
        AddControl(&m_cLegendLabel, "Llegend", 1);
        AddControl(&m_cOptLabel, "Lopt", 1);
    } else {
        GetBackground()->GetFill()->SetTexture("ui_mm_optbke3", 0);
    }

    InitControls();

    if (g_nDemoMode != 1) {
        SetFocusControl(&m_cOptionsListBox, 0);
        cRect = m_cOptionsListBox.m_cItemRect;
        int nItemStyle = m_cOptionsListBox.m_nItemStyle;
        aButtons.SetSize(6);

        unsigned int nIdx = 0;
        for (unsigned int k = 0; nIdx < 6; k++) {
            if (g_aOptionStrRefs[k] == 0x67d4 &&
                g_pAppManager->GetGUIManager()->m_nInGame == 0 &&
                g_pAppManager->GetGameWorld()->m_nField120 == 0) {
                continue;
            }
            if (g_aOptionStrRefs[k] == 0x3d5d &&
                (g_pAppManager->GetGUIManager()->m_nInGame == 1 ||
                 g_pAppManager->GetGameWorld()->m_nField120 != 0)) {
                continue;
            }

            CGUIButton* pBtn = new CGUIButton();
            pBtn->InitFromTemplate(&cRect, nItemStyle);
            pBtn->GetText()->SetStrRef(g_aOptionStrRefs[k]);
            cRect.m_nH = 0x19;
            pBtn->SetRect(&cRect);

            if (g_bDemoLock != 0) {
                if (g_aOptionStrRefs[k] != 0x67d4) {
                    pBtn->GetAnimator()->StartFade(1.0f, 0.3f, 1.0f, 0.0f, 0, 1);
                    pBtn->SetCallback(0x1d, this, OnOptionsButtonHover);
                } else {
                    pBtn->SetCallback(0x5, this, OnOptionsItemClick);
                    pBtn->SetCallback(0x1d, this, OnOptionsButtonHover);
                }
            } else {
                pBtn->SetCallback(0x5, this, OnOptionsItemClick);
                pBtn->SetCallback(0x1d, this, OnOptionsButtonHover);
                pBtn->SetCallback(0x29, this, OnOptionsItemClick);
            }

            pBtn->GetText()->SetAlignment((pBtn->GetText()->GetAlignment() & 7) | 0x10);
            aButtons[nIdx] = pBtn;
            nIdx++;

            if (g_nDemoMode == 1 && g_aOptionStrRefs[k] != 0x67d4) {
                pBtn->GetText()->SetColor(CVector(0.5f, 0.5f, 0.5f));
            }
        }

        m_cOptionsListBox.SetItems(&aButtons, 1, 0, 0, 1);
        m_cOptionsListBox.SelectIndex(g_nLastOptionIdx, 0);
    }

    g_cMenuTracker.NotifyPanelOpen();
}
