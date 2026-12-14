// Function: je_crt_00541f60
// Address:  0x00541f60 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:57:22.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541f60
/*
 * Notes:
 * Function Role & Subsystem:
 * CInGameStyleBar::TrySelectStyleSlot is a thin guarded wrapper method in the Jade Empire: Special Edition HUD/style-bar controller that gates combat style quick-slot selection against the active player creature's availability and state before delegating to SelectStyleSlot.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, __thiscall): Pointer to the CInGameStyleBar / style-slot UI controller instance.
 * - `nSlotIndex` (stack arg `[esp+0x4]`, int32_t): Requested combat style quick-slot index forwarded to SelectStyleSlot.
 * - Global `g_pClientExoApp` (`0x76c924`): Pointer to the global client application object; offset `+0xA0` holds `m_pcExoAppInternal` (`CClientExoAppInternal*`).
 * - `CClientCreature` (returned by `GetActivePlayerCreature`): Offset `+0x588` holds `m_nRestrictedState` (32-bit integer flag checked against zero).
 * 
 * Algorithm & Side Effects:
 * 1. Dereferences `g_pClientExoApp->m_pcExoAppInternal` and calls `GetActivePlayerCreature()` (which queries object type 5 for the active player creature).
 * 2. If the returned creature pointer is null, or if `pPlayer->m_nRestrictedState != 0`, the function returns immediately with no side effects.
 * 3. Otherwise, it forwards `nSlotIndex` to `this->SelectStyleSlot(nSlotIndex)` to update the active style slot and HUD state.
 * 
 * Edge Cases & Invariants:
 * Assumes `g_pClientExoApp` and `m_pcExoAppInternal` are valid during gameplay UI input handling, while safely guarding against a null active player creature pointer (such as during transitions or unpossessed states) and blocking style switching while `m_nRestrictedState` is non-zero.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, `ret 0x4`). The compiler preserves `this` in `esi`, loads `g_pClientExoApp` into `eax` before the `push esi` prologue instruction, short-circuits both null and non-zero state checks directly to `pop esi; ret 0x4`, and does not perform tail-call optimization because `esi` must be restored after `SelectStyleSlot` returns.
 */

#include "je_common.h"

struct CClientCreature {
    unsigned char m_pad000[0x588];
    int32_t m_nRestrictedState;
};

struct CClientExoAppInternal {
    CClientCreature* GetActivePlayerCreature();
};

struct CClientExoApp {
    unsigned char m_pad00[0xA0];
    CClientExoAppInternal* m_pcExoAppInternal;
};

extern CClientExoApp* g_pClientExoApp;

class CInGameStyleBar {
public:
    void SelectStyleSlot(int32_t nSlotIndex);
    void TrySelectStyleSlot(int32_t nSlotIndex);
};

void CInGameStyleBar::TrySelectStyleSlot(int32_t nSlotIndex) {
    CClientCreature* pPlayer = g_pClientExoApp->m_pcExoAppInternal->GetActivePlayerCreature();
    if (pPlayer != 0 && pPlayer->m_nRestrictedState == 0) {
        SelectStyleSlot(nSlotIndex);
    }
}
