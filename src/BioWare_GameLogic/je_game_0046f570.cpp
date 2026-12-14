// Function: je_game_0046f570
// Address:  0x0046f570 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:08:16.208Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f570
/*
 * Notes:
 * Subsystem & Role:
 * `CGameTargetTracker::IsTrackingPlayerCreature` (`BioWare_GameLogic.cpp`, VA `0x0046f570`, 50 bytes) is a `__thiscall` predicate called from the game-logic target tracker update routine (`0x0046f790`) to test whether the tracker's stored target object ID matches the active player creature.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, saved in `esi`): `CGameTargetTracker*` with `uint32_t m_oidTarget` at `+0x18`.
 * - `g_oidInvalid` (`0x0075b394`, `0xFFFFFFFF`): global sentinel `OBJECT_INVALID` identifier.
 * - `g_pAppManager` (`0x0076c924`): `CAppManager*` holding `CServerExoApp* m_pServerExoApp` at `+0xA0`, whose `GetPlayerCreature()` (`0x00424700`) returns `CNWSObject*` with `uint32_t m_oidSelf` at `+0x08`.
 * 
 * Algorithm & Edge Cases:
 * 1. If `m_oidTarget == g_oidInvalid`, short-circuits and returns `0` without querying the server app.
 * 2. Otherwise calls `g_pAppManager->m_pServerExoApp->GetPlayerCreature()`, reloads `m_oidTarget`, and returns `1` if it equals `pPlayer->m_oidSelf`, else `0`.
 * 3. Pure read-only predicate with no side effects; assumes `g_pAppManager`, `m_pServerExoApp`, and the returned player pointer are non-null when `m_oidTarget` is valid.
 * 
 * Compiler Codegen:
 * Nested positive `if` checks returning `1` with a shared trailing `return 0;` cause MSVC 7.1 (`/O2`) to emit `je` and `jne` both branching to a single shared `xor eax, eax; pop esi; ret` epilogue instead of inlining an early return or emitting `sete`.
 */

#include "je_common.h"

class CNWSObject {
public:
    uint32_t m_pad00[2];
    uint32_t m_oidSelf; // +0x08
};

class CServerExoApp {
public:
    CNWSObject* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp; // +0xA0
};

extern uint32_t g_oidInvalid;
extern CAppManager* g_pAppManager;

class CGameTargetTracker {
public:
    uint8_t m_pad00[0x18];
    uint32_t m_oidTarget; // +0x18

    int IsTrackingPlayerCreature();
};

int CGameTargetTracker::IsTrackingPlayerCreature() {
    if (m_oidTarget != g_oidInvalid) {
        CNWSObject* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerCreature();
        if (m_oidTarget == pPlayer->m_oidSelf) {
            return 1;
        }
    }

    return 0;
}
