// Function: je_crt_0054f720
// Address:  0x0054f720 (398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:04:06.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054f720
/*
 * Notes:
 * CGuiFocusModeMenu::CGuiFocusModeMenu (Engine_Runtime_CRT.cpp / UI subsystem, VA 0x0054f720) constructs the Focus Mode HUD overlay menu, loads its "e3focusmode" GUI layout resource, and binds four text label controls to their named layout elements.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiFocusModeMenu*): derives from CGuiMenuBase (size 0xd4), followed by five 0x1f0-byte CGuiLabel members: m_lblLabelText (+0xd4), m_lblLabelTextShadow (+0x2c4), m_lblExtra (+0x4b4), m_lblYText (+0x6a4), and m_lblYTextShadow (+0x894).
 * - pManager (CGuiManager*): forwarded to CGuiMenuBase(pManager).
 * 
 * Algorithm & Codegen Details:
 * - Installs the derived vtable after base construction and default-constructs all five CGuiLabel controls sequentially with MSVC 7.1 SEH unwind states 0..5.
 * - Loads the layout via LoadGuiLayout(resLayout) using a scoped CGuiResRef("e3focusmode") (no /GS cookie since the 16-byte struct is word-aligned without a char array >= 5 bytes).
 * - Binds m_lblLabelText ("LabelText"), m_lblYText ("lYText"), m_lblLabelTextShadow ("labeltexts"), and m_lblYTextShadow ("lytexts") via BindControl(&ctrl, sName, 1) using scoped CGuiString locals (SEH states 6..9, returning to state 5 on destruction), then calls FinalizeBindings().
 */

#include "je_common.h"

class CGuiManager;

class CGuiResRef {
public:
    unsigned int m_words[4];

    CGuiResRef(const char* sName);
};

class CGuiString {
public:
    unsigned int m_words[3];

    CGuiString(const char* sText);
    ~CGuiString();
};

class CGuiLabel {
public:
    unsigned int m_data[0x1f0 / 4];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiMenuBase {
public:
    unsigned int m_pad04[(0xd4 - 4) / 4];

    CGuiMenuBase(CGuiManager* pManager);
    virtual ~CGuiMenuBase();

    void LoadGuiLayout(const CGuiResRef& resLayout);
    void BindControl(CGuiLabel* pControl, const CGuiString& sName, int bRequired);
    void FinalizeBindings();
};

class CGuiFocusModeMenu : public CGuiMenuBase {
public:
    CGuiLabel m_lblLabelText;
    CGuiLabel m_lblLabelTextShadow;
    CGuiLabel m_lblExtra;
    CGuiLabel m_lblYText;
    CGuiLabel m_lblYTextShadow;

    CGuiFocusModeMenu(CGuiManager* pManager);
    virtual ~CGuiFocusModeMenu();
};

CGuiFocusModeMenu::CGuiFocusModeMenu(CGuiManager* pManager)
    : CGuiMenuBase(pManager)
{
    {
        CGuiResRef resLayout("e3focusmode");
        LoadGuiLayout(resLayout);
    }
    {
        CGuiString sName("LabelText");
        BindControl(&m_lblLabelText, sName, 1);
    }
    {
        CGuiString sName("lYText");
        BindControl(&m_lblYText, sName, 1);
    }
    {
        CGuiString sName("labeltexts");
        BindControl(&m_lblLabelTextShadow, sName, 1);
    }
    {
        CGuiString sName("lytexts");
        BindControl(&m_lblYTextShadow, sName, 1);
    }
    FinalizeBindings();
}
