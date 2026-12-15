// Function: je_game_004f1b40
// Address:  0x004f1b40 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:45:38.487Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f1b40
/*
 * Notes:
 * CNWSCreature::QueueScriptEvent (BioWare_GameLogic.cpp) enqueues a scripted event/action onto a creature's action queue unless the server script lock is active for non-exempt event IDs.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 2 stack args `int nEventId`, `int nParam`, callee cleans 8 bytes via `ret 8`).
 * - `this+0x117c` (`CNWSActionQueue* m_pActionQueue`): pointer to the creature's queued event/action handler.
 * - `this+0x1180` (`int m_bActionPending`): flag set to `1` whenever an event is enqueued.
 * - Global `g_pAppManager`: `CAppManager*`, where `+0xa0` points to `CServerExoAppInternal*`, and `+0x1ec` holds `uint32_t m_nScriptLockCount`.
 * 
 * Algorithm and side effects:
 * 1. Checks `g_pAppManager->m_pServerExoApp->m_nScriptLockCount > 0`. If non-zero and `nEventId` is neither `0x1070` nor `0x106d`, suppresses the event and returns `0` immediately.
 * 2. Otherwise sets `m_bActionPending = 1`, forwards `(nEventId, nParam)` to `m_pActionQueue->QueueEvent`, and returns `0`.
 * 
 * Edge cases and codegen:
 * - `m_nScriptLockCount` is unsigned (`uint32_t`), so MSVC 7.1 (`/O2`) emits `cmp dword ptr [edx+0x1ec], 0; jbe` before checking the two exempt event IDs (`0x1070`, `0x106d`), interleaves `push edx` with the `[ecx+0x1180] = 1` store, and always returns `0` (`xor eax, eax; ret 8`).
 */

#include "je_common.h"

class CServerExoAppInternal {
public:
    unsigned char m_pad00[0x1ec];
    uint32_t m_nScriptLockCount;
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CServerExoAppInternal* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWSActionQueue {
public:
    void QueueEvent(int nEventId, int nParam);
};

class CNWSCreature {
public:
    unsigned char m_pad00[0x117c];
    CNWSActionQueue* m_pActionQueue;
    int m_bActionPending;

    int QueueScriptEvent(int nEventId, int nParam);
};

int CNWSCreature::QueueScriptEvent(int nEventId, int nParam) {
    if (g_pAppManager->m_pServerExoApp->m_nScriptLockCount > 0 &&
        nEventId != 0x1070 &&
        nEventId != 0x106d) {
        return 0;
    }

    m_bActionPending = 1;
    m_pActionQueue->QueueEvent(nEventId, nParam);
    return 0;
}
