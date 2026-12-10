// Function: je_crt_0043bfd0
// Address:  0x0043bfd0 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:06:57.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043bfd0
/*
 * Notes:
 * Role & Subsystem:
 * CCombatController::UpdateCombatStates (VA 0x0043bfd0, 255 bytes, Engine_Runtime_CRT.cpp) advances a creature's per-frame combat action and reaction state flags, clearing pending action flags, triggering queued combat actions, updating animation timers for active reaction states (`0x11` and secondary triggers), and refreshing state `5` when active.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CCombatController*`): holds `CCreature* m_pCreature` at `+0x04` and `int32_t* m_pActionFlag` at `+0x80`; exposes `TryStartAction(int32_t)` (`0x00438eb0`), `ExecuteAction()` (`0x00437d00`), and `ShouldTriggerSecondary()` (`0x004388d0`).
 * - `CCreature`: holds `CCreatureAnimController* m_pAnimController` at `+0x358`, three 32-bit state flags at `+0x5b8` (`m_bStateFlag1`), `+0x5bc` (`m_bStateFlag2`), and `+0x5c0` (`m_bStateFlag3`), and `int32_t m_bActionBlocked` at `+0x668`.
 * - `CCreature` methods: `HasState(int32_t)` (`0x004b81f0`) and `ApplyState(int32_t nState, int32_t, int32_t, float)` (`0x004be030`).
 * - `CCreatureAnimController`: `SetTimer(float)` (`0x00440730`), called with `-1.0f` (`0xbf800000`).
 * 
 * Algorithm & Side Effects:
 * Caches `pCreature = m_pCreature` and returns immediately if null or if `HasState(9)` or `HasState(8)` is nonzero. Resets `*m_pActionFlag = 0`. Calls `TryStartAction(1)`; if nonzero and `m_pCreature->m_bActionBlocked == 0`, invokes `ExecuteAction()`. Next, if `m_pCreature->HasState(0x11)`, sets `m_bStateFlag1 = 1` and resets the animation controller timer to `-1.0f` unless `HasState(7)` is set. Finally, if `ShouldTriggerSecondary()` is nonzero, sets `m_bStateFlag3 = 1` and similarly clears the animation timer to `-1.0f` unless `HasState(7)` is set; otherwise, if `m_pCreature->HasState(5)`, clears `m_bStateFlag2 = 0` and invokes `ApplyState(5, 0, -1, 2.0f)`.
 * 
 * Edge Cases & Codegen Details:
 * Caching `CCreature* pCreature = m_pCreature;` solely for the initial null/state-9/state-8 guard causes MSVC 7.1 to save `edi` in the prologue (`push edi; mov edi, [esi+0x4]`) and then reuse the now-dead `edi` register to hold the constant `1` (`mov edi, 0x1`) across `push edi` and the writes to `[edx+0x5b8]` and `[ecx+0x5c0]`, while subsequent member accesses reload `m_pCreature` from `[esi+0x4]`.
 */

#include "je_common.h"

struct CCreatureAnimController {
    void SetTimer(float fTime);
};

struct CCreature {
    uint8_t                  m_pad00[0x358];
    CCreatureAnimController* m_pAnimController;
    uint8_t                  m_pad35C[0x25c];
    int32_t                  m_bStateFlag1;
    int32_t                  m_bStateFlag2;
    int32_t                  m_bStateFlag3;
    uint8_t                  m_pad5C4[0xa4];
    int32_t                  m_bActionBlocked;

    int32_t HasState(int32_t nState);
    void ApplyState(int32_t nState, int32_t nArg1, int32_t nArg2, float fDuration);
};

struct CCombatController {
    uint8_t    m_pad00[0x04];
    CCreature* m_pCreature;
    uint8_t    m_pad08[0x78];
    int32_t*   m_pActionFlag;

    int32_t TryStartAction(int32_t bFlag);
    void ExecuteAction();
    int32_t ShouldTriggerSecondary();
    void UpdateCombatStates();
};

void CCombatController::UpdateCombatStates() {
    CCreature* pCreature = m_pCreature;
    if (pCreature == 0 || pCreature->HasState(9) || pCreature->HasState(8)) {
        return;
    }

    *m_pActionFlag = 0;

    if (TryStartAction(1) && m_pCreature->m_bActionBlocked == 0) {
        ExecuteAction();
    }

    if (m_pCreature->HasState(0x11)) {
        m_pCreature->m_bStateFlag1 = 1;
        if (!m_pCreature->HasState(7)) {
            m_pCreature->m_pAnimController->SetTimer(-1.0f);
        }
    }

    if (ShouldTriggerSecondary()) {
        m_pCreature->m_bStateFlag3 = 1;
        if (!m_pCreature->HasState(7)) {
            m_pCreature->m_pAnimController->SetTimer(-1.0f);
        }
    } else if (m_pCreature->HasState(5)) {
        m_pCreature->m_bStateFlag2 = 0;
        m_pCreature->ApplyState(5, 0, -1, 2.0f);
    }
}
