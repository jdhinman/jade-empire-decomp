// Function: je_crt_00563600
// Address:  0x00563600 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:03:32.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563600
/*
 * Notes:
 * BioWare Aurora Engine GUI menu action callback (Engine_Runtime_CRT.cpp, VA 0x00563600, 37 bytes): `void CGuiMenuActionHandler::OnControlEvent(void* pSender, const void* pEventId)`, a `__thiscall` control event callback that dispatches menu command `0x25` when triggered.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGuiMenuActionHandler` (unused).
 * - `void* pSender` (`[esp+0x04]`): originating GUI control pointer (unused).
 * - `const void* pEventId` (`[esp+0x08]`): GUI event identifier token; tested against primary click sentinel `1` and the address of global event sentinel `g_kGuiActionSentinel` (VA 0x0075b528).
 * - `g_pGuiAppState` (VA 0x0076c924): global application/GUI state pointer; field `m_pDispatcher` at offset `+0xb4` points to `CMenuDispatcher`.
 * 
 * Algorithm & Side Effects:
 * - If `pEventId` matches `(const void*)1` or `&g_kGuiActionSentinel`, loads `g_pGuiAppState`, reads `m_pDispatcher` at `+0xb4`, and invokes `CMenuDispatcher::TriggerMenuAction(0x25)` (VA 0x005613a0).
 * - Ignores all other event tokens and returns cleanly without modifying state.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Loads `[esp+0x8]` into `eax`, compares against `0x1` (`je` to dispatch block), then compares against the relocated address of `g_kGuiActionSentinel` (`jne` to `ret 0x8`).
 * - Calls `TriggerMenuAction` directly without sibling tail-call elimination because `OnControlEvent` cleans 8 bytes of stack arguments (`ret 0x8`) while the callee takes 4 bytes (`push 0x25`).
 */

extern int g_kGuiActionSentinel;

class CMenuDispatcher {
public:
    void TriggerMenuAction(int nActionId);
};

class CGuiAppState {
public:
    unsigned char m_pad00[0xb4];
    CMenuDispatcher* m_pDispatcher;
};

extern CGuiAppState* g_pGuiAppState;

class CGuiMenuActionHandler {
public:
    void OnControlEvent(void* pSender, const void* pEventId);
};

void CGuiMenuActionHandler::OnControlEvent(void* pSender, const void* pEventId) {
    (void)pSender;
    if (pEventId == reinterpret_cast<const void*>(1) || pEventId == &g_kGuiActionSentinel) {
        g_pGuiAppState->m_pDispatcher->TriggerMenuAction(0x25);
    }
}
