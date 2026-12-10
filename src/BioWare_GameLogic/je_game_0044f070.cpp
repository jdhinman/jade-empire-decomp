// Function: je_game_0044f070
// Address:  0x0044f070 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:29:05.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044f070
/*
 * Notes:
 * BroadcastEventToHudScreens forwards a UI event argument to two HUD screens (screen IDs 30 / 0x1E and 39 / 0x27) if they are currently instantiated in the global GUI manager.
 * 
 * Parameters: int nEventArg (cdecl event argument forwarded to virtual NotifyEvent at vtable offset +0x3C).
 * 
 * Algorithm: queries g_pAppManager->m_pGuiManager->GetScreen(30) (m_pGuiManager at offset +0xB4). If non-null, re-queries GetScreen(30) and invokes NotifyEvent(nEventArg) on the returned CGuiScreen*. Repeats the exact check-and-notify sequence for screen ID 39 (0x27).
 * 
 * Under MSVC 7.1 /O2, evaluating g_pAppManager->m_pGuiManager->GetScreen(...) twice per screen without caching into a local reproduces the exact four GetScreen calls, eax/ecx scratch-register alternation, and loading of nEventArg into esi after the first call across all 32 instructions with zero stack delta.
 */

class CGuiScreen {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38();
    virtual void NotifyEvent(int nEventArg);
};

class CGuiManager {
public:
    CGuiScreen* GetScreen(int nScreenId);
};

class CAppManager {
public:
    int m_nPad0[45];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

void BroadcastEventToHudScreens(int nEventArg) {
    if (g_pAppManager->m_pGuiManager->GetScreen(30) != 0) {
        g_pAppManager->m_pGuiManager->GetScreen(30)->NotifyEvent(nEventArg);
    }
    if (g_pAppManager->m_pGuiManager->GetScreen(39) != 0) {
        g_pAppManager->m_pGuiManager->GetScreen(39)->NotifyEvent(nEventArg);
    }
}
