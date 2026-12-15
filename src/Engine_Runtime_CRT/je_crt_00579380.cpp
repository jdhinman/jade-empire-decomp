// Function: je_crt_00579380
// Address:  0x00579380 (411 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:17:08.162Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579380
/*
 * Notes:
 * CGuiShopMenu::~CGuiShopMenu (Engine_Runtime_CRT.cpp / UI subsystem, VA 0x00579380) tears down a large shop/inventory GUI menu panel, deactivates its attached controller, and destroys all embedded UI controls and base class state in reverse declaration order.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiShopMenu*): derives from CGuiMenuBase (size 0xd4, ~CGuiMenuBase at 0x51e490).
 * - Members in declaration order: m_subPanel (+0xd4, 0x54c B), five CGuiLabel controls m_lbl0..m_lbl4 (+0x620..+0xde0, each 0x1f0 B), m_aSlots[10] (+0xfd0, 10 x 0x2c4 B), m_aLabels[10] (+0x2b78, 10 x 0x1f0 B), m_listBox (+0x3ed8, 0x12c B), eight CGuiLabel controls m_lbl5..m_lbl12 (+0x4004..+0x4d94, each 0x1f0 B), m_audioHandle (+0x4f90, 4 B), and m_pController (+0x4f94, CGuiController*).
 * 
 * Algorithm & Codegen Details:
 * - Installs the derived vtable, sets SEH unwind state 18 (0x12), invokes m_pController->SetActive(0) (vtable +0x44), and clears m_pController to NULL.
 * - Unwinds all 18 member sub-objects in reverse order using byte SEH state updates (0x11 down to 0x0) and __ehvec_dtor (0x6b2816) for m_aLabels[10] and m_aSlots[10], then resets SEH state to -1 and invokes ~CGuiMenuBase().
 */

#include "je_common.h"

class CGuiController {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void SetActive(int bActive) = 0;
};

class CGuiMenuBase {
public:
    unsigned char m_pad04[0xd0];

    virtual ~CGuiMenuBase();
};

class CGuiSubPanel {
public:
    unsigned char m_data[0x54c];

    ~CGuiSubPanel();
};

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];

    ~CGuiLabel();
};

class CGuiSlotBase {
public:
    unsigned char m_data[0x2c4];

    ~CGuiSlotBase();
};

class CGuiListBox {
public:
    unsigned char m_data[0x12c];

    ~CGuiListBox();
};

class CGuiAudioHandle {
public:
    int m_nHandle;

    ~CGuiAudioHandle();
};

class CGuiShopMenu : public CGuiMenuBase {
public:
    CGuiSubPanel m_subPanel;
    CGuiLabel m_lbl0;
    CGuiLabel m_lbl1;
    CGuiLabel m_lbl2;
    CGuiLabel m_lbl3;
    CGuiLabel m_lbl4;
    CGuiSlotBase m_aSlots[10];
    CGuiLabel m_aLabels[10];
    CGuiListBox m_listBox;
    CGuiLabel m_lbl5;
    CGuiLabel m_lbl6;
    CGuiLabel m_lbl7;
    CGuiLabel m_lbl8;
    CGuiLabel m_lbl9;
    CGuiLabel m_lbl10;
    CGuiLabel m_lbl11;
    CGuiLabel m_lbl12;
    unsigned char m_pad4f84[0xc];
    CGuiAudioHandle m_audioHandle;
    CGuiController* m_pController;

    virtual ~CGuiShopMenu();
};

CGuiShopMenu::~CGuiShopMenu() {
    m_pController->SetActive(0);
    m_pController = 0;
}
