// Function: je_crt_004ecc70
// Address:  0x004ecc70 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:16:36.299Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ecc70
/*
 * Notes:
 * CAnimStateController::CanStartNextAnimation is a short-circuiting predicate in Engine_Runtime_CRT.cpp that determines whether the controller is ready to initiate the next queued animation.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 0 stack parameters, returns `int` boolean 0 or 1 in EAX).
 * - `CAnimStateController`: holds a pointer to its animation queue `m_pAnimQueue` at offset `+0x550`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `int nResult = 0` (`xor edi, edi`) and loads `m_pAnimQueue` (`[esi+0x550]`).
 * 2. Evaluates four short-circuiting conditions in order:
 *    - `m_pAnimQueue != 0` (`test ecx, ecx; je`)
 *    - `m_pAnimQueue->GetPendingCount(1) > 0` (`test eax, eax; jle`)
 *    - `!IsTransitionBlocked()` (`test eax, eax; jne`)
 *    - `!IsAnimationActive()` (`test eax, eax; mov eax, 1; je`)
 * 3. If all four checks pass, returns `1`; otherwise falls through to `mov eax, edi` and returns `0`.
 * 
 * Edge Cases & Codegen:
 * - Pure read-only predicate with safe null guard on `m_pAnimQueue` before dereferencing it.
 * - Declaring `int nResult = 0;` and setting `nResult = 1;` inside the combined `if` causes MSVC 7.1 `/O2` to hold `0` in callee-saved `edi` across all three member calls and emit the exact `mov eax, 1; je epilogue; mov eax, edi` tail sequence.
 */

#include "je_common.h"

struct CAnimQueue {
    int GetPendingCount(int nCategory);
};

struct CAnimStateController {
    uint8_t m_pad00[0x550];
    CAnimQueue* m_pAnimQueue;

    int IsTransitionBlocked();
    int IsAnimationActive();
    int CanStartNextAnimation();
};

int CAnimStateController::CanStartNextAnimation() {
    int nResult = 0;
    if (m_pAnimQueue != 0 &&
        m_pAnimQueue->GetPendingCount(1) > 0 &&
        !IsTransitionBlocked() &&
        !IsAnimationActive()) {
        nResult = 1;
    }
    return nResult;
}
