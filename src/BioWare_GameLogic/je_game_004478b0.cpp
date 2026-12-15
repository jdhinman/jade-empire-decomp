// Function: je_game_004478b0
// Address:  0x004478b0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:13:12.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004478b0
/*
 * Notes:
 * Orchestration method CGameLogicSubsystem::UpdateTimedPasses in BioWare_GameLogic.cpp that runs two sequential game-logic update passes interleaved with high-resolution timer queries via CExoBase::m_pcExoTimers.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CGameLogicSubsystem*`): preserved in `ESI` across the interleaved calls and passed to `UpdatePrimaryPass` (`0x00446f70`) and `UpdateSecondaryPass` (`0x00447410`).
 * - `g_pExoBase` (global `CExoBase*` at `0x0076c588`):
 *   - `+0x04`: `m_pcExoTimers` (`CExoTimers*`), whose `GetHighResolutionTimer` (`0x00653190`) queries `QueryPerformanceCounter` and scales by the timer frequency divisor.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `g_pExoBase->m_pcExoTimers->GetHighResolutionTimer()` before the first pass.
 * 2. Executes `this->UpdatePrimaryPass()` (`0x00446f70`).
 * 3. Reloads `g_pExoBase->m_pcExoTimers` and calls `GetHighResolutionTimer()` between passes.
 * 4. Executes `this->UpdateSecondaryPass()` (`0x00447410`).
 * 5. Reloads `g_pExoBase->m_pcExoTimers`, restores `ESI`, and tail-calls `GetHighResolutionTimer()`.
 * The discarded timer return values are a classic release-build artifact of compiled-out profiling/logging macros.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` reloads `g_pExoBase` after each non-inlined call (using round-robin scratch registers `eax`, `ecx`, `edx`) and converts the final `void` call into a `jmp` tail call after `pop esi`.
 */

#include "je_common.h"

class CExoTimers {
public:
    void GetHighResolutionTimer();
};

class CExoBase {
public:
    uint32_t m_nField00;
    CExoTimers* m_pcExoTimers;
};

extern CExoBase* g_pExoBase;

class CGameLogicSubsystem {
public:
    void UpdatePrimaryPass();
    void UpdateSecondaryPass();
    void UpdateTimedPasses();
};

void CGameLogicSubsystem::UpdateTimedPasses() {
    g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    UpdatePrimaryPass();
    g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    UpdateSecondaryPass();
    g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
}
