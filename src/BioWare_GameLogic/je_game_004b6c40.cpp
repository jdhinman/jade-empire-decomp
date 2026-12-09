// Function: je_game_004b6c40
// Address:  0x004b6c40 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:56:43.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6c40
/*
 * Notes:
 * Creature animation completion event callback (`OnCreatureAnimEventCallback`) that filters `"done*"` animation notifications and dispatches non-excluded completions to the creature's animation handler, flagging transition animations.
 * 
 * Subsystem & Signature:
 * - `__cdecl void OnCreatureAnimEventCallback(void* pSender, const char* szEventName, CCreatureActor* pCreature)` (`BioWare_GameLogic.cpp`).
 * - `CCreatureActor` holds `CAnimEventHandler* m_pAnimHandler` at offset `+0x358`.
 * - Calls CRT `strncmp` / `_strnicmp` (`0x006b2c80`) and `CAnimEventHandler::NotifyAnimDone(const char* szEventName, int bIsTransition)` (`0x00441a30`).
 * 
 * Algorithm & Filtering Rules:
 * 1. Returns immediately if `pCreature->m_pAnimHandler == NULL`.
 * 2. Checks that `szEventName` begins with `"done"` (4 chars) and is not a death completion (`"dead"` at offset `+4`), nor ending with `"ready"` (last 5 chars) or `"pause"` (last 5 chars).
 * 3. Tests whether the last 4 characters of `szEventName` match `"tran"`: if so, calls `m_pAnimHandler->NotifyAnimDone(szEventName, 1)`; otherwise calls `m_pAnimHandler->NotifyAnimDone(szEventName, 0)`.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 `/O2 /Oi /G7`, each `strlen(szEventName)` expands inline to `lea edx, [eax+1]; ... sub eax, edx` rather than `repne scasb`, and the compiler hoists `mov ecx, DWORD PTR [edi+0x358]` ahead of the final `"tran"` branch test while keeping separate `push 1` / `push 0` call tails (79/79 exact).
 */

#include "je_common.h"
#include <string.h>

struct CAnimEventHandler {
    void NotifyAnimDone(const char* szEventName, int bIsTransition);
};

struct CCreatureActor {
    uint8_t m_pad000[0x358];
    CAnimEventHandler* m_pAnimHandler;
};

void OnCreatureAnimEventCallback(void* pSender, const char* szEventName, CCreatureActor* pCreature) {
    if (pCreature->m_pAnimHandler != 0) {
        if (strncmp(szEventName, "done", 4) == 0 &&
            strncmp(szEventName + 4, "dead", 4) != 0 &&
            strncmp(szEventName + strlen(szEventName) - 5, "ready", 5) != 0 &&
            strncmp(szEventName + strlen(szEventName) - 5, "pause", 5) != 0) {
            if (strncmp(szEventName + strlen(szEventName) - 4, "tran", 4) == 0) {
                pCreature->m_pAnimHandler->NotifyAnimDone(szEventName, 1);
            } else {
                pCreature->m_pAnimHandler->NotifyAnimDone(szEventName, 0);
            }
        }
    }
}
