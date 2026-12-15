// Function: je_crt_0058a3f0
// Address:  0x0058a3f0 (294 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:33:25.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a3f0
/*
 * Notes:
 * Subsystem & Role: Aurora GUI screen destructor for CGuiStatusScreen (derived from CGuiScreenBase), tearing down screen controls and optionally triggering a fade transition on the underlying background panel.
 * 
 * Parameters & Layout: __thiscall destructor with no stack arguments. Base class CGuiScreenBase (size 0xD4) stores a CGuiManager* at +0x28. Derived members are packed contiguously with zero padding: CGuiLabel m_headerLabel (+0xD4, 0x1F0 B), CGuiListBox m_listBox (+0x2C4, 0x54C B), CGuiLabel m_slotLabels[4] (+0x810, 4*0x1F0 B), CGuiLabel m_valueLabels[4] (+0xFD0, 4*0x1F0 B), CGuiButton m_actionButton (+0x1790, 0x2C4 B), CGuiEntryArray m_entries (+0x1A54, 0x0C B), CExoArrayList<uint32_t> m_indices (+0x1A60, 0x0C B), and int32_t m_bFadeOnClose (+0x1A6C).
 * 
 * Algorithm & Side Effects:
 * Calls ReleaseResources(), then queries m_pGuiManager->GetContext()->m_pBackgroundPanel (+0x6C). If non-null, calls vtable+0x7C SetVisible(1); if m_bFadeOnClose is non-zero, calls StartFade(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, 0) on the background panel's fade controller at +0x80. Finally unwinds all seven members in reverse declaration order and invokes ~CGuiScreenBase().
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) initializes EH state to 7, inlines ~CExoArrayList<uint32_t> as a null-checked operator delete[], and emits __ehvec_dtor calls for both 4-element CGuiLabel arrays before unwinding the base class at state -1.
 */

#include "je_common.h"

class CGuiFadeController {
public:
    void StartFade(float fStartAlpha, float fEndAlpha, float fStep, float fMid, float fDuration, int32_t nMode);
};

class CGuiBackgroundPanel {
public:
    virtual void Unused0() {}
    virtual void Unused1() {}
    virtual void Unused2() {}
    virtual void Unused3() {}
    virtual void Unused4() {}
    virtual void Unused5() {}
    virtual void Unused6() {}
    virtual void Unused7() {}
    virtual void Unused8() {}
    virtual void Unused9() {}
    virtual void Unused10() {}
    virtual void Unused11() {}
    virtual void Unused12() {}
    virtual void Unused13() {}
    virtual void Unused14() {}
    virtual void Unused15() {}
    virtual void Unused16() {}
    virtual void Unused17() {}
    virtual void Unused18() {}
    virtual void Unused19() {}
    virtual void Unused20() {}
    virtual void Unused21() {}
    virtual void Unused22() {}
    virtual void Unused23() {}
    virtual void Unused24() {}
    virtual void Unused25() {}
    virtual void Unused26() {}
    virtual void Unused27() {}
    virtual void Unused28() {}
    virtual void Unused29() {}
    virtual void Unused30() {}
    virtual void SetVisible(int32_t bVisible) = 0;

    uint8_t m_pad04[0x7c];
    CGuiFadeController m_fadeController;
};

struct CGuiContext {
    uint8_t m_pad00[0x6c];
    CGuiBackgroundPanel* m_pBackgroundPanel;
};

class CGuiManager {
public:
    virtual CGuiContext* GetContext() = 0;
};

class CGuiLabel {
public:
    CGuiLabel();
    ~CGuiLabel();

    uint8_t m_pad[0x1f0];
};

class CGuiListBox {
public:
    CGuiListBox();
    ~CGuiListBox();

    uint8_t m_pad[0x54c];
};

class CGuiButton {
public:
    CGuiButton();
    ~CGuiButton();

    uint8_t m_pad[0x2c4];
};

class CGuiEntryArray {
public:
    CGuiEntryArray();
    ~CGuiEntryArray();

    void* m_pElements;
    int32_t m_nNum;
    int32_t m_nAllocSize;
};

template <typename T>
class CExoArrayList {
public:
    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nAllocSize;
};

class CGuiScreenBase {
public:
    virtual ~CGuiScreenBase();

    uint8_t m_pad04[0x24];
    CGuiManager* m_pGuiManager;
    uint8_t m_pad2c[0xa8];
};

class CGuiStatusScreen : public CGuiScreenBase {
public:
    virtual ~CGuiStatusScreen();

    void ReleaseResources();

    CGuiLabel m_headerLabel;
    CGuiListBox m_listBox;
    CGuiLabel m_slotLabels[4];
    CGuiLabel m_valueLabels[4];
    CGuiButton m_actionButton;
    CGuiEntryArray m_entries;
    CExoArrayList<uint32_t> m_indices;
    int32_t m_bFadeOnClose;
};

CGuiStatusScreen::~CGuiStatusScreen() {
    ReleaseResources();
    CGuiBackgroundPanel* pBackground = m_pGuiManager->GetContext()->m_pBackgroundPanel;
    if (pBackground) {
        pBackground->SetVisible(1);
        if (m_bFadeOnClose) {
            pBackground->m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, 0);
        }
    }
}
