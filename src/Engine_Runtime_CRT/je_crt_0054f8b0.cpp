// Function: je_crt_0054f8b0
// Address:  0x0054f8b0 (382 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:36:35.754Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054f8b0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiFreeTargetMode::CGuiFreeTargetMode(void* pParent) is the constructor for the Free Target Mode HUD overlay panel in Engine_Runtime_CRT.cpp (ret 0x4, returning this in EAX). It initializes its CGuiPanel base class and four CGuiLabel subcontrols, loads the "FreeTargetMode" GUI layout resource, binds the labels to their named GUI widgets, and finalizes panel setup.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CGuiFreeTargetMode* inheriting CGuiPanel (0xd4 bytes, virtual destructor -> EH state 0).
 * - pParent ([esp+4]): Parent GUI container/manager forwarded to CGuiPanel(pParent).
 * - Member CGuiLabel subcontrols (each 0x1f0 / 496 bytes, non-trivial constructor/destructor -> EH states 1..4):
 *   - +0x0d4: m_lblText (bound to "LabelText")
 *   - +0x2c4: m_lblExit (bound to "lExit")
 *   - +0x4b4: m_lblTextShadow (bound to "labeltexts")
 *   - +0x6a4: m_lblExitShadow (bound to "lexits")
 * 
 * Algorithm & Side Effects:
 * 1. Constructs CGuiPanel(pParent), installs CGuiFreeTargetMode vtable, and default-constructs all four CGuiLabel members.
 * 2. Calls LoadGuiResource("FreeTargetMode") via implicit const char* -> CResRefEx conversion.
 * 3. Calls BindControl(&member, name, 1) for each of the four labels via implicit const char* -> CExoStringEx temporaries (EH states 5..8), destroying each temporary immediately after binding.
 * 4. Calls FinalizePanel() to complete layout/visibility initialization.
 * 
 * Compiler Notes:
 * MSVC 7.1 /O2 /EHsc overlays the 16-byte CResRefEx temporary and all four 12-byte CExoStringEx temporaries into the same 20-byte local frame without emitting a /GS stack cookie (which a named local CResRefEx would trigger), and implicit conversion produces the exact lea ecx,[esp+0x14] register phase across all 103 instructions.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoStringEx(const char* sText);
    ~CExoStringEx();
};

struct CResRefEx {
    char m_resRef[16];

    CResRefEx(const char* sResRef);
};

class CGuiLabel {
public:
    unsigned char m_pad00[0x1f0];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiPanel {
public:
    unsigned char m_pad04[0xd0];

    CGuiPanel(void* pParent);
    virtual ~CGuiPanel();

    void LoadGuiResource(const CResRefEx& resRef);
    void BindControl(CGuiLabel* pLabel, const CExoStringEx& sControlName, int bRequired);
    void FinalizePanel();
};

class CGuiFreeTargetMode : public CGuiPanel {
public:
    CGuiLabel m_lblText;
    CGuiLabel m_lblExit;
    CGuiLabel m_lblTextShadow;
    CGuiLabel m_lblExitShadow;

    CGuiFreeTargetMode(void* pParent);
};

CGuiFreeTargetMode::CGuiFreeTargetMode(void* pParent)
    : CGuiPanel(pParent)
{
    LoadGuiResource("FreeTargetMode");
    BindControl(&m_lblText, "LabelText", 1);
    BindControl(&m_lblExit, "lExit", 1);
    BindControl(&m_lblTextShadow, "labeltexts", 1);
    BindControl(&m_lblExitShadow, "lexits", 1);
    FinalizePanel();
}
