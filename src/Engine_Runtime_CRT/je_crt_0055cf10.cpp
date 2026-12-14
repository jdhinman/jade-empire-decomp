// Function: je_crt_0055cf10
// Address:  0x0055cf10 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:17:05.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cf10
/*
 * Notes:
 * GUI notification callback `CGuiNotificationHandler::OnNotification(void* pContext, void* pSender)` in the engine runtime subsystem (`Engine_Runtime_CRT.cpp`).
 * 
 * Parameters and global state:
 * - `pContext` (`[esp+0x4]`): unused first stack argument (reused as the first argument slot for the sibling tail call).
 * - `pSender` (`[esp+0x8]`): sender/event identifier pointer compared against two trigger values: the sentinel `(void*)1` and the address of a static/global sender tag object (`&g_DefaultEventSender`, VA `0x0075B528`).
 * - `g_pClientExoApp` (global pointer at VA `0x0076C924`): pointer to the client application singleton; offset `+0xB4` holds `CGuiEventManager* m_pGuiManager`.
 * 
 * Algorithm and side effects:
 * 1. Tests whether `pSender == (void*)1` (`cmp eax, 1; je`) or `pSender == &g_DefaultEventSender` (`cmp eax, <addr>; jne`).
 * 2. If neither matches, returns immediately via `ret 0x8` with no side effects.
 * 3. Otherwise, loads `g_pClientExoApp->m_pGuiManager` into `ECX` and dispatches `DispatchGuiEvent(0x25, 0)` (VA `0x005653B0`).
 * 
 * Compiler codegen notes:
 * Because both `OnNotification` and `CGuiEventManager::DispatchGuiEvent` clean 8 bytes of stack arguments (`ret 0x8`), MSVC .NET 2003 (`/O2 /Oy`) applies sibling tail-call optimization: it overwrites `[esp+0x8]` with `0` and `[esp+0x4]` with `0x25`, loads `ECX` from `[eax+0xb4]`, and jumps directly to the callee without allocating a frame or spilling registers.
 */

class CGuiEventManager {
public:
    void DispatchGuiEvent(int nEventId, int nFlags);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xB4];
    CGuiEventManager* m_pGuiManager;
};

struct CEventSenderTag {
    int m_nId;
};

extern CClientExoApp* g_pClientExoApp;
extern CEventSenderTag g_DefaultEventSender;

class CGuiNotificationHandler {
public:
    void OnNotification(void* pContext, void* pSender);
};

void CGuiNotificationHandler::OnNotification(void* pContext, void* pSender) {
    if (pSender == (void*)1 || pSender == &g_DefaultEventSender) {
        g_pClientExoApp->m_pGuiManager->DispatchGuiEvent(0x25, 0);
    }
}
