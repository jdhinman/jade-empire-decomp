// Function: je_ui_005737e0
// Address:  0x005737e0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:58:14.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005737e0
/*
 * Notes:
 * CGuiMenuPanel::OnControlEvent (0x005737E0, UI_GUI_Menus.cpp) is a __thiscall UI event callback on a menu panel that reacts to two specific event/sender codes by playing the confirmation GUI sound effect and refreshing the panel's displayed items.
 * 
 * Layout & Parameters:
 * - ECX: CGuiMenuPanel* this.
 * - [esp+0x4]: int nControlId (unused by this handler; still part of the 2-argument callback ABI, callee-cleaned via ret 0x8).
 * - [esp+0x8]: int nEventCode (tested against 1 and the address of a global event/control sentinel at 0x0075B528).
 * - Globals: g_pAppManager (0x0076C924), whose member m_pGuiAudio at +0xB4 provides PlayGuiSound(int8_t) at 0x0051BF00.
 * 
 * Behavior & Side Effects:
 * - If nEventCode equals 1 or matches the global sentinel address, invokes g_pAppManager->m_pGuiAudio->PlayGuiSound(1) (which dispatches GUI SFX index 1 to the sound manager at 0x0066F2F0) and then calls this->RefreshItems() at 0x00571CB0 to rebuild the panel's list entries.
 * - For all other event codes, returns immediately without side effects.
 * 
 * Codegen Notes:
 * - MSVC 7.1 /O2 loads nEventCode into EAX before saving ESI, short-circuits on cmp eax, 1; je, falls through to cmp eax, <addr>; jne epilogue, and preserves this in ESI across the audio call before calling RefreshItems().
 */

class CGuiAudioManager {
public:
    void PlayGuiSound(int8_t nSoundIndex);
};

class CAppManager {
public:
    uint8_t m_pad000[0xB4];
    CGuiAudioManager* m_pGuiAudio;
};

extern CAppManager* g_pAppManager;
extern int g_cConfirmEventTag;

class CGuiMenuPanel {
public:
    void RefreshItems();
    void OnControlEvent(int nControlId, int nEventCode);
};

void CGuiMenuPanel::OnControlEvent(int nControlId, int nEventCode) {
    if (nEventCode == 1 || nEventCode == reinterpret_cast<int>(&g_cConfirmEventTag)) {
        g_pAppManager->m_pGuiAudio->PlayGuiSound(1);
        RefreshItems();
    }
}
