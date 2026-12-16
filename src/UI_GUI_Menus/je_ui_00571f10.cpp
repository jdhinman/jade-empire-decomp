// Function: je_ui_00571f10
// Address:  0x00571f10 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:24:00.824Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571f10
/*
 * Notes:
 * Engine Subsystem & Role:
 * CPanelOptionsDifficulty::OnRight(CGuiControl* pControl, int nEvent) (VA 0x00571F10, 147 bytes, 42 instructions) is the right-input UI event handler for the Gameplay/Difficulty Options panel in UI_GUI_Menus. It is the exact right-direction (+1) counterpart to CPanelOptionsDifficulty::OnLeft (VA 0x00571E70, -1). When the player presses right on the option list, it enforces Jade Master difficulty lockouts and mid-game restriction checks before advancing the currently selected option slider by +1.
 * 
 * Calling Convention & Register Mapping:
 * - __thiscall member function (`ret 8`), with `this` (`CPanelOptionsDifficulty*`) passed in ECX and preserved in ESI.
 * - Stack arguments: `[esp+0x04]` (`CGuiControl* pControl`, unused in the handler body) and `[esp+0x08]` (`int nEvent`, loaded into EAX at entry).
 * - Returns `void` with `stack_delta = 0` and frameless prologue/epilogue (`push esi` / `pop esi; ret 8`).
 * 
 * Struct Layouts, Field Offsets & Callees:
 * - `CPanelOptionsDifficulty`:
 *   - `+0x002c`: `void* m_pFocusedControl` — currently focused child control on the panel.
 *   - `+0x0ef0`: `CGuiListBox m_OptionList` — embedded list box of gameplay/difficulty option rows.
 *   - `+0x1d6c`: `int m_bLockChanges` — non-zero when difficulty/option changes are restricted in the current game state.
 *   - `+0x1d70`: `int m_bAllowJadeMasterSwitch` — override/debug flag permitting difficulty changes even in Jade Master mode.
 * - `CAppManager` (`g_pAppManager` global pointer):
 *   - `+0x00a0`: `CServerExoApp* m_pServerExoApp` — server application pointer.
 *   - `+0xed50`: `int m_bIsJadeMasterMode` — non-zero while playing in Jade Master difficulty mode.
 * - `CMainCharacter` (returned by `je_game_00424700` on `m_pServerExoApp`):
 *   - `+0x0588`: `int m_bInCombatOrRestricted` — selects between two dialog string references (`0x6d8e` when non-zero, `0x6d8f` when zero).
 * - Callees:
 *   - `CPanelOptionsDifficulty::ShowMessage(unsigned long)` (`je_ui_0056fa60`): displays modal notice panel 7 with TLK string ID `0x1fcea` (Jade Master mode cannot be changed), `0x6d8e`, or `0x6d8f`.
 *   - `CServerExoApp::GetMainCharacter()` (`je_game_00424700`): retrieves the active player/character state object.
 *   - `CGuiListBox::GetSelectedControl()` (`je_crt_00521c00`, `__thiscall` on `&m_OptionList`): returns the selected `CGuiControl*` from `m_OptionList`.
 *   - `CPanelOptionsDifficulty::AdjustSlider(int, CGuiControl*)` (`je_crt_005719c0`): cycles the selected option row forward by `+1`.
 * 
 * Edge Cases & Invariants:
 * - Ignores all events other than `nEvent == 1` or `nEvent == (int)&g_GuiEventRight` (relocated event tag symbol), and returns immediately if `m_pFocusedControl != &m_OptionList`.
 * - When `m_bIsJadeMasterMode` is set and `m_bAllowJadeMasterSwitch` is clear, displays strref `0x1fcea` and aborts before checking `m_bLockChanges`.
 * - Assumes `g_pAppManager`, `m_pServerExoApp`, and the returned character pointer are valid whenever the panel is active.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * The critical register-allocation detail is at `lea ecx, [esi+0xef0]; cmp [esi+0x2c], ecx`. Because `je_crt_00521c00` (`CGuiListBox::GetSelectedControl`) is a `__thiscall` method invoked on the embedded `m_OptionList` member at `this+0xef0`, MSVC 7.1 computes `&m_OptionList` directly into `ECX` for the focus comparison and keeps `ECX` live across the `m_bIsJadeMasterMode` and `m_bLockChanges` checks (neither of which clobbers `ECX`) so `call CGuiListBox::GetSelectedControl` requires no `mov ecx` reload. Declaring `je_crt_00521c00` as a `__cdecl` free function causes the allocator to use `EAX` instead of `ECX` at `lea`, leaving a 2-instruction mismatch.
 */

struct CGuiControl;

struct CMainCharacter
{
    char m_aPad00[0x588];
    int  m_bInCombatOrRestricted;
};

struct CServerExoApp
{
    CMainCharacter* GetMainCharacter();
};

struct CAppManager
{
    char           m_aPad00[0xa0];
    CServerExoApp* m_pServerExoApp;
    char           m_aPadA4[0xed50 - 0xa4];
    int            m_bIsJadeMasterMode;
};

extern CAppManager* g_pAppManager;
extern char         g_GuiEventRight;

struct CGuiListBox
{
    char         m_aPad00[4];
    CGuiControl* GetSelectedControl();
};

struct CPanelOptionsDifficulty
{
    char        m_aPad00[0x2c];
    void*       m_pFocusedControl;
    char        m_aPad30[0xef0 - 0x30];
    CGuiListBox m_OptionList;
    char        m_aPadEF4[0x1d6c - 0xef4];
    int         m_bLockChanges;
    int         m_bAllowJadeMasterSwitch;

    void ShowMessage(unsigned long nStrRef);
    void AdjustSlider(int nDirection, CGuiControl* pControl);
    void OnRight(CGuiControl* pControl, int nEvent);
};

void CPanelOptionsDifficulty::OnRight(CGuiControl* pControl, int nEvent)
{
    if (nEvent == 1 || nEvent == (int)&g_GuiEventRight) {
        if (m_pFocusedControl == &m_OptionList) {
            CAppManager* pApp = g_pAppManager;
            if (pApp->m_bIsJadeMasterMode != 0 && m_bAllowJadeMasterSwitch == 0) {
                ShowMessage(0x1fcea);
                return;
            }
            if (m_bLockChanges != 0) {
                if (pApp->m_pServerExoApp->GetMainCharacter()->m_bInCombatOrRestricted != 0) {
                    ShowMessage(0x6d8e);
                } else {
                    ShowMessage(0x6d8f);
                }
                return;
            }
            AdjustSlider(1, m_OptionList.GetSelectedControl());
        }
    }
}
