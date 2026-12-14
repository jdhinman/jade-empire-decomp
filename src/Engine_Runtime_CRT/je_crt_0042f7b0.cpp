// Function: je_crt_0042f7b0
// Address:  0x0042f7b0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:33:46.084Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042f7b0
/*
 * Notes:
 * Role & Subsystem:
 * AI action dispatch wrapper (CAiActionController::DispatchAction) in Engine_Runtime_CRT.cpp, wrapping an AI subsystem handler (`ExecuteAction`). Guards execution with a re-entrancy / pending-state flag at offset +0x350 that is cleared only when the callee reports completion (non-zero return value).
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 1 stack argument, ret 0x4).
 * - pActionData (void*, [esp+0x4]): 32-bit action argument forwarded directly to ExecuteAction.
 * - Struct offset +0x350: m_bActionPending (int32_t) — set to 1 before invoking ExecuteAction, and reset to 0 if ExecuteAction returns non-zero.
 * 
 * Algorithm & Side Effects:
 * Unconditionally marks `m_bActionPending = 1`, invokes `this->ExecuteAction(pActionData)`, and checks the 32-bit return value in EAX. If ExecuteAction returns non-zero (action finished/handled immediately), `m_bActionPending` is cleared back to 0; if it returns 0 (action still pending/deferred), `m_bActionPending` remains 1.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) loads `[esp+0x4]` into EAX before pushing ESI, saves this in ESI while keeping ECX live for the __thiscall invocation, interleaves `mov DWORD PTR [esi+0x350], 1` between `push eax` and `call ExecuteAction`, then branches on `test eax, eax; je` to skip clearing `[esi+0x350]` to 0 before `pop esi; ret 4`.
 */

#include "je_common.h"

class CAiActionController {
public:
    uint8_t m_pad00[0x350];
    int32_t m_bActionPending;

    int32_t ExecuteAction(void* pActionData);
    void DispatchAction(void* pActionData);
};

void CAiActionController::DispatchAction(void* pActionData) {
    this->m_bActionPending = 1;
    if (this->ExecuteAction(pActionData)) {
        this->m_bActionPending = 0;
    }
}
