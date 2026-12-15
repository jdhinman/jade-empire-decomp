// Function: je_crt_00569700
// Address:  0x00569700 (383 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:38:59.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569700
/*
 * Notes:
 * Destructor for CGuiMasterImportPanel (Jade Master character import panel backed by the 'lti_master' GUI layout), invoked by its scalar deleting destructor in vtable 0x6fe4f0.
 * 
 * Parameters & Layout:
 * - `this` (ECX): CGuiMasterImportPanel* (derived from CGuiPanel, base size 0xD4).
 * - Embedded GUI widget members in construction order:
 *   - +0x00D4 m_lTitle, +0x02C4 m_lInstructions (CGuiLabel, 0x1F0 B each)
 *   - +0x04B4 m_lbGames (CGuiListBox, 0x54C B)
 *   - +0x0A00 m_bAccept, +0x0CC4 m_bCancel, +0x0F88 m_bStyles (CGuiButton, 0x2C4 B each)
 *   - +0x124C..+0x2B7C: 14 CGuiLabel stat fields (m_lBody, m_lHealth, m_lSpirit, m_lChi, m_lMind, m_lFocus, m_lBodyStat, m_lHealthStat, m_lSpiritStat, m_lChiStat, m_lMindStat, m_lFocusStat, m_lAlignment, m_lSilver), 0x1F0 B each.
 * 
 * Algorithm & Codegen:
 * - Installs an SEH frame (fs:[0]) with unwind state 0x13 and steps through 0x12..0x00 while destroying each widget in reverse order (m_lSilver down to m_lTitle).
 * - Sets unwind state to -1, calls CGuiPanel::~CGuiPanel() on `this`, restores fs:[0], and returns.
 * - As an implicitly-generated destructor with no user body, MSVC 7.1 omits writing the derived vtable pointer before subobject teardown, matching all 77 instructions.
 */

#include "je_common.h"

class CGuiPanel {
public:
    ~CGuiPanel();
    unsigned char m_pad00[0xd4];
};

class CGuiLabel {
public:
    ~CGuiLabel();
    unsigned char m_pad00[0x1f0];
};

class CGuiListBox {
public:
    ~CGuiListBox();
    unsigned char m_pad00[0x54c];
};

class CGuiButton {
public:
    ~CGuiButton();
    unsigned char m_pad00[0x2c4];
};

class CGuiMasterImportPanel : public CGuiPanel {
public:
    ~CGuiMasterImportPanel();

    CGuiLabel   m_lTitle;
    CGuiLabel   m_lInstructions;
    CGuiListBox m_lbGames;
    CGuiButton  m_bAccept;
    CGuiButton  m_bCancel;
    CGuiButton  m_bStyles;
    CGuiLabel   m_lBody;
    CGuiLabel   m_lHealth;
    CGuiLabel   m_lSpirit;
    CGuiLabel   m_lChi;
    CGuiLabel   m_lMind;
    CGuiLabel   m_lFocus;
    CGuiLabel   m_lBodyStat;
    CGuiLabel   m_lHealthStat;
    CGuiLabel   m_lSpiritStat;
    CGuiLabel   m_lChiStat;
    CGuiLabel   m_lMindStat;
    CGuiLabel   m_lFocusStat;
    CGuiLabel   m_lAlignment;
    CGuiLabel   m_lSilver;
};

CGuiMasterImportPanel::~CGuiMasterImportPanel() {
}
