// Function: je_crt_0055f190
// Address:  0x0055f190 (776 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:37:55.990Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f190
/*
 * Notes:
 * Role & Subsystem:
 * CGuiCharacterPanel::~CGuiCharacterPanel is the virtual destructor of a BioWare Aurora Engine GUI panel subclass (Engine_Runtime_CRT.cpp / UI subsystem) derived from CGuiPanel. It tears down active tooltip and drag-drop registrations owned by the GUI subsystem before running reverse-order member destruction across 38 embedded child UI controls and the CGuiPanel base destructor.
 * 
 * Parameters & Key Struct Layout:
 * - __thiscall destructor taking `this` in ECX (saved into ESI and spilled at [esp+0x4] for SEH unwind cleanup).
 * - CGuiPanel base class (size 0xd4) stores CGuiManager* m_pGuiManager at +0x28; virtual CGuiManager::GetGameContext() (+0x00) returns CGameContext*, whose CGuiSubsystem* (+0x8c) holds CGuiTooltip* at +0x9c and CGuiDragDropController* at +0x17c.
 * - Embedded derived member layout: CGuiLabel at +0x00d4 (size 0x1f0), three CGuiButton controls at +0x02c4/+0x0578/+0x082c (size 0x2b4 each), thirty individual CGuiLabel controls from +0x0ae0 through +0x4310 (stride 0x1f0), three CGuiListBox controls at +0x4500/+0x47c4/+0x4a88 (size 0x2c4 each), 0x28 bytes of scalar state, and a CExoString at +0x4d74.
 * 
 * Algorithm & Side Effects:
 * 1. Installs the CGuiCharacterPanel vtable and sets initial SEH unwind state to 0x26 (38).
 * 2. Checks if the global GUI subsystem has a non-null tooltip pointer (+0x9c); if so, calls Dismiss() to close any active tooltip owned by this panel.
 * 3. Checks if the GUI subsystem has a non-null drag-drop controller (+0x17c); if so, calls UnregisterPanel(this) to detach this panel from drag-drop tracking.
 * 4. Destroys m_sCurrentTag (+0x4d74), the 3 list boxes, 30 stat labels, 3 tab buttons, the title label, and finally invokes CGuiPanel::~CGuiPanel() after transitioning the SEH state to -1.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /EHsc) emits 39 SEH state transitions (0x26 down to 0x0, then -1). Caching pTooltip in a local reproduces `mov eax, [ecx+0x9c]; test eax, eax` while splitting `CGameContext* pCtx = m_pGuiManager->GetGameContext();` inside the second branch keeps `cmp DWORD PTR [eax+0x17c], 0` and sinks `push esi` after `mov ecx, [eax+0x17c]`.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    ~CExoString();
};

struct CGuiLabel {
    unsigned char m_data[0x1f0];
    ~CGuiLabel();
};

struct CGuiButton {
    unsigned char m_data[0x2b4];
    ~CGuiButton();
};

struct CGuiListBox {
    unsigned char m_data[0x2c4];
    ~CGuiListBox();
};

struct CGuiTooltip {
    void Dismiss();
};

struct CGuiPanel;

struct CGuiDragDropController {
    void UnregisterPanel(CGuiPanel* pPanel);
};

struct CGuiSubsystem {
    unsigned char m_pad00[0x9c];
    CGuiTooltip* m_pTooltip; // +0x9c
    unsigned char m_padA0[0xdc];
    CGuiDragDropController* m_pDragDrop; // +0x17c
};

struct CGameContext {
    unsigned char m_pad00[0x8c];
    CGuiSubsystem* m_pGuiSubsystem; // +0x8c
};

struct CGuiManager {
    virtual CGameContext* GetGameContext(); // +0x00
};

struct CGuiPanel {
    unsigned char m_pad04[0x24];
    CGuiManager* m_pGuiManager; // +0x28
    unsigned char m_pad2C[0xa8];

    virtual ~CGuiPanel();
};

struct CGuiCharacterPanel : public CGuiPanel {
    CGuiLabel m_lblTitle;         // +0x00d4
    CGuiButton m_btnTab0;         // +0x02c4
    CGuiButton m_btnTab1;         // +0x0578
    CGuiButton m_btnTab2;         // +0x082c
    CGuiLabel m_lblStat00;        // +0x0ae0
    CGuiLabel m_lblStat01;        // +0x0cd0
    CGuiLabel m_lblStat02;        // +0x0ec0
    CGuiLabel m_lblStat03;        // +0x10b0
    CGuiLabel m_lblStat04;        // +0x12a0
    CGuiLabel m_lblStat05;        // +0x1490
    CGuiLabel m_lblStat06;        // +0x1680
    CGuiLabel m_lblStat07;        // +0x1870
    CGuiLabel m_lblStat08;        // +0x1a60
    CGuiLabel m_lblStat09;        // +0x1c50
    CGuiLabel m_lblStat10;        // +0x1e40
    CGuiLabel m_lblStat11;        // +0x2030
    CGuiLabel m_lblStat12;        // +0x2220
    CGuiLabel m_lblStat13;        // +0x2410
    CGuiLabel m_lblStat14;        // +0x2600
    CGuiLabel m_lblStat15;        // +0x27f0
    CGuiLabel m_lblStat16;        // +0x29e0
    CGuiLabel m_lblStat17;        // +0x2bd0
    CGuiLabel m_lblStat18;        // +0x2dc0
    CGuiLabel m_lblStat19;        // +0x2fb0
    CGuiLabel m_lblStat20;        // +0x31a0
    CGuiLabel m_lblStat21;        // +0x3390
    CGuiLabel m_lblStat22;        // +0x3580
    CGuiLabel m_lblStat23;        // +0x3770
    CGuiLabel m_lblStat24;        // +0x3960
    CGuiLabel m_lblStat25;        // +0x3b50
    CGuiLabel m_lblStat26;        // +0x3d40
    CGuiLabel m_lblStat27;        // +0x3f30
    CGuiLabel m_lblStat28;        // +0x4120
    CGuiLabel m_lblStat29;        // +0x4310
    CGuiListBox m_lstPrimary;     // +0x4500
    CGuiListBox m_lstSecondary;   // +0x47c4
    CGuiListBox m_lstTertiary;    // +0x4a88
    unsigned char m_pad4D4C[0x28];
    CExoString m_sCurrentTag;     // +0x4d74

    virtual ~CGuiCharacterPanel();
};

CGuiCharacterPanel::~CGuiCharacterPanel() {
    CGuiTooltip* pTooltip = m_pGuiManager->GetGameContext()->m_pGuiSubsystem->m_pTooltip;
    if (pTooltip != 0) {
        m_pGuiManager->GetGameContext()->m_pGuiSubsystem->m_pTooltip->Dismiss();
    }
    if (m_pGuiManager->GetGameContext()->m_pGuiSubsystem->m_pDragDrop != 0) {
        CGameContext* pCtx = m_pGuiManager->GetGameContext();
        pCtx->m_pGuiSubsystem->m_pDragDrop->UnregisterPanel(this);
    }
}
