// Function: je_game_0041c440
// Address:  0x0041c440 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:50.636Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041c440
/*
 * Notes:
 * ActionScheduler::sub_0041c440 (BioWare_GameLogic.cpp) polls and dispatches the next queued timed action once the scheduler's microsecond cooldown timestamp has elapsed.
 * 
 * Struct Layout & Offsets:
 * - g_pEngine (global EngineCore*): +0x04 holds EngineTimer* m_timer, whose __thiscall method GetCurrentTimeUs (je_res_00653190) returns the current 64-bit unsigned microsecond timestamp in edx:eax.
 * - ActionScheduler (this in esi): +0x00 ActionOwner* m_owner, +0x10 uint64_t m_nextTimeUs (low word at +0x10, high word at +0x14), +0x18 embedded ActionQueue m_queue (linked-list head/tail at +0x18/+0x1c, unsigned uint32_t m_count at +0x20).
 * - QueuedAction (edi, popped by je_game_00654cb0 and freed via scalar operator delete je_crt_006b2306): +0x04 ActionId m_actionId (4-byte handle with self-assignment-guarded copy constructor inlined at the ExecuteAction call site), +0x08 float m_duration in seconds.
 * 
 * Behavior & Edge Cases:
 * - If now < m_nextTimeUs or m_queue.m_count == 0, the function returns immediately without modifying the queue.
 * - If PopFront() returns null despite m_count > 0, it returns cleanly without invoking ExecuteAction (je_game_0041c0a0), updating m_nextTimeUs, or calling operator delete.
 * - On dispatch, ExecuteAction(id, duration, 0, 0) runs first; item->m_duration is then truncated to int64_t via __ftol2 (je_crt_006b32a0), multiplied by 1000000 (0xf4240) via __allmul (je_crt_006b2950), added to now to store the next cooldown timestamp at [esi+0x10..0x17], and item is deleted. Because float-to-int64 truncation happens before multiplying by 1000000, sub-second durations truncate to 0 microseconds.
 * 
 * MSVC 7.1 Codegen Rationale:
 * - Expressing the readiness and queue-count guard as ((now >= m_nextTimeUs) ? m_queue.m_count : 0u) > 0 prevents VC7.1 from CSE-hoisting the high word [esi+0x14] into eax, folding both [esi+0x14] and [esi+0x10] directly into cmp with reused jb/ja flags.
 * - Splitting out the intermediate durUs and nextTime locals with durUs + now aligns VC7.1's register-coloring tie-break to ebx (high word edx) and ebp (low word eax).
 */

#include "je_common.h"

struct ActionId {
    uint32_t m_id;

    ActionId(const ActionId& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
    }
};

struct QueuedAction {
    uint8_t pad00[0x4];
    ActionId m_actionId;
    float m_duration;
};

struct ActionQueue {
    uint8_t pad00[0x8];
    uint32_t m_count;

    QueuedAction* PopFront();
};

struct ActionOwner {
    void ExecuteAction(ActionId id, float duration, uint32_t arg2, uint32_t arg3);
};

struct EngineTimer {
    uint64_t GetCurrentTimeUs();
};

struct EngineCore {
    uint8_t pad00[0x4];
    EngineTimer* m_timer;
};

extern EngineCore* g_pEngine;

struct ActionScheduler {
    ActionOwner* m_owner;
    uint8_t pad04[0xc];
    uint64_t m_nextTimeUs;
    ActionQueue m_queue;

    void sub_0041c440();
};

void ActionScheduler::sub_0041c440() {
    EngineTimer* timer = g_pEngine->m_timer;
    uint64_t now = timer->GetCurrentTimeUs();
    if (((now >= m_nextTimeUs) ? m_queue.m_count : 0u) > 0) {
        QueuedAction* item = m_queue.PopFront();
        if (item != 0) {
            m_owner->ExecuteAction(item->m_actionId, item->m_duration, 0, 0);
            uint64_t durUs = (uint64_t)((int64_t)item->m_duration) * 1000000ULL;
            uint64_t nextTime = durUs + now;
            m_nextTimeUs = nextTime;
            delete item;
        }
    }
}
