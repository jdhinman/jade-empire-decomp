// Function: je_crt_00516320
// Address:  0x00516320 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:12:10.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00516320
/*
 * Notes:
 * Per-tick update routine (`CRuntimeSubsystem::Update`) that conditionally runs two member update passes when a global enable flag is set, and subsequently clears an active-queue flag once the embedded multi-array item container becomes empty.
 * 
 * Signature & ABI (`__thiscall`, `this` in ECX, callee cleans 4 bytes via `ret 0x4`):
 * - `nDeltaTime` (`[esp+0x8]` after `push esi`): 32-bit update parameter forwarded to `ProcessTimedUpdate` (`0x0051c9c0`).
 * 
 * Struct layout & algorithm:
 * - Checks global `int32_t` flag `g_bSubsystemUpdateEnabled` (`0x0076caf4`). When non-zero, calls `this->RefreshInternalState()` (`0x00515140`) followed by `this->ProcessTimedUpdate(nDeltaTime)` (`0x0051c9c0`).
 * - Checks `m_bQueueActive` at `this+0xabc`. When non-zero, calls `m_itemQueue.GetTotalCount()` (`0x00529e30`) on the embedded `CQueuedItemContainer` member at `this+0x80` (which sums the counts of four internal array lists at offsets `+0x08`, `+0x14`, `+0x20`, and `+0x2c`).
 * - If the returned signed count is `<= 0` (`test eax, eax; jg`), clears `this->m_bQueueActive` (`+0xabc`) back to `0`.
 * 
 * Codegen note: MSVC 7.1 (`/O2 /Oy`) schedules the `cmp DWORD PTR ds:<addr>, 0` before `push esi; mov esi, ecx`, preserving `ecx` for the first `thiscall` without an extra register move.
 */

#include "je_common.h"

extern int32_t g_bSubsystemUpdateEnabled;

class CQueuedItemContainer {
public:
    uint8_t m_pad00[0x30];
    int32_t GetTotalCount();
};

class CRuntimeSubsystem {
public:
    uint8_t m_pad00[0x80];
    CQueuedItemContainer m_itemQueue;
    uint8_t m_padB0[0xabc - 0xb0];
    int32_t m_bQueueActive;

    void RefreshInternalState();
    void ProcessTimedUpdate(uint32_t nDeltaTime);
    void Update(uint32_t nDeltaTime);
};

void CRuntimeSubsystem::Update(uint32_t nDeltaTime) {
    if (g_bSubsystemUpdateEnabled) {
        RefreshInternalState();
        ProcessTimedUpdate(nDeltaTime);
    }
    if (m_bQueueActive) {
        if (m_itemQueue.GetTotalCount() <= 0) {
            m_bQueueActive = 0;
        }
    }
}
