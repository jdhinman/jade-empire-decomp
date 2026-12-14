// Function: je_game_004adf00
// Address:  0x004adf00 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:59:00.680Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004adf00
/*
 * Notes:
 * Role & Subsystem:
 * Conditional event-dispatch method (`CGameEventEmitter::NotifyReceiver`) in `BioWare_GameLogic.cpp` (called from `0x004F20D0` and `0x0055DA10`) that forwards an embedded data subobject at `this + 0x40` to a receiver object when the emitter's state field at `this + 0x1CC` equals `1`.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 12 bytes via `ret 0xC`): pointer to `CGameEventEmitter`.
 * - `nEventId` (`[esp+0x4]`, `uint32_t`): event/action identifier forwarded as the second argument to `DispatchPayload`.
 * - `pReceiver` (`[esp+0x8]`, `CGameEventReceiver*`): target receiver object whose `__thiscall` method `DispatchPayload` (`0x00468820`) is invoked.
 * - `pContext` (`[esp+0xC]`, `void*`): caller-supplied context pointer forwarded as the fourth argument to `DispatchPayload`.
 * - `this + 0x40`: `m_aEventData` — embedded payload/data block whose address (`this + 0x40`) is passed as the first argument.
 * - `this + 0x1CC`: `m_nActiveState` (`int32_t`) — state gate; dispatch occurs only when `m_nActiveState == 1`.
 * 
 * Algorithm & Side Effects:
 * Compares `m_nActiveState` (`[ecx + 0x1CC]`) against `1`. If equal, invokes `pReceiver->DispatchPayload(&this->m_aEventData, nEventId, 1, pContext)` (`0x00468820`). Otherwise returns immediately with no side effects.
 * 
 * Edge Cases & Invariants:
 * Assumes `pReceiver` is non-null whenever `m_nActiveState == 1`. No state on `this` is mutated directly by this wrapper.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `cmp DWORD PTR [ecx+0x1cc], 0x1; jne` skips the call block, `add ecx, 0x40` computes `&m_aEventData` in-place, the 4 arguments are pushed right-to-left (`pContext`, `1`, `nEventId`, `&m_aEventData`), `pReceiver` is loaded into `ECX` from `[esp+0x18]` (`0x8 + 0x10` for the 4 pushes), and the function returns via `ret 0xC` with zero callee-saved registers.
 */

#include "je_common.h"

class CGameEventReceiver {
public:
    void DispatchPayload(void* pSourceData, uint32_t nEventId, int32_t bFlag, void* pContext);
};

class CGameEventEmitter {
public:
    unsigned char m_aHeader[0x40];
    uint32_t m_aEventData[0x63]; // 0x40..0x1CB
    int32_t m_nActiveState;      // 0x1CC

    void NotifyReceiver(uint32_t nEventId, CGameEventReceiver* pReceiver, void* pContext);
};

void CGameEventEmitter::NotifyReceiver(uint32_t nEventId, CGameEventReceiver* pReceiver, void* pContext) {
    if (m_nActiveState == 1) {
        pReceiver->DispatchPayload(m_aEventData, nEventId, 1, pContext);
    }
}
