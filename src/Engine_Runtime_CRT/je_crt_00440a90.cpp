// Function: je_crt_00440a90
// Address:  0x00440a90 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:01:52.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00440a90
/*
 * Notes:
 * Role & Subsystem:
 * CActionSequenceController::GetCurrentActionId (Engine_Runtime_CRT.cpp, VA 0x00440a90, 57 bytes, called from VA 0x0043cec0) returns the action/entry ID of the currently active slot in an embedded 11-slot action queue, or -1 if the queue has no active entries and the sequence controller is not both active and enabled.
 * 
 * Parameters & Layout:
 * - `__thiscall` member function taking no stack arguments (`this` in `ECX`, returns `int` in `EAX`).
 * - `CActionSequenceController::m_bSequenceEnabled` at offset `+0x04` (`int`).
 * - `CActionSequenceController::m_bSequenceActive` at offset `+0x0c` (`int`).
 * - `CActionSequenceController::m_queue` at offset `+0x14` (`CActionSlotQueue`):
 *   - `m_aEntries[11]` at queue `+0x00..+0x2bf`: 11 fixed 64-byte (`0x40`) `CQueuedActionEntry` structs, each containing `m_nType` (`+0x00`), `m_nEntryId` (`+0x04`), and `m_bCompleted` (`+0x3c`).
 *   - `m_nCurrentSlot` at queue `+0x2c4` (`int`): index of the current entry in `m_aEntries`.
 * - Callee `CActionSlotQueue::GetActiveCount()` (VA 0x00435b50): counts entries where `m_nType != -1` and `m_bCompleted == 0`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResult = -1` and caches `CActionSlotQueue* pQueue = &m_queue`.
 * 2. Checks `pQueue->GetActiveCount() > 0 || (m_bSequenceActive != 0 && m_bSequenceEnabled != 0)`.
 * 3. If true, loads `pQueue->m_aEntries[pQueue->m_nCurrentSlot].m_nEntryId` and returns it; otherwise returns `-1`.
 * 
 * Codegen Notes:
 * Caching `&m_queue` in a local pointer `pQueue` causes MSVC 7.1 (`/O2`) to preserve `this` in `ESI`, `pQueue` (`[esi+0x14]`) in `EDI`, and `-1` (`or ebx, -1`) in `EBX`. The 64-byte entry stride compiles to `shl eax, 6` followed by `mov eax, [eax+edi+4]`.
 */

#include "je_common.h"

struct CQueuedActionEntry {
    int m_nType;
    int m_nEntryId;
    unsigned char m_pad08[0x34];
    int m_bCompleted;
};

class CActionSlotQueue {
public:
    CQueuedActionEntry m_aEntries[11];
    int m_nReserved2C0;
    int m_nCurrentSlot;

    int GetActiveCount();
};

class CActionSequenceController {
public:
    int m_nField00;
    int m_bSequenceEnabled;
    int m_nField08;
    int m_bSequenceActive;
    int m_nField10;
    CActionSlotQueue m_queue;

    int GetCurrentActionId();
};

int CActionSequenceController::GetCurrentActionId() {
    int nResult = -1;
    CActionSlotQueue* pQueue = &m_queue;
    if (pQueue->GetActiveCount() > 0 || (m_bSequenceActive != 0 && m_bSequenceEnabled != 0)) {
        nResult = pQueue->m_aEntries[pQueue->m_nCurrentSlot].m_nEntryId;
    }
    return nResult;
}
