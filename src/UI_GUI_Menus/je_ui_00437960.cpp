// Function: je_ui_00437960
// Address:  0x00437960 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:53:34.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437960
/*
 * Notes:
 * Role & Subsystem:
 * UI/HUD predicate method (`CGuiTargetPanel::IsTargetInSpecialState`, `UI_GUI_Menus.cpp`), called from `0x0043c870`, `0x0043d220`, `0x0043e7e0`, and `0x004ca760` to test whether the associated game entity is currently in status state 6 or state 7.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, zero stack arguments, plain `ret`) and returns an integer boolean (`0` or `1`) in `EAX`:
 * - `this + 0x04`: `CGameEntityStatus* m_pEntity` — pointer to the bound game entity / state object queried via `GetStatusFlag(int)` (`0x004b81f0`).
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `this` in `esi`, loads `m_pEntity` (`[esi+0x4]`) into `ecx`, and immediately returns `0` (`xor eax, eax`) if `m_pEntity == NULL`.
 * 2. Calls `m_pEntity->GetStatusFlag(6)` (`0x004b81f0`). If the return value equals `1`, short-circuits and returns `1`.
 * 3. Otherwise reloads `m_pEntity` from `[esi+0x4]` (since the first call may clobber `ecx`), calls `m_pEntity->GetStatusFlag(7)`, and returns `1` if the result equals `1`, or `0` otherwise.
 * Read-only aside from any side effects inside `0x004b81f0`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the short-circuit `||` produces two separate `pop esi; ret` epilogues — one returning `mov eax, 1` and a shared failure tail returning `xor eax, eax`.
 */

class CGameEntityStatus {
public:
    int GetStatusFlag(int nFlagId);
};

class CGuiTargetPanel {
public:
    unsigned char m_pad00[4];
    CGameEntityStatus* m_pEntity;

    int IsTargetInSpecialState();
};

int CGuiTargetPanel::IsTargetInSpecialState() {
    if (m_pEntity != 0) {
        if (m_pEntity->GetStatusFlag(6) == 1 || m_pEntity->GetStatusFlag(7) == 1) {
            return 1;
        }
    }
    return 0;
}
