// Function: je_game_00590a50
// Address:  0x00590a50 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:10:27.690Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00590a50
/*
 * Notes:
 * Subsystem: Minigame UI / BioWare Game Logic (BioWare_GameLogic.cpp, originating from .\mgdeath.cpp line 101).
 * 
 * Role: CPanelMGDeath::OnReturn is the UI callback invoked when the player selects the "Return" button on the minigame death screen (CPanelMGDeath). It triggers the active minigame's return-to-game transition if a minigame session is currently running, or emits a debug warning if invoked without an active minigame.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelMGDeath* panel instance (unused in the method body).
 * - pSender (void*, [esp+4]) & nEventId (uint32_t, [esp+8]): Standard GUI button callback arguments (unused; callee cleans 8 bytes via ret 0x8).
 * - g_pClientExoApp: Global client application pointer; +0xa0 holds CClientExoAppInternal*, whose +0x120 field holds the active CMiniGame* pointer.
 * - g_pExoBase: Global engine base singleton; +0x8 holds CExoDebug* for diagnostic logging.
 * 
 * Algorithm & Side Effects:
 * 1. Dereferences g_pClientExoApp->m_pInternal->m_pMiniGame.
 * 2. If non-null, calls CMiniGame::ReturnToGame() (__thiscall, 0 stack arguments) to exit or reset the minigame state and returns immediately.
 * 3. If null, calls g_pExoBase->m_pExoDebug->Warning(101, ".\mgdeath.cpp", "CPanelMGDeath::OnReturn(): There's no active minigame!") (a 3-argument __thiscall stubbed to ret 0xc in retail builds) and returns.
 * 
 * Edge Cases & Codegen:
 * Assumes g_pClientExoApp, m_pInternal, g_pExoBase, and m_pExoDebug are non-null. MSVC 7.1 (/O2 /Oy) emits no frame setup, duplicates the ret 0x8 epilogue at both branch ends, and uses edx to load g_pExoBase on the else path while keeping ecx for the __thiscall receivers.
 */

#include "je_common.h"

struct CMiniGame {
    void ReturnToGame();
};

struct CClientExoAppInternal {
    unsigned char m_pad0[0x120];
    CMiniGame* m_pMiniGame;
};

struct CClientExoApp {
    unsigned char m_pad0[0xa0];
    CClientExoAppInternal* m_pInternal;
};

struct CExoDebug {
    void Warning(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad0[0x8];
    CExoDebug* m_pExoDebug;
};

extern CClientExoApp* g_pClientExoApp;
extern CExoBase* g_pExoBase;

struct CPanelMGDeath {
    void OnReturn(void* pSender, uint32_t nEventId);
};

void CPanelMGDeath::OnReturn(void* pSender, uint32_t nEventId) {
    CMiniGame* pMiniGame = g_pClientExoApp->m_pInternal->m_pMiniGame;
    if (pMiniGame != 0) {
        pMiniGame->ReturnToGame();
    } else {
        g_pExoBase->m_pExoDebug->Warning(
            101,
            ".\\mgdeath.cpp",
            "CPanelMGDeath::OnReturn(): There's no active minigame!"
        );
    }
}
