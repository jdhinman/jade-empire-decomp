// Function: je_crt_0055cf50
// Address:  0x0055cf50 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:02:29.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cf50
/*
 * Notes:
 * BioWare Aurora Engine GUI panel trigger callback (Engine_Runtime_CRT.cpp, VA 0x0055cf50, 37 bytes): `void CGuiPanelTrigger::OnControlEvent(void* pSender, const void* pEventId)`, a `__thiscall` control event callback that instantiates and activates panel `0x24`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGuiPanelTrigger`.
 * - `CGuiPanelFactory* m_pFactory` (`this+0x28`): interface pointer whose vtable slot `+0x00` exposes `virtual CGuiPanel* CreatePanel(int nPanelId, int nFlags)`.
 * - `void* pSender` (`[esp+0x04]`): originating GUI control pointer (unused).
 * - `const void* pEventId` (`[esp+0x08]`): GUI event identifier token; matched against sentinel `1` or `&g_kGuiActionSentinel` (VA 0x0075b528).
 * 
 * Algorithm & Side Effects:
 * - When `pEventId` matches `(const void*)1` or `&g_kGuiActionSentinel`, loads `m_pFactory` from `[ecx+0x28]` and invokes vtable slot `+0x00` with `(0x24, 0)` to retrieve or construct a `CGuiPanel*`.
 * - Passes the returned `CGuiPanel*` in `ecx` to `CGuiPanel::Activate()` (VA 0x005653b0) to open or focus the panel.
 * - Assumes `m_pFactory` and the returned `CGuiPanel*` are non-null; ignores all other event tokens cleanly.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Preserves `ecx` (`this`) across the two `eax` comparisons (`cmp eax, 1; je` / `cmp eax, <addr>; jne`), then loads `m_pFactory` into `ecx`, fetches its vtable into `eax`, pushes `0` then `0x24`, calls `DWORD PTR [eax]`, transfers the returned `CGuiPanel*` from `eax` to `ecx`, calls `Activate`, and returns with `ret 0x8`.
 */

extern int g_kGuiActionSentinel;

class CGuiPanel {
public:
    void Activate();
};

class CGuiPanelFactory {
public:
    virtual CGuiPanel* CreatePanel(int nPanelId, int nFlags) = 0;
};

class CGuiPanelTrigger {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelFactory* m_pFactory;

    void OnControlEvent(void* pSender, const void* pEventId);
};

void CGuiPanelTrigger::OnControlEvent(void* pSender, const void* pEventId) {
    (void)pSender;
    if (pEventId == reinterpret_cast<const void*>(1) || pEventId == &g_kGuiActionSentinel) {
        CGuiPanel* pPanel = m_pFactory->CreatePanel(0x24, 0);
        pPanel->Activate();
    }
}
