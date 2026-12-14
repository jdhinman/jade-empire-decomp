// Function: je_crt_005785c0
// Address:  0x005785c0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:53.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005785c0
/*
 * Notes:
 * BioWare Aurora Engine GUI scroll/step callback `CGuiScrollController::OnStepDirection(int nUnusedParam, int nStepDelta)` (22 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Two-argument GUI navigation callback that triggers `RefreshScrollState()` (`0x00577D20`) whenever the step direction parameter equals `+1` or `-1` (single-step forward or backward).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CGuiScrollController*` instance, forwarded unchanged to `RefreshScrollState()`.
 * - `nUnusedParam` (`[esp+0x4]`): Unused first callback argument.
 * - `nStepDelta` (`[esp+0x8]`): Signed step direction; values `1` and `-1` (`0xFFFFFFFF`) trigger the refresh.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nStepDelta` from `[esp+0x8]` into `eax`.
 * 2. Compares against `1` (`je call`) and `-1` (`jne ret`).
 * 3. If either matches, calls `RefreshScrollState()` (`0x00577D20`), then cleans 8 bytes of stack (`ret 0x8`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a 7-instruction frameless short-circuit disjunction (`cmp eax, 1; je; cmp eax, -1; jne; call; ret 8`).
 */

class CGuiScrollController
{
public:
    void RefreshScrollState();
    void OnStepDirection(int nUnusedParam, int nStepDelta);
};
void CGuiScrollController::OnStepDirection(int nUnusedParam, int nStepDelta)
{
    if (nStepDelta == 1 || nStepDelta == -1)
    {
        RefreshScrollState();
    }
}
