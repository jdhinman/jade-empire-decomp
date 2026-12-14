// Function: je_game_004adf40
// Address:  0x004adf40 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:18.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004adf40
/*
 * Notes:
 * GetServerSubsystem (0x004adf40, 18 bytes) returns the server subsystem pointer stored at offset +0x124 of the active CServerExoApp instance accessed through g_pAppManager.
 * 
 * Parameters & Key Globals:
 * - Takes no arguments (__cdecl returning void*).
 * - g_pAppManager (0x0076c924): Global application manager holding CServerExoApp* at offset +0xa0.
 * - CServerExoApp::m_pSubsystem (+0x124, void*): Subsystem pointer returned directly to the caller.
 * 
 * Algorithm & Side Effects:
 * 1. Loads g_pAppManager into eax, dereferences m_pServerExoApp (+0xa0) into ecx, and loads m_pSubsystem (+0x124) into eax.
 * 2. Pure read-only accessor with no side effects.
 * 
 * Compiler & Codegen Notes:
 * - Leaf 4-instruction function with zero stack frame and no callee-saved registers.
 */

#include "je_common.h"

struct CServerExoApp {
    unsigned char m_pad00[0x124];
    void* m_pSubsystem;
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

void* __cdecl GetServerSubsystem() {
    return g_pAppManager->m_pServerExoApp->m_pSubsystem;
}
