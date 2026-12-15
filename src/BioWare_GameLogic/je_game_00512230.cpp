// Function: je_game_00512230
// Address:  0x00512230 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:47:05.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00512230
/*
 * Notes:
 * Subsystem & Role:
 * Pending event dispatcher (`CGameTriggerState::DispatchPendingEvent`, `__thiscall`, 55 bytes) in `BioWare_GameLogic.cpp`. Consumes a one-shot pending trigger flag on a gameplay state object and, if the object is currently active, marks it triggered and forwards its 16-bit event identifier to an attached event handler.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX`): pointer to `CGameTriggerState` with the following key fields:
 *   - `+0x70`: `uint16_t m_nEventId` (16-bit event or action identifier forwarded to the handler).
 *   - `+0x124`: `int32_t m_bActiveFlag` (boolean gate controlling whether pending events fire).
 *   - `+0x128`: `int32_t m_bPendingFlag` (one-shot pending flag cleared on every check when non-zero).
 *   - `+0x12c`: `int32_t m_bTriggeredFlag` (latched to `1` immediately before dispatching).
 *   - `+0x148`: `CActionEventHandler* m_pEventHandler` (target object receiving `OnTriggerEvent`, `0x4e4360`).
 * 
 * Algorithm & Edge Cases:
 * 1. Returns immediately if `m_bPendingFlag == 0`.
 * 2. Clears `m_bPendingFlag = 0` unconditionally before evaluating `m_bActiveFlag`, so a pending trigger arriving while inactive is consumed rather than deferred.
 * 3. If `m_bActiveFlag != 0`, sets `m_bTriggeredFlag = 1` and invokes `m_pEventHandler->OnTriggerEvent(m_nEventId)` (assuming `m_pEventHandler` is non-null).
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, using no callee-saved registers or stack frame. Notice MSVC schedules `cmp DWORD PTR [ecx+0x124], 0` before `mov DWORD PTR [ecx+0x128], 0` (since `mov` does not alter EFLAGS) and loads `m_nEventId` via `mov ax, WORD PTR [ecx+0x70]; push eax` for the 16-bit argument.
 */

#include "je_common.h"

class CActionEventHandler {
public:
    void OnTriggerEvent(uint16_t nEventId);
};

class CGameTriggerState {
public:
    unsigned char m_pad00[0x70];
    uint16_t m_nEventId;
    unsigned char m_pad72[0xB2];
    int32_t m_bActiveFlag;
    int32_t m_bPendingFlag;
    int32_t m_bTriggeredFlag;
    unsigned char m_pad130[0x18];
    CActionEventHandler* m_pEventHandler;

    void DispatchPendingEvent();
};

void CGameTriggerState::DispatchPendingEvent() {
    if (m_bPendingFlag != 0) {
        m_bPendingFlag = 0;
        if (m_bActiveFlag != 0) {
            m_bTriggeredFlag = 1;
            m_pEventHandler->OnTriggerEvent(m_nEventId);
        }
    }
}
