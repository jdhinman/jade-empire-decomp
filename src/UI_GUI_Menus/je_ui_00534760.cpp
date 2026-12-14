// Function: je_ui_00534760
// Address:  0x00534760 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:02:23.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534760
/*
 * Notes:
 * BioWare Aurora Engine GUI menu button callback (UI_GUI_Menus.cpp, VA 0x00534760, 37 bytes): `void CGuiMenuButtonHandler::OnControlEvent(void* pSender, const void* pEventId)`, a `__thiscall` event handler that dispatches menu command `0x3b` when activated.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGuiMenuButtonHandler` (unused by this handler).
 * - `void* pSender` (`[esp+0x04]`): originating GUI control pointer (unused).
 * - `const void* pEventId` (`[esp+0x08]`): GUI event identifier token; tested against sentinel value `1` (primary click/activate) and the address of global event sentinel `g_kGuiActionSentinel` (VA 0x0075b528).
 * - `g_pGuiAppState` (VA 0x0076c924): global application/GUI state pointer; field `m_pDispatcher` at offset `+0xb4` points to `CMenuDispatcher`.
 * 
 * Algorithm & Side Effects:
 * - If `pEventId` equals either `(const void*)1` or `&g_kGuiActionSentinel`, loads the global `g_pGuiAppState`, dereferences `m_pDispatcher` at `+0xb4`, and invokes `CMenuDispatcher::TriggerMenuAction(0x3b)` (VA 0x005613a0).
 * - For all other event tokens, returns immediately without side effects.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Loads `[esp+0x8]` into `eax`, compares against `0x1` (`je` to action block), then compares against the relocated address of `g_kGuiActionSentinel` (`jne` to `ret 0x8`).
 * - Calls `TriggerMenuAction` directly rather than tail-calling because `OnControlEvent` cleans 8 bytes of stack arguments (`ret 0x8`) while the callee takes 4 bytes (`push 0x3b`).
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

class CGuiMenuButtonHandler {
public:
    void OnControlEvent(void* pSender, const void* pEventId);
};

void CGuiMenuButtonHandler::OnControlEvent(void* pSender, const void* pEventId) {
    (void)pSender;
    if (pEventId == reinterpret_cast<const void*>(1) || pEventId == &g_kGuiActionSentinel) {
        g_pGuiAppState->m_pDispatcher->TriggerMenuAction(0x3b);
    }
}
