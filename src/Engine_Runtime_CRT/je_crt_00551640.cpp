// Function: je_crt_00551640
// Address:  0x00551640 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:14:25.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551640
/*
 * Notes:
 * Destructor for the Jade Empire Focus Stat GUI panel (CGuiPanelFocusStat::~CGuiPanelFocusStat, derived from CGuiPanel). This panel manages the character Focus statistics screen ("focusstat" layout) and its optional child effects subpanel ("focuseffects").
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to CGuiPanelFocusStat (size >= 0x1490 bytes).
 * - Offset 0x0000: CGuiPanel base class (0xd4 bytes, destroyed last via virtual base destructor).
 * - Offset 0x00d4: CGuiModalScope (4-byte polymorphic scope guard that decrements the global modal refcount).
 * - Offsets 0x00d8, 0x04f4, 0x06fc, 0x08ec, 0x0adc, 0x0ccc, 0x0ebc, 0x10ac, 0x129c: nine embedded CGuiLabel controls (0x1f0 bytes each) corresponding to title, stat title, current focus, button prompts, and D-pad hint labels.
 * - Offset 0x02c8: embedded CGuiProgressBar control (0x22c bytes) for the focus meter ("pbFocus").
 * - Offsets 0x06ec (12-byte dynamic control array) and 0x06f8 (4-byte control array pointer): dynamically allocated arrays of polymorphic stat button and stat number label controls ("bStat" / "LabelStatNum").
 * - Offset 0x148c: CGuiPanel* pointer to the optional "focuseffects" child panel.
 * 
 * Algorithm & Codegen:
 * The destructor installs the CGuiPanelFocusStat vtable and sets up a 14-state MSVC C++ EH unwind frame (states 0x0d down to -1). In the body (state 0x0d), it deletes m_pFocusEffectsPanel via its scalar deleting destructor if non-null and clears the pointer to NULL. It then unwinds all embedded members in reverse declaration order, inlining vector delete[] (checking the pre-array element count cookie at [ptr-4] to dispatch virtual vector deleting destructor flag 3 or raw operator delete) for the two dynamic control arrays before invoking CGuiPanel::~CGuiPanel().
 */

#include "je_common.h"

class CGuiPanel {
public:
    virtual ~CGuiPanel();
    unsigned char m_padBase[0xd0];
};

class CGuiModalScope {
public:
    virtual ~CGuiModalScope();
};

class CGuiLabel {
public:
    ~CGuiLabel();
    unsigned char m_padLabel[0x1f0];
};

class CGuiProgressBar {
public:
    ~CGuiProgressBar();
    unsigned char m_padProgress[0x22c];
};

class CGuiStatControl {
public:
    virtual ~CGuiStatControl();
};

template <class T>
struct CGuiControlArray {
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    ~CGuiControlArray() {
        delete[] m_pElements;
    }
};

template <class T>
struct CGuiControlArrayPtr {
    T* m_pElements;

    ~CGuiControlArrayPtr() {
        delete[] m_pElements;
    }
};

class CGuiPanelFocusStat : public CGuiPanel {
public:
    virtual ~CGuiPanelFocusStat();

    CGuiModalScope m_modalScope;                    // 0x00d4
    CGuiLabel m_lblTitle;                           // 0x00d8
    CGuiProgressBar m_pbFocus;                      // 0x02c8
    CGuiLabel m_lblStatTitle;                       // 0x04f4
    int m_nSelectedStat;                            // 0x06e4
    int m_nStatCount;                               // 0x06e8
    CGuiControlArray<CGuiStatControl> m_statButtons;    // 0x06ec
    CGuiControlArrayPtr<CGuiStatControl> m_statLabels;  // 0x06f8
    CGuiLabel m_lblCurFocus;                        // 0x06fc
    CGuiLabel m_lblBText;                           // 0x08ec
    CGuiLabel m_lblAText;                           // 0x0adc
    CGuiLabel m_lblDPad;                            // 0x0ccc
    CGuiLabel m_lblDPadText;                        // 0x0ebc
    CGuiLabel m_lblHintPrimary;                     // 0x10ac
    CGuiLabel m_lblHintSecondary;                   // 0x129c
    CGuiPanel* m_pFocusEffectsPanel;                // 0x148c
};

CGuiPanelFocusStat::~CGuiPanelFocusStat() {
    delete m_pFocusEffectsPanel;
    m_pFocusEffectsPanel = 0;
}
