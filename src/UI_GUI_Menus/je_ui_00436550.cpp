// Function: je_ui_00436550
// Address:  0x00436550 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:48:00.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436550
/*
 * Notes:
 * Role / Subsystem:
 * `CGuiEventRingBuffer::RequeueLatestIdleEntry` scans a 10-slot circular queue of 64-byte GUI/event entries from most-recent to oldest, finds the newest valid, inactive, unlocked entry (aborting early if an already-active valid entry is encountered first), clones it onto the stack with reset timers and active flags, and re-enqueues it via `PushEntry` (`0x00435EC0`). Called from `0x00443D80`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CGuiEventRingBuffer`.
 * - `nUnused1`, `nUnused2`: two unused 32-bit stack arguments (`ret 0x8`).
 * - `this + 0x00..+0x27F`: `SGuiQueueEntry m_aEntries[10]` (10 entries, `0x40` = 64 bytes each):
 *   - `+0x00`: `int32_t m_nEntryId` (`-1` marks an empty slot)
 *   - `+0x1C`: `uint32_t m_bTriggered` (set to `1` on requeue)
 *   - `+0x20`, `+0x24`: `m_nTimerA`, `m_nTimerB` (cleared to `0`)
 *   - `+0x28`: `uint32_t m_bActive` (tested against `0`, set to `1` on requeue)
 *   - `+0x2C`, `+0x30`: `m_nElapsedA`, `m_nElapsedB` (cleared to `0`)
 *   - `+0x3C`: `uint32_t m_bLocked` (tested against `0`)
 * - `this + 0x2C4`: `int32_t m_nHeadIndex`, the circular buffer head offset.
 * 
 * Algorithm & Compiler Codegen:
 * Iterates `i` downward from `9` to `0`, computing `nSlot = (m_nHeadIndex + i) % 10`. If `m_nEntryId != -1 && m_bActive == 0 && m_bLocked == 0`, copies the 64-byte struct with `rep movsd` (`ecx = 0x10`), updates the trigger/active/timer fields, calls `PushEntry(&entry)`, and returns; otherwise returns immediately if `m_nEntryId != -1 && m_bActive != 0`. Using typed 32-bit fields (no `uint8_t[]` arrays >= 5 bytes) in `SGuiQueueEntry` prevents MSVC 7.1 `/GS` cookie emission, producing the exact `0x40`-byte frame and 65/65 `/G7` match.
 */

#include "je_common.h"

struct SGuiQueueEntry {
    int32_t m_nEntryId;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_bTriggered;
    uint32_t m_nTimerA;
    uint32_t m_nTimerB;
    uint32_t m_bActive;
    uint32_t m_nElapsedA;
    uint32_t m_nElapsedB;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_bLocked;
};

struct CGuiEventRingBuffer {
    SGuiQueueEntry m_aEntries[10];
    uint8_t m_pad280[0x44];
    int32_t m_nHeadIndex;

    void PushEntry(SGuiQueueEntry* pEntry);
    void RequeueLatestIdleEntry(uint32_t nUnused1, uint32_t nUnused2);
};

void CGuiEventRingBuffer::RequeueLatestIdleEntry(uint32_t nUnused1, uint32_t nUnused2) {
    for (int32_t i = 9; i >= 0; --i) {
        int32_t nSlot = (m_nHeadIndex + i) % 10;
        if (m_aEntries[nSlot].m_nEntryId != -1 &&
            m_aEntries[nSlot].m_bActive == 0 &&
            m_aEntries[nSlot].m_bLocked == 0) {
            SGuiQueueEntry entry = m_aEntries[(m_nHeadIndex + i) % 10];
            entry.m_bTriggered = 1;
            entry.m_nTimerA = 0;
            entry.m_nTimerB = 0;
            entry.m_nElapsedA = 0;
            entry.m_nElapsedB = 0;
            entry.m_bActive = 1;
            PushEntry(&entry);
            return;
        }
        if (m_aEntries[nSlot].m_nEntryId != -1 && m_aEntries[nSlot].m_bActive != 0) {
            return;
        }
    }
}
