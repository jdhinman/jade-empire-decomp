// Function: je_game_00590a10
// Address:  0x00590a10 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:10:26.859Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00590a10
/*
 * Notes:
 * CPanelMGDeath::OnRetry(void* pControl, int nEvent) is the UI button callback invoked when the player selects "Retry" on the minigame death/failure screen (`.\mgdeath.cpp`, line 84, linked into BioWare_GameLogic.cpp). It restarts the currently active minigame (such as the flyer shooter minigame) or logs a debug warning if no minigame session is active.
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the `CPanelMGDeath` UI panel instance (unused in the body).
 * - `pControl`, `nEvent` (`[esp+0x4]`, `[esp+0x8]`): standard GUI event handler arguments (unused; cleaned via `ret 0x8`).
 * - `g_pAppManager` (global pointer): dereferences `m_pClientExoApp` at offset `0xA0`, which in turn holds `CMiniGame* m_pMiniGame` at offset `0x120`.
 * - `g_pExoBase` (global pointer): dereferences `CExoDebug* m_pExoDebug` at offset `0x08`.
 * 
 * Algorithm and side effects:
 * Loads the active `CMiniGame*` pointer through `g_pAppManager->m_pClientExoApp->m_pMiniGame`. If non-null, invokes `CMiniGame::Retry()` to reset and restart the minigame encounter. If null, reports a warning via `g_pExoBase->m_pExoDebug->Warning(0x54, ".\\mgdeath.cpp", "CPanelMGDeath::OnRetry(): There's no active minigame.")`.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), no callee-saved registers are touched; `this` is immediately overwritten by the chain load into ECX for the `CMiniGame::Retry()` call. On the null branch, the scratch allocator selects EDX for `g_pExoBase` and loads `m_pExoDebug` into ECX before pushing the three warning arguments. Both paths end with an inline `ret 0x8`.
 */

#include "je_common.h"

class CMiniGame {
public:
    void Retry();
};

class CClientExoApp {
public:
    uint8_t m_pad00[0x120];
    CMiniGame* m_pMiniGame;
};

class CAppManager {
public:
    uint8_t m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp;
};

class CExoDebug {
public:
    void Warning(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CPanelMGDeath {
public:
    void OnRetry(void* pControl, int nEvent);
};

void CPanelMGDeath::OnRetry(void* pControl, int nEvent) {
    CMiniGame* pMiniGame = g_pAppManager->m_pClientExoApp->m_pMiniGame;
    if (pMiniGame != 0) {
        pMiniGame->Retry();
    } else {
        g_pExoBase->m_pExoDebug->Warning(
            0x54,
            ".\\mgdeath.cpp",
            "CPanelMGDeath::OnRetry(): There's no active minigame."
        );
    }
}
