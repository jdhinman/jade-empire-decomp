// Function: je_crt_0058b2a0
// Address:  0x0058b2a0 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:21:32.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b2a0
/*
 * Notes:
 * Constructor for the Jade Empire Tutorial GUI panel (CGuiPanelTutorial::CGuiPanelTutorial(int nArg), derived from CGuiPanel). Loads the "tutorial" GUI layout, binds the continue prompt and tutorial image labels, registers dismiss input callbacks, and starts the pulsing alpha animation on the continue prompt.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to CGuiPanelTutorial (size >= 0x898 bytes), returned in EAX.
 * - `nArg` ([esp+0x24], 4 bytes, callee-cleaned via `ret 0x4`): forwarded to CGuiPanel base constructor.
 * - Offset 0x0000: CGuiPanel base class (0xd4 bytes).
 * - Offsets 0x00d4, 0x02c4, 0x04b4, 0x06a4: four embedded CGuiLabel controls (0x1f0 bytes each) — title, body, continue prompt ("LabelContinue"), and image ("LabelImage"). CGuiLabel contains a CGuiPulseEffect subobject at offset 0x54 (overall offset 0x508 for m_lblContinue).
 * - Offset 0x0894: CGuiModalScope (4-byte polymorphic modal input scope guard).
 * 
 * Algorithm & Codegen:
 * Constructs the base CGuiPanel and five embedded members under an 8-state MSVC 7.1 C++ EH frame (states 0..5 for base/members, states 6 and 7 for the two scoped CExoString12 temporaries). Uses scoped locals for CResRef16("tutorial"), CExoString12("LabelContinue"), and CExoString12("LabelImage") so all three share the 16-byte stack slot at [esp+0x10] (sub esp, 0x14) and reload their stack address via `lea` rather than reusing the constructor return register. Registers OnDismissInput for button IDs 7 and 9, finalizes layout, and calls StartPulse(1.0f, 0.3f, 0.01f, 0.5f, 5.0f, 1) on m_lblContinue.m_pulseEffect.
 */

#include "je_common.h"

struct CExoString12 {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
    CExoString12(const char* szText);
    ~CExoString12();
};

struct CResRef16 {
    uint32_t m_resRef[4];
    CResRef16(const char* szName);
};

class CGuiPanel;
typedef void (*GuiInputCallback)(void*);

class CGuiPanel {
public:
    CGuiPanel(int nArg);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef16& resRef);
    void BindControl(void* pControl, const CExoString12& sName, int bRequired);
    void RegisterInputCallback(int nButtonId, CGuiPanel* pTarget, GuiInputCallback pCallback);
    void FinalizeLayout();

    unsigned char m_padBase[0xd0];
};

class CGuiPulseEffect {
public:
    void StartPulse(float fMaxAlpha, float fMinAlpha, float fStep, float fHoldTime, float fPeriod, int bLoop);
};

class CGuiLabel {
public:
    CGuiLabel();
    ~CGuiLabel();

    unsigned char m_pad0[0x54];
    CGuiPulseEffect m_pulseEffect; // 0x54
    unsigned char m_pad55[0x19b];
};

class CGuiModalScope {
public:
    CGuiModalScope();
    virtual ~CGuiModalScope();
};

class CGuiPanelTutorial : public CGuiPanel {
public:
    CGuiPanelTutorial(int nArg);
    virtual ~CGuiPanelTutorial();

    static void OnDismissInput(void* pPanel);

    CGuiLabel m_lblTitle;       // 0x00d4
    CGuiLabel m_lblBody;        // 0x02c4
    CGuiLabel m_lblContinue;    // 0x04b4
    CGuiLabel m_lblImage;       // 0x06a4
    CGuiModalScope m_modalScope;// 0x0894
};

CGuiPanelTutorial::CGuiPanelTutorial(int nArg)
    : CGuiPanel(nArg) {
    {
        CResRef16 res("tutorial");
        LoadLayout(res);
    }
    {
        CExoString12 s("LabelContinue");
        BindControl(&m_lblContinue, s, 1);
    }
    {
        CExoString12 s("LabelImage");
        BindControl(&m_lblImage, s, 1);
    }
    RegisterInputCallback(7, this, OnDismissInput);
    RegisterInputCallback(9, this, OnDismissInput);
    FinalizeLayout();
    m_lblContinue.m_pulseEffect.StartPulse(1.0f, 0.3f, 0.01f, 0.5f, 5.0f, 1);
}
