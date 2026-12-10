// Function: je_game_005121b0
// Address:  0x005121b0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:26:19.285Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005121b0
/*
 * Notes:
 * Attempts to activate a deferred visibility/streaming object by transitioning its state machine and flushing the global visibility queue (`CVisibilityObject::TryActivate`, `0x005121b0`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CVisibilityObject*`): Object participating in visibility/streaming activation.
 * - `+0x124` (`m_bReady`): Cleared to `0` during queue processing and set to `1` once flushed.
 * - `+0x128` (`m_bActive`): Guard flag; if already non-zero, `TryActivate` exits immediately.
 * - `+0x12C` (`m_nPendingFlag`): Cleared to `0` once `CanActivate()` succeeds.
 * - `+0x144` (`m_nState`): State machine value (`3 -> 0`, `2 -> 1`; state `1` triggers activation and queue flush).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if `m_bActive != 0` or `CanActivate() == 0`.
 * 2. Clears `m_nPendingFlag = 0` and advances `m_nState` (`3` becomes `0`, `2` becomes `1`).
 * 3. If `m_nState == 1`, calls `EnqueueVisibilityItem(this)`, sets `m_bActive = 1` and `m_bReady = 0`, calls `ProcessVisibilityQueue()`, and restores `m_bReady = 1`.
 */

#include "je_common.h"

extern "C" void __cdecl EnqueueVisibilityItem(void* pItem);
extern "C" void __cdecl ProcessVisibilityQueue();

class CVisibilityObject {
public:
    unsigned char m_pad00[0x124];
    int m_bReady;
    int m_bActive;
    int m_nPendingFlag;
    unsigned char m_pad130[0x14];
    int m_nState;

    int CanActivate();
    void TryActivate();
};

void CVisibilityObject::TryActivate() {
    if (m_bActive != 0) {
        return;
    }
    if (CanActivate() == 0) {
        return;
    }
    m_nPendingFlag = 0;
    if (m_nState == 3) {
        m_nState = 0;
    } else if (m_nState == 2) {
        m_nState = 1;
    }
    if (m_nState == 1) {
        EnqueueVisibilityItem(this);
        m_bActive = 1;
        m_bReady = 0;
        ProcessVisibilityQueue();
        m_bReady = 1;
    }
}
