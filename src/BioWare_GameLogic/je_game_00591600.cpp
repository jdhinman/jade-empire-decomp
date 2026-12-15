// Function: je_game_00591600
// Address:  0x00591600 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:14:10.097Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591600
/*
 * Notes:
 * Destructor for CGuiMinigameSpecials (BioWare Aurora UI panel loaded from "lti_mgspecials"), rendering the Dragonfly shooting minigame HUD overlay for special-attack slots and current/high scores.
 * 
 * Class layout (0x1434 bytes destroyed):
 * - 0x000: CGuiPanel base class (0xd4 bytes).
 * - 0x0d4: CGuiLabel m_aSpecialLabels[3] ("LabelSpecial0".."LabelSpecial2", 3 x 0x1f0 bytes).
 * - 0x6a4: CGuiLabel m_lblName ("LabelName").
 * - 0x894: CGuiLabel m_lblHigh ("LabelHigh").
 * - 0xa84: CGuiLabel m_lblHighShadow ("LabelHighS").
 * - 0xc74: CGuiLabel m_lblScoreHigh ("LabelScoreH").
 * - 0xe64: CGuiLabel m_lblScoreHighShadow ("LabelScoreHS").
 * - 0x1054: CGuiLabel m_lblScore ("LabelScore").
 * - 0x1244: CGuiLabel m_lblScoreShadow ("LabelScoreS").
 * 
 * Algorithm & codegen: Takes `this` in ECX (__thiscall, 0 stack args) and installs an MSVC 7.1 /EHsc SEH unwind frame (states 7 down to 0, then -1). Destroys the seven CGuiLabel fields in reverse order, runs __ehvec_dtor (count=3, size=0x1f0) on m_aSpecialLabels, then calls ~CGuiPanel(). Because the destructor body is empty (compiler-generated, invoked from the scalar deleting destructor), no derived vtable store is emitted before teardown. Modding "lti_mgspecials" requires keeping all 10 control names intact.
 */

#include "je_common.h"

class CGuiPanel {
public:
    ~CGuiPanel();
    unsigned char m_panelData[0xd4];
};

class CGuiLabel {
public:
    ~CGuiLabel();
    unsigned char m_labelData[0x1f0];
};

class CGuiMinigameSpecials : public CGuiPanel {
public:
    ~CGuiMinigameSpecials();

    CGuiLabel m_aSpecialLabels[3];
    CGuiLabel m_lblName;
    CGuiLabel m_lblHigh;
    CGuiLabel m_lblHighShadow;
    CGuiLabel m_lblScoreHigh;
    CGuiLabel m_lblScoreHighShadow;
    CGuiLabel m_lblScore;
    CGuiLabel m_lblScoreShadow;
};

CGuiMinigameSpecials::~CGuiMinigameSpecials() {
}
