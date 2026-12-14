// Function: je_crt_0054feb0
// Address:  0x0054feb0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:18.718Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054feb0
/*
 * Notes:
 * BioWare Aurora Engine GUI/controller event callback `CGuiEventHandler::OnPositiveSignal(int nUnusedParam, int nSignalValue)` (21 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Two-argument event handler callback that triggers `CAppManager::NotifyApplicationUpdate()` (`0x004092E0`) whenever the second signed integer parameter (`nSignalValue`) is strictly positive (`> 0`).
 * 
 * Parameters & Key Struct Offsets:
 * - `nUnusedParam` (`[esp+0x4]`): Unused first callback argument.
 * - `nSignalValue` (`[esp+0x8]`): Signed integer threshold value; must be `> 0` to trigger the notification.
 * - `g_pAppManager` (`0x0076C924`): Global application manager singleton pointer passed directly as `this` (`ecx`) to `0x004092E0`.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `nSignalValue` against `0`; if `<= 0` (`jle`), returns immediately (`ret 0x8`).
 * 2. Otherwise loads `g_pAppManager` into `ecx` and calls `0x004092E0`, then returns (`ret 0x8`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a 5-instruction frameless guarded call (`cmp [esp+8], 0; jle ret; mov ecx, [g_pAppManager]; call; ret 8`).
 */

class CAppManager { public: void NotifyApplicationUpdate(); };
extern CAppManager* g_pAppManager;
class CGuiEventHandler
{
public:
    void OnPositiveSignal(int nUnusedParam, int nSignalValue);
};
void CGuiEventHandler::OnPositiveSignal(int nUnusedParam, int nSignalValue)
{
    if (nSignalValue > 0)
    {
        g_pAppManager->NotifyApplicationUpdate();
    }
}
