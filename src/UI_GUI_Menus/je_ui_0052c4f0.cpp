// Function: je_ui_0052c4f0
// Address:  0x0052c4f0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:29.034Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c4f0
/*
 * Notes:
 * Subsystem & Role:
 * UI options/game state setter SetGlobalDifficultyLevel in UI_GUI_Menus.cpp. Synchronizes a global integer setting (at 0x0076CBD8) with the corresponding field on the active CGameWorld instance (g_pAppManager->m_pGameWorld->m_nDifficultyLevel at +0x320).
 * 
 * Parameters & Key Offsets:
 * - nLevel ([esp+0x04]): int value written to both globals.
 * - g_nDifficultyLevel (0x0076CBD8): global cached setting.
 * - g_pAppManager->m_pGameWorld (+0xA0) -> m_nDifficultyLevel (+0x320): active world copy.
 * 
 * Algorithm & Side Effects:
 * 1. Loads nLevel into EAX and g_pAppManager into ECX.
 * 2. Stores EAX into g_nDifficultyLevel and into g_pAppManager->m_pGameWorld->m_nDifficultyLevel, then returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 6 instructions of the MSVC 7.1 /O2 __cdecl dual-store setter cleanly.
 */

struct CGameWorld {
    unsigned char m_pad00[0x320];
    int m_nDifficultyLevel;
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pGameWorld;
};

extern CAppManager* g_pAppManager;
extern int g_nDifficultyLevel;

void __cdecl SetGlobalDifficultyLevel(int nLevel) {
    g_nDifficultyLevel = nLevel;
    g_pAppManager->m_pGameWorld->m_nDifficultyLevel = nLevel;
}
