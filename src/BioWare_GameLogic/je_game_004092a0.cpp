// Function: je_game_004092a0
// Address:  0x004092a0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:06:26.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004092a0
/*
 * Notes:
 * Function Role & Subsystem:
 * CClientExoApp::GetPlayerRestrictedState queries the active player creature's state flag at offset `+0x588` through the client application's internal implementation object (`m_pcExoAppInternal`), returning 0 if either the internal app or the active player creature is unavailable.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 0 stack args): Pointer to the `CClientExoApp` client application instance.
 * - `m_pcExoAppInternal` (`this + 0xA0`, `CClientExoAppInternal*`): Pointer to the internal client application object exposing `GetActivePlayerCreature()`.
 * - `CClientCreature` (returned by `GetActivePlayerCreature()`): Offset `+0x588` holds `m_nRestrictedState` (32-bit integer state/flag value).
 * - Returns `int32_t` in `eax`: The player creature's `m_nRestrictedState` value, or `0` if unavailable.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResult = 0`.
 * 2. Checks `m_pcExoAppInternal != NULL` and calls `m_pcExoAppInternal->GetActivePlayerCreature()`.
 * 3. If both are non-null, calls `m_pcExoAppInternal->GetActivePlayerCreature()` again and reads `m_nRestrictedState` (`[eax+0x588]`) into `nResult`.
 * 4. Returns `nResult` with no mutations to application or creature state.
 * 
 * Edge Cases & Invariants:
 * Safely returns 0 when `m_pcExoAppInternal` is null (e.g., during startup/shutdown) or when no active player creature exists (e.g., main menu or area transitions). Assumes the second `GetActivePlayerCreature()` call returns a valid non-null pointer if the first succeeded.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, plain `ret`). Initializing `int32_t nResult = 0` before the `if` statement causes MSVC to preserve `this` in `esi`, allocate `nResult` to callee-saved `edi` (`xor edi, edi`), short-circuit both null checks to `mov eax, edi; pop edi; pop esi; ret`, and emit a separate epilogue for the non-null branch after loading `[eax+0x588]` directly into `eax`.
 */

#include "je_common.h"

struct CClientCreature {
    unsigned char m_pad000[0x588];
    int32_t m_nRestrictedState;
};

struct CClientExoAppInternal {
    CClientCreature* GetActivePlayerCreature();
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xA0];
    CClientExoAppInternal* m_pcExoAppInternal;

    int32_t GetPlayerRestrictedState();
};

int32_t CClientExoApp::GetPlayerRestrictedState() {
    int32_t nResult = 0;
    if (m_pcExoAppInternal != 0 && m_pcExoAppInternal->GetActivePlayerCreature() != 0) {
        nResult = m_pcExoAppInternal->GetActivePlayerCreature()->m_nRestrictedState;
    }
    return nResult;
}
