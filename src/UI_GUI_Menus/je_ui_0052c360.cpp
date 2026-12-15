// Function: je_ui_0052c360
// Address:  0x0052c360 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:13:34.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c360
/*
 * Notes:
 * Subsystem & Role:
 * UI menu selection handler in UI_GUI_Menus.cpp (CGuiMainMenu::OnSelectOption, __thiscall, 1 stack argument). Invoked whenever the highlighted menu entry changes during keyboard, gamepad, or pointer navigation.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiMainMenu instance; offset +0x6A0 embeds CGuiTextLabel m_HelpLabel displaying the description for the highlighted option.
 * - nOptionIndex (stack +0x4): Signed 32-bit zero-based index into g_aMenuOptions (48-byte / 0x30 stride entries; offset +0x00 holds uint32_t m_nHelpStrRef, a dialog.tlk StrRef).
 * - Globals: g_nMenuOptionCount (initialized to 9) bounds the table; g_pAppManager->m_pGuiSoundManager (+0xB4) provides GUI sound playback.
 * 
 * Algorithm & Side Effects:
 * 1. Validates 0 <= nOptionIndex < g_nMenuOptionCount; out-of-range indices return immediately with no side effects.
 * 2. Plays GUI sound ID 4 (menu selection highlight click) via CGuiSoundManager::PlayGuiSound(4).
 * 3. Reads g_aMenuOptions[nOptionIndex].m_nHelpStrRef and updates m_HelpLabel via CGuiTextLabel::SetTextByStrRef to resolve and display the TLK text.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves nOptionIndex in ESI and this in EDI across PlayGuiSound, computes the 0x30 stride with LEA (esi + esi*2) + SHL 4, and passes &m_HelpLabel via LEA ECX, [EDI+0x6A0].
 */

#include "je_common.h"

struct CGuiSoundManager {
    void PlayGuiSound(signed char nSoundIndex);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiSoundManager* m_pGuiSoundManager;
};

struct CGuiTextLabel {
    void SetTextByStrRef(uint32_t nStrRef);
};

struct CGuiMenuOptionEntry {
    uint32_t m_nHelpStrRef;
    unsigned char m_pad04[0x2c];
};

extern int g_nMenuOptionCount;
extern CGuiMenuOptionEntry g_aMenuOptions[];
extern CAppManager* g_pAppManager;

class CGuiMainMenu {
public:
    unsigned char m_pad00[0x6a0];
    CGuiTextLabel m_HelpLabel;

    void OnSelectOption(int nOptionIndex);
};

void CGuiMainMenu::OnSelectOption(int nOptionIndex) {
    if (nOptionIndex >= 0 && nOptionIndex < g_nMenuOptionCount) {
        g_pAppManager->m_pGuiSoundManager->PlayGuiSound(4);
        m_HelpLabel.SetTextByStrRef(g_aMenuOptions[nOptionIndex].m_nHelpStrRef);
    }
}
