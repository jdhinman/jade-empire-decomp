// Function: je_crt_0053e4a0
// Address:  0x0053e4a0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:39:40.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e4a0
/*
 * Notes:
 * Role and Subsystem:
 * CPanelCharSelect2::OnPreviousCharacterButton is a __thiscall GUI button callback in the Jade Empire character selection screen (lti_char_select2, adjacent to LabelArrowLeft / LabelArrowRight / ButtonAccept setup at 0x0053E7A0–0x0053EFA0). When activated, it plays UI navigation sound ID 4 and cycles the character roster backward by one entry.
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CPanelCharSelect2 instance.
 * - pControl ([esp+0x4]): unused originating GUI control pointer from the standard two-argument button callback ABI.
 * - nEventState ([esp+0x8]): signed 32-bit event code; only value 1 (button press/click) triggers the handler.
 * - g_pAppManager (global pointer at 0x0076C924): application manager singleton holding m_pGuiManager (CGuiManager*) at byte offset +0xB4.
 * 
 * Algorithm and Side Effects:
 * 1. Compares nEventState against 1 (`cmp DWORD PTR [esp+0x8], 1`).
 * 2. When equal, loads g_pAppManager->m_pGuiManager (+0xB4) and calls CGuiManager::PlayGuiSound(4) (0x0051BF00).
 * 3. Calls this->CycleCharacter(-1) (0x0053E3C0) to step backward in the playable character list and refresh stats/preview.
 * 
 * Edge Cases and Compiler Codegen:
 * Any event state other than 1 branches straight to `pop esi; ret 0x8` without side effects. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), `cmp [esp+0x8], 1` is hoisted before `push esi; mov esi, ecx; jne` (the compare sets flags before ESI is saved, since `push` and `mov` preserve EFLAGS), preserving `this` in ESI across the global GUI sound call.
 */

#include "je_common.h"

class CGuiManager {
public:
    void PlayGuiSound(int32_t nSoundId);
};

struct CAppManager {
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CPanelCharSelect2 {
public:
    void CycleCharacter(int32_t nDirection);
    void OnPreviousCharacterButton(void* pControl, int32_t nEventState);
};

void CPanelCharSelect2::OnPreviousCharacterButton(void* pControl, int32_t nEventState) {
    (void)pControl;
    if (nEventState == 1) {
        g_pAppManager->m_pGuiManager->PlayGuiSound(4);
        CycleCharacter(-1);
    }
}
