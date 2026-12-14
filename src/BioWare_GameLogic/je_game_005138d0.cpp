// Function: je_game_005138d0
// Address:  0x005138d0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:02:29.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005138d0
/*
 * Notes:
 * Function Role & Subsystem:
 * CGameModeEntry::Shutdown is the explicit teardown routine in BioWare_GameLogic.cpp for a game-logic mode entry node. Container teardown code calls this method on each popped entry immediately before invoking the class destructor and freeing the entry allocation.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX with no stack arguments and no return value. Key object fields accessed:
 * - +0x72 (uint8_t m_bActive): runtime active flag cleared to 0 on shutdown.
 * - +0x85 (uint8_t m_nModeType): mode discriminator byte where 0xFF is the inactive sentinel and values 1..6 select specific mode handlers.
 * - +0xA0 (CAudioResourceHandle m_audioResource): embedded audio resource subobject whose Clear(int bReleaseAll) member resets its ID, clears its internal string, and deletes owned audio helpers.
 * 
 * Algorithm, Side Effects & Invariants:
 * 1. If m_nModeType != 0xFF, calls ShutdownModeState() to dispatch mode-specific cleanup and clear the mode state pointer.
 * 2. Unconditionally calls ReleaseRuntimeObjects() to detach and delete owned runtime pointers (at +0x50 and +0x130).
 * 3. Sets m_bActive = 0 and calls m_audioResource.Clear(1) to release all embedded audio allocations.
 * Edge case: entries with m_nModeType == 0xFF skip mode-specific teardown while still releasing shared runtime and audio resources.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) caches `this` in ESI, reuses the incoming ECX directly for the conditional ShutdownModeState() call, reloads ECX from ESI for ReleaseRuntimeObjects(), and schedules the byte store to [esi+0x72] between `lea ecx, [esi+0xa0]` and the final callee-cleaned Clear(1) call.
 */

#include "je_common.h"

class CAudioResourceHandle {
public:
    void Clear(int bReleaseAll);
};

class CGameModeEntry {
public:
    uint8_t m_pad00[0x72];
    uint8_t m_bActive;
    uint8_t m_pad73[0x12];
    uint8_t m_nModeType;
    uint8_t m_pad86[0x1A];
    CAudioResourceHandle m_audioResource;

    void ShutdownModeState();
    void ReleaseRuntimeObjects();
    void Shutdown();
};

void CGameModeEntry::Shutdown() {
    if (m_nModeType != 0xFF) {
        ShutdownModeState();
    }
    ReleaseRuntimeObjects();
    m_bActive = 0;
    m_audioResource.Clear(1);
}
