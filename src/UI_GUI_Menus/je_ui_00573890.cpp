// Function: je_ui_00573890
// Address:  0x00573890 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:08:13.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573890
/*
 * Notes:
 * CGuiActionPanel::HandleButtonPress (0x00573890, 198 bytes) handles confirm/click events on an interactive GUI action panel in Jade Empire's UI subsystem, validating several prerequisite conditions and displaying localized StrRef prompt dialogs before delegating to the default action handler.
 * 
 * Parameters & Key Offsets:
 * - Takes void* pControl and void* pEvent; only processes events equal to (void*)1 (click) or &g_kConfirmEventMarker (0x0075b528).
 * - CGuiActionPanel fields: float m_fThreshold (+0x38c), int m_bCheckPlayerState (+0x1d6c), int m_bAllowOverride (+0x1d70).
 * - Reads CGameApp::m_pObjectManager (+0xa0), int m_bModeFlagA (+0xed4c), and int m_bModeFlagB (+0xed50).
 * - Queries CObjectManager::GetPlayerCharacter() (0x00424700) and checks CPlayerCreature::m_bActive (+0x588).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pEvent is neither click (1) nor the confirm marker.
 * 2. If g_pGameApp->m_bModeFlagB is set and m_bAllowOverride is 0, displays prompt StrRef 0x1FCEA via ShowPromptByStrRef (0x0056fa60) and returns.
 * 3. If m_fThreshold < 1.0f, displays StrRef 0x1FCED when g_pGameApp->m_bModeFlagA is non-zero or 0x1FCEE otherwise, and returns.
 * 4. If m_bCheckPlayerState is non-zero, displays StrRef 0x6D8E if the player character's m_bActive flag is set or 0x6D8F otherwise, and returns.
 * 5. Otherwise invokes ExecuteDefaultAction(pControl, pEvent) (0x00573810).
 * 
 * Codegen Notes:
 * Using `m_fThreshold < 1.0f` emits `fld [esi+0x38c]; fcomp 1.0f; fnstsw ax; test ah, 0x5; jp` to skip the block when >= 1.0f, and writing early `return;` after every `ShowPromptByStrRef` matches the inline `pop esi; ret 0x8` epilogues.
 */

#include "je_common.h"

struct CPlayerCreature {
    uint8_t m_pad00[0x588];
    int m_bActive; // +0x588
};

struct CObjectManager {
    CPlayerCreature* GetPlayerCharacter();
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager; // +0xA0
    uint8_t m_padA4[0xECA8];
    int m_bModeFlagA;                 // +0xED4C
    int m_bModeFlagB;                 // +0xED50
};

extern CGameApp* g_pGameApp;

struct CGuiEventMarker {
    int m_nUnused;
};

extern CGuiEventMarker g_kConfirmEventMarker;

class CGuiActionPanel {
public:
    uint8_t m_pad00[0x38C];
    float m_fThreshold;       // +0x38C
    uint8_t m_pad390[0x19DC];
    int m_bCheckPlayerState;  // +0x1D6C
    int m_bAllowOverride;     // +0x1D70

    void ShowPromptByStrRef(int nStrRef);
    void ExecuteDefaultAction(void* pControl, void* pEvent);
    void HandleButtonPress(void* pControl, void* pEvent);
};

void CGuiActionPanel::HandleButtonPress(void* pControl, void* pEvent) {
    if (pEvent != (void*)1 && pEvent != (void*)&g_kConfirmEventMarker) {
        return;
    }

    if (g_pGameApp->m_bModeFlagB != 0 && m_bAllowOverride == 0) {
        ShowPromptByStrRef(0x1FCEA);
        return;
    }

    if (m_fThreshold < 1.0f) {
        if (g_pGameApp->m_bModeFlagA != 0) {
            ShowPromptByStrRef(0x1FCED);
            return;
        }
        ShowPromptByStrRef(0x1FCEE);
        return;
    }

    if (m_bCheckPlayerState != 0) {
        if (g_pGameApp->m_pObjectManager->GetPlayerCharacter()->m_bActive != 0) {
            ShowPromptByStrRef(0x6D8E);
            return;
        }
        ShowPromptByStrRef(0x6D8F);
        return;
    }

    ExecuteDefaultAction(pControl, pEvent);
}
