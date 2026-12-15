// Function: je_crt_00551240
// Address:  0x00551240 (495 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:32:50.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551240
/*
 * Notes:
 * Constructor CPanelLegal::CPanelLegal(void* pParent) for the startup legal/ESRB and publisher logo screen panel, inheriting from CGuiPanel.
 * 
 * Class Layout & Key Offsets:
 * - +0x00 CGuiPanel: polymorphic base panel (size 0xd4).
 * - +0xd4 m_nStage (int): current logo/legal playback stage (initialized to 0; set to 8 when skipped).
 * - +0xd8 m_pVideoCtrl (CGuiVideoControl*): heap-allocated 0x220-byte video widget.
 * - +0xdc m_LegalLabel (CGuiLabel, size 0x1f0): embedded label bound to layout widget "lLegal" with SGuiRect at +0xe0.
 * - +0x2cc / +0x2d0: m_nTimerA / m_nTimerB (zero-initialized).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs CGuiPanel(pParent) (SEH state 0), sets m_nStage = 0, constructs m_LegalLabel (SEH state 1), and clears m_nTimerA/m_nTimerB.
 * 2. Loads panel layout resource "esrb", registers OnLegalSkipEvent for 5 input events (5, 6, 11, 9, 35), binds m_LegalLabel to "lLegal" (SEH state 2 -> 1), and calls FinishBinding().
 * 3. Allocates CGuiVideoControl (0x220 B, SEH state 3 -> 1), initializes it from m_LegalLabel (vtable +0x6c), copies and applies its SGuiRect (vtable +0x7c), attaches it as a child control, and sets its initial state to 0.
 * 4. Clears g_pAppGlobals->m_bLogosFinished (+0x34); checks INI keys [Render] NoLogos and NoMovies and jumps m_nStage to 8 if either is enabled. Resets g_InputManager and invokes AdvanceStage().
 * 
 * Codegen Notes:
 * - Implicit const char* -> const CResRef& / const CExoString& temporaries reproduce the exact lea+push sequences (instead of push eax) and 0x24-byte local frame across all 146 instructions.
 */

struct SGuiRect {
    int left;
    int top;
    int right;
    int bottom;
};

class CResRef {
public:
    char m_szResRef[16];

    CResRef(const char* szName);
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nFlags;

    CExoString(const char* szText);
    ~CExoString();
};

class CGuiPanel {
public:
    unsigned char m_padBase[0xd0];

    CGuiPanel(void* pParent);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void RegisterInputCallback(int nEvent, void* pTarget, void* pCallback);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void FinishBinding();
    void AddChildControl(void* pControl);
    void SetControlState(void* pControl, int nState);
};

class CGuiLabel {
public:
    unsigned char m_padHead[4];
    SGuiRect m_Rect;
    unsigned char m_padBody[0x1dc];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiVideoControl {
public:
    virtual void SlotReserved0();
    virtual void SlotReserved1();
    virtual void SlotReserved2();
    virtual void SlotReserved3();
    virtual void SlotReserved4();
    virtual void SlotReserved5();
    virtual void SlotReserved6();
    virtual void SlotReserved7();
    virtual void SlotReserved8();
    virtual void SlotReserved9();
    virtual void SlotReserved10();
    virtual void SlotReserved11();
    virtual void SlotReserved12();
    virtual void SlotReserved13();
    virtual void SlotReserved14();
    virtual void SlotReserved15();
    virtual void SlotReserved16();
    virtual void SlotReserved17();
    virtual void SlotReserved18();
    virtual void SlotReserved19();
    virtual void SlotReserved20();
    virtual void SlotReserved21();
    virtual void SlotReserved22();
    virtual void SlotReserved23();
    virtual void SlotReserved24();
    virtual void SlotReserved25();
    virtual void SlotReserved26();
    virtual void InitFromLabel(SGuiRect* pRect, CGuiLabel* pLabel); // +0x6c
    virtual void SlotReserved28();
    virtual void SlotReserved29();
    virtual void SlotReserved30();
    virtual void SetRect(const SGuiRect* pRect);                    // +0x7c

    SGuiRect m_Rect;
    unsigned char m_padBody[0x20c];

    CGuiVideoControl();
};

class CAppGlobals {
public:
    unsigned char m_padHeader[0x34];
    int m_bLogosFinished;
};

class CInputManager {
public:
    void ResetState();
};

extern CAppGlobals* g_pAppGlobals;
extern CInputManager g_InputManager;
extern int __cdecl ReadConfigIniInt(const char* szSection, const char* szKey, int nDefault, int nMin, int nMax);
extern void __cdecl OnLegalSkipEvent();

class CPanelLegal : public CGuiPanel {
public:
    int m_nStage;                     // +0xd4
    CGuiVideoControl* m_pVideoCtrl;   // +0xd8
    CGuiLabel m_LegalLabel;           // +0xdc
    int m_nTimerA;                    // +0x2cc
    int m_nTimerB;                    // +0x2d0

    CPanelLegal(void* pParent);
    virtual ~CPanelLegal();
    void AdvanceStage();
};

CPanelLegal::CPanelLegal(void* pParent)
    : CGuiPanel(pParent),
      m_nStage(0),
      m_LegalLabel() {
    m_nTimerA = 0;
    m_nTimerB = 0;

    LoadLayout("esrb");
    RegisterInputCallback(5, this, (void*)OnLegalSkipEvent);
    RegisterInputCallback(6, this, (void*)OnLegalSkipEvent);
    RegisterInputCallback(11, this, (void*)OnLegalSkipEvent);
    RegisterInputCallback(9, this, (void*)OnLegalSkipEvent);
    RegisterInputCallback(35, this, (void*)OnLegalSkipEvent);

    BindControl(&m_LegalLabel, "lLegal", 1);
    FinishBinding();

    m_pVideoCtrl = new CGuiVideoControl();
    m_pVideoCtrl->InitFromLabel(&m_LegalLabel.m_Rect, &m_LegalLabel);

    SGuiRect rect = m_pVideoCtrl->m_Rect;
    m_pVideoCtrl->SetRect(&rect);

    AddChildControl(m_pVideoCtrl);
    SetControlState(m_pVideoCtrl, 0);

    g_pAppGlobals->m_bLogosFinished = 0;

    if (ReadConfigIniInt("Render", "NoLogos", 0, 0, 1) != 0 ||
        ReadConfigIniInt("Render", "NoMovies", 0, 0, 1) != 0) {
        m_nStage = 8;
    }

    g_InputManager.ResetState();
    AdvanceStage();
}
